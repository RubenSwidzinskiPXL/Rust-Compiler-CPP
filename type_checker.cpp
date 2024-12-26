#include "type_checker.h"
#include "ast.h"
#include <stdexcept>

// Note: Most of the implementation is already in the header file,
// but we'll move the method implementations here for better organization

void TypeChecker::check(const Statement* stmt) {
    if (!stmt) {
        throw std::runtime_error("Null statement in type checker");
    }
    
    try {
        if (auto let = dynamic_cast<const LetStatement*>(stmt)) {
            checkLet(let);
        } else if (auto func = dynamic_cast<const FunctionDefinition*>(stmt)) {
            checkFunction(func);
        } else if (auto block = dynamic_cast<const BlockStatement*>(stmt)) {
            for (const auto& stmt : block->getStatements()) {
                check(stmt.get());  // Use get() to access raw pointer from StmtPtr
            }
        } else if (auto expr_stmt = dynamic_cast<const ExpressionStatement*>(stmt)) {
            checkExpression(expr_stmt->getExpression());
        }
    } catch (const std::runtime_error& e) {
        throw;
    }
}

void TypeChecker::checkLet(const LetStatement* let) {
    if (!let) return;

    if (symbolTable.find(let->getName()) != symbolTable.end()) {
        throw std::runtime_error("Variable '" + let->getName() + "' already declared");
    }
    
    // Get type from type specifier
    std::string type = let->getTypeSpecifier()->getType();
    
    bool is_initialized = let->getInitializer() != nullptr;
    
    // If there's an initializer, check its type
    if (is_initialized) {
        std::string init_type = checkExpression(let->getInitializer());
        if (init_type != type) {
            throw std::runtime_error("Type mismatch in initialization of '" + let->getName() + 
                "': expected " + type + ", got " + init_type);
        }
    }
    
    // Add to symbol table
    symbolTable[let->getName()] = Symbol{type, let->isMutable(), is_initialized};
}

std::string TypeChecker::checkExpression(const Expression* expr) {
    if (!expr) {
        throw std::runtime_error("Null expression in type checker");
    }

    if (auto var = dynamic_cast<const Variable*>(expr)) {
        auto it = symbolTable.find(var->getName());
        if (it == symbolTable.end()) {
            throw std::runtime_error("Use of undeclared variable '" + var->getName() + "'");
        }
        if (!it->second.is_initialized) {
            throw std::runtime_error("Use of uninitialized variable '" + var->getName() + "'");
        }
        return it->second.type;
    }

    if (auto assign = dynamic_cast<const AssignmentExpression*>(expr)) {
        if (auto var = dynamic_cast<const Variable*>(assign->getTarget())) {
            auto it = symbolTable.find(var->getName());
            if (it == symbolTable.end()) {
                throw std::runtime_error("Use of undeclared variable '" + var->getName() + "'");
            }
            
            // Allow assignment if variable is mutable OR not yet initialized
            if (it->second.is_initialized && !it->second.is_mutable) {
                throw std::runtime_error("Cannot assign to immutable variable '" + var->getName() + "'");
            }
            
            std::string rhs_type = checkExpression(assign->getValue());
            if (rhs_type != it->second.type) {
                throw std::runtime_error("Type mismatch in assignment to '" + var->getName() + "'");
            }
            
            // Mark as initialized after successful assignment
            it->second.is_initialized = true;
            return it->second.type;
        }
        throw std::runtime_error("Invalid assignment target");
    }

    if (dynamic_cast<const IntegerLiteral*>(expr)) {
        return "i32";  // Integer literals are i32 by default
    }

    if (auto boolLit = dynamic_cast<const BooleanLiteral*>(expr)) {
        (void)boolLit; // Silence unused variable warning
        return "bool";
    }

    if (auto binop = dynamic_cast<const BinaryOperation*>(expr)) {
        std::string op = binop->getOperator();
        if (op == "+=" || op == "-=") {
            if (auto var = dynamic_cast<const Variable*>(binop->getLeft())) {
                auto it = symbolTable.find(var->getName());
                if (it == symbolTable.end()) {
                    throw std::runtime_error("Use of undeclared variable '" + var->getName() + "'");
                }
                if (!it->second.is_mutable) {
                    throw std::runtime_error("Cannot modify immutable variable '" + var->getName() + "' with " + op);
                }
                std::string right_type = checkExpression(binop->getRight());
                if ((it->second.type != "i32" && it->second.type != "int") || 
                    (right_type != "i32" && right_type != "int")) {
                    throw std::runtime_error("Compound assignment requires integer operands");
                }
                return "i32";
            }
        }
        return checkBinaryOp(binop);
    }

    throw std::runtime_error("Unknown expression type");
}

std::string TypeChecker::checkBinaryOp(const BinaryOperation* op) {
    if (!op) return "void";

    std::string left_type = checkExpression(op->getLeft());
    std::string right_type = checkExpression(op->getRight());
    std::string op_symbol = op->getOperator();
    
    if (op_symbol == "+" || op_symbol == "-" || op_symbol == "*" || op_symbol == "/") {
        if ((left_type != "i32" && left_type != "int") || 
            (right_type != "i32" && right_type != "int")) {
            throw std::runtime_error("Arithmetic operators require integer operands");
        }
        return "i32";  // Always return i32 for consistency
    }
    
    if (op_symbol == "==" || op_symbol == "!=" || 
        op_symbol == "<" || op_symbol == ">" || 
        op_symbol == "<=" || op_symbol == ">=") {
        if (left_type != right_type) {
            throw std::runtime_error("Type mismatch in comparison");
        }
        return "bool";
    }
    
    if (op_symbol == "&&" || op_symbol == "||") {
        if (left_type != "bool" || right_type != "bool") {
            throw std::runtime_error("Logical operators require boolean operands");
        }
        return "bool";
    }
    
    throw std::runtime_error("Unknown operator: " + op_symbol);
}

void TypeChecker::checkFunction(const FunctionDefinition* func) {
    std::map<std::string, Symbol> oldSymbolTable = symbolTable;
    symbolTable.clear();
    
    // Add parameters to symbol table
    for (const auto& param : func->getParameters()) {
        symbolTable[param] = Symbol{"int", false, true};  // Parameters are always initialized
    }
    
    // Check function body
    for (const auto& stmt : func->getBody()) {
        check(stmt.get());
    }
    
    // Check return type
    if (!func->getBody().empty()) {
        if (auto return_stmt = dynamic_cast<const ReturnStatement*>(func->getBody().back().get())) {
            if (const Expression* return_expr = return_stmt->getExpression()) {
                std::string return_type = checkExpression(return_expr);
                if (return_type != func->getReturnType()) {
                    throw std::runtime_error("Function " + func->getName() + 
                        " returns " + return_type + " but declares " + func->getReturnType());
                }
            } else if (func->getReturnType() != "void") {
                throw std::runtime_error("Function " + func->getName() + 
                    " must return a value of type " + func->getReturnType());
            }
        } else if (func->getReturnType() != "void") {
            throw std::runtime_error("Function " + func->getName() + 
                " must return a value of type " + func->getReturnType());
        }
    }
    
    symbolTable = oldSymbolTable;
}

void TypeChecker::checkAssignment(const std::string& varName, const Expression* value) {
    auto it = symbolTable.find(varName);
    if (it == symbolTable.end()) {
        throw std::runtime_error("Variable '" + varName + "' not declared");
    }
    if (!it->second.is_mutable) {
        throw std::runtime_error("Cannot assign to immutable variable '" + varName + "'");
    }
    std::string valueType = checkExpression(value);
    if (valueType != it->second.type) {
        throw std::runtime_error("Type mismatch in assignment to '" + varName + "'");
    }
}

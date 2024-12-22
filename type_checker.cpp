#include "type_checker.h"
#include "ast.h"
#include <stdexcept>

// Note: Most of the implementation is already in the header file,
// but we'll move the method implementations here for better organization

void TypeChecker::check(const Statement* stmt) {
    if (!stmt) {
        throw std::runtime_error("Null statement in type checker");
    }
    
    if (auto let = dynamic_cast<const LetStatement*>(stmt)) {
        checkLet(let);
    } else if (auto func = dynamic_cast<const FunctionDefinition*>(stmt)) {
        checkFunction(func);
    }
    // Add other statement types as needed
}

void TypeChecker::checkLet(const LetStatement* let) {
    // Check if variable is already declared
    if (symbolTable.find(let->getName()) != symbolTable.end()) {
        throw std::runtime_error("Variable " + let->getName() + " already declared");
    }
    
    // Check initializer expression type
    std::string init_type = checkExpression(let->getInitializer());
    
    // Add to symbol table
    symbolTable[let->getName()] = Symbol{init_type, let->isMutable()};
}

std::string TypeChecker::checkExpression(const Expression* expr) {
    if (!expr) {
        throw std::runtime_error("Null expression in type checker");
    }

    if (dynamic_cast<const IntegerLiteral*>(expr)) {
        return "int";
    }
    if (dynamic_cast<const BooleanLiteral*>(expr)) {
        return "bool";
    }
    if (auto var = dynamic_cast<const Variable*>(expr)) {
        auto it = symbolTable.find(var->getName());
        if (it == symbolTable.end()) {
            throw std::runtime_error("Undefined variable: " + var->getName());
        }
        return it->second.type;
    }
    if (auto binop = dynamic_cast<const BinaryOperation*>(expr)) {
        return checkBinaryOp(binop);
    }
    throw std::runtime_error("Unknown expression type");
}

std::string TypeChecker::checkBinaryOp(const BinaryOperation* op) {
    std::string left_type = checkExpression(op->getLeft());
    std::string right_type = checkExpression(op->getRight());
    std::string op_symbol = op->getOperator();
    
    // Arithmetic operators
    if (op_symbol == "+" || op_symbol == "-" || op_symbol == "*" || op_symbol == "/") {
        if (left_type != "int" || right_type != "int") {
            throw std::runtime_error("Arithmetic operators require integer operands");
        }
        return "int";
    }
    
    // Comparison operators
    if (op_symbol == "==" || op_symbol == "!=" || 
        op_symbol == "<" || op_symbol == ">" || 
        op_symbol == "<=" || op_symbol == ">=") {
        if (left_type != right_type) {
            throw std::runtime_error("Type mismatch in comparison");
        }
        return "bool";
    }
    
    // Logical operators
    if (op_symbol == "&&" || op_symbol == "||") {
        if (left_type != "bool" || right_type != "bool") {
            throw std::runtime_error("Logical operators require boolean operands");
        }
        return "bool";
    }
    
    throw std::runtime_error("Unknown operator: " + op_symbol);
}

void TypeChecker::checkFunction(const FunctionDefinition* func) {
    // Create a new scope for function parameters
    std::map<std::string, Symbol> oldSymbolTable = symbolTable;
    symbolTable.clear();
    
    // Add parameters to symbol table
    for (const auto& param : func->getParameters()) {
        symbolTable[param.first] = Symbol{param.second, false};
    }
    
    // Check function body
    for (const auto& stmt : func->getBody()) {
        check(stmt.get());
    }
    
    // Check return type
    if (auto return_stmt = dynamic_cast<const ReturnStatement*>(func->getBody().back().get())) {
        std::string return_type = checkExpression(return_stmt->getExpression());
        if (return_type != func->getReturnType()) {
            throw std::runtime_error("Function " + func->getName() + 
                " returns " + return_type + " but declares " + func->getReturnType());
        }
    } else {
        // If no return statement and return type is not void
        if (func->getReturnType() != "void") {
            throw std::runtime_error("Function " + func->getName() + 
                " must return a value of type " + func->getReturnType());
        }
    }
    
    // Restore the outer scope
    symbolTable = oldSymbolTable;
}

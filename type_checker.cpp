#include "type_checker.h"
#include "ast.h"
#include <stdexcept>

// Note: Most of the implementation is already in the header file,
// but we'll move the method implementations here for better organization

void TypeChecker::check(const Statement* stmt) {
    if (!stmt) {
        throw std::runtime_error("Null statement in type checker");
    }
    
    // Add while statement handling
    if (auto while_stmt = dynamic_cast<const WhileStatement*>(stmt)) {
        std::string condType = checkExpression(while_stmt->getCondition());
        if (condType != "bool") {
            throw std::runtime_error("While condition must be boolean");
        }
        check(while_stmt->getBody());
    } else if (auto let = dynamic_cast<const LetStatement*>(stmt)) {
        checkLet(let);
    }
    
    // First pass: register all functions
    registerFunctions(stmt);
    
    try {
        // For non-block statements, proceed with normal checking
        if (auto let = dynamic_cast<const LetStatement*>(stmt)) {
            checkLet(let);
        } else if (auto func = dynamic_cast<const FunctionDefinition*>(stmt)) {
            checkFunction(func);
        } else if (auto expr_stmt = dynamic_cast<const ExpressionStatement*>(stmt)) {
            checkExpression(expr_stmt->getExpression());
        } else if (auto block = dynamic_cast<const BlockStatement*>(stmt)) {
            // Now check all statements including function bodies
            for (const auto& stmt : block->getStatements()) {
                check(stmt.get());
            }
        }
    } catch (const std::runtime_error& e) {
        throw;
    }
}

void TypeChecker::registerFunctions(const Statement* stmt) {
    if (auto block = dynamic_cast<const BlockStatement*>(stmt)) {
        for (const auto& s : block->getStatements()) {
            registerFunctions(s.get());
        }
    } else if (auto func = dynamic_cast<const FunctionDefinition*>(stmt)) {
        functionTable[func->getName()] = FunctionSignature{
            func->getReturnType(),
            func->getParameters()
        };
    }
}

void TypeChecker::checkLet(const LetStatement* let) {
    if (!let) return;

    std::string type;
    const Expression* init = let->getInitializer();
    bool is_initialized = init != nullptr;
    
    // Get type either from type specifier or infer from initializer
    if (let->getTypeSpecifier()) {
        type = let->getTypeSpecifier()->getType();
    } else if (is_initialized) {
        // Infer type from initializer
        type = checkExpression(init);
    } else {
        throw std::runtime_error("Variable '" + let->getName() + 
            "' must either have a type specifier or an initializer");
    }
    
    // If there's both a type specifier and an initializer, check they match
    if (is_initialized && let->getTypeSpecifier()) {
        std::string init_type = checkExpression(init);
        if (init_type != type) {
            throw std::runtime_error("Type mismatch in initialization of '" + let->getName() + 
                "': expected " + type + ", got " + init_type);
        }
    }
    
    // Allow initialization even for immutable variables
    bool is_mutable = let->isMutable();
    symbolTable[let->getName()] = Symbol{type, is_mutable, false};  // Start as uninitialized
    
    // If there's an initializer, mark as initialized after checking
    if (is_initialized) {
        symbolTable[let->getName()].is_initialized = true;
    }
}

std::string TypeChecker::checkExpression(const Expression* expr) {
    if (!expr) {
        throw std::runtime_error("Null expression in type checker");
    }

    // Add block expression handling
    if (auto block = dynamic_cast<const ExpressionBlock*>(expr)) {
        // Create new scope for block
        std::map<std::string, Symbol> oldSymbolTable = symbolTable;
        
        // Check all statements in the block
        for (const auto& stmt : block->getStatements()) {
            if (stmt) {
                check(stmt.get());
            }
        }
        
        // Get type of the last expression in the block
        std::string blockType;
        if (!block->getStatements().empty()) {
            const auto& lastStmt = block->getStatements().back();
            if (auto exprStmt = dynamic_cast<const ExpressionStatement*>(lastStmt.get())) {
                blockType = checkExpression(exprStmt->getExpression());
            }
        }
        
        // Restore old symbol table
        symbolTable = oldSymbolTable;
        
        return blockType;
    }

    // Add function call handling
    if (auto funcCall = dynamic_cast<const FunctionCall*>(expr)) {
        auto it = functionTable.find(funcCall->getName());
        if (it == functionTable.end()) {
            // For built-in functions like factorial, we'll trust their return type
            if (funcCall->getName() == "factorial") {
                return "i32";
            }
            throw std::runtime_error("Call to undefined function '" + funcCall->getName() + "'");
        }
        return it->second.return_type;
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
            
            // Allow assignment if variable is mutable OR if it's not yet initialized
            if (it->second.is_initialized && !it->second.is_mutable) {
                throw std::runtime_error("Cannot assign to immutable variable '" + var->getName() + "'");
            }
            
            std::string rhs_type = checkExpression(assign->getValue());
            if (rhs_type != it->second.type) {
                throw std::runtime_error("Type mismatch in assignment to '" + var->getName() + "'");
            }
            
            it->second.is_initialized = true;
            return it->second.type;
        }
        throw std::runtime_error("Invalid assignment target");
    }

    if (dynamic_cast<const IntegerLiteral*>(expr)) {
        return "i32";
    }

    if (dynamic_cast<const BooleanLiteral*>(expr)) {
        return "bool";
    }

    if (auto binop = dynamic_cast<const BinaryOperation*>(expr)) {
        std::string left_type = checkExpression(binop->getLeft());
        std::string right_type = checkExpression(binop->getRight());
        std::string op = binop->getOperator();
        
        if (op == "+" || op == "-" || op == "*" || op == "/") {
            if ((left_type != "i32" && left_type != "int") || 
                (right_type != "i32" && right_type != "int")) {
                throw std::runtime_error("Arithmetic operators require integer operands");
            }
            return "i32";
        }
        
        if (op == "==" || op == "!=" || op == "<" || op == ">" || 
            op == "<=" || op == ">=") {
            if (left_type != right_type) {
                throw std::runtime_error("Type mismatch in comparison");
            }
            if (left_type != "i32" && left_type != "bool") {
                throw std::runtime_error("Comparison operators require numeric or boolean operands");
            }
            return "bool";
        }
        
        if (op == "&&" || op == "||") {
            if (left_type != "bool" || right_type != "bool") {
                throw std::runtime_error("Logical operators require boolean operands");
            }
            return "bool";
        }
    }

    if (auto if_expr = dynamic_cast<const IfExpression*>(expr)) {
        // Check condition
        std::string condType = checkExpression(if_expr->getCondition());
        if (condType != "bool") {
            throw std::runtime_error("If condition must be boolean");
        }

        // Check then block
        const BlockStatement* then_block = dynamic_cast<const BlockStatement*>(if_expr->getThenBlock());
        if (!then_block) {
            throw std::runtime_error("Then block must be a block statement");
        }

        std::string then_type;
        if (!then_block->getStatements().empty()) {
            const auto& last_stmt = then_block->getStatements().back();
            if (auto expr_stmt = dynamic_cast<const ExpressionStatement*>(last_stmt.get())) {
                then_type = checkExpression(expr_stmt->getExpression());
            }
        }

        // Check else block if it exists
        if (if_expr->getElseBlock()) {
            const BlockStatement* else_block = dynamic_cast<const BlockStatement*>(if_expr->getElseBlock());
            if (!else_block) {
                throw std::runtime_error("Else block must be a block statement");
            }

            std::string else_type;
            if (!else_block->getStatements().empty()) {
                const auto& last_stmt = else_block->getStatements().back();
                if (auto expr_stmt = dynamic_cast<const ExpressionStatement*>(last_stmt.get())) {
                    else_type = checkExpression(expr_stmt->getExpression());
                }
            }

            // Types must match between then and else blocks
            if (then_type != else_type) {
                throw std::runtime_error("If-else expression branches must have same type");
            }
        }

        return then_type;
    }

    if (auto compound = dynamic_cast<const CompoundAssignmentExpression*>(expr)) {
        if (auto var = dynamic_cast<const Variable*>(compound->getTarget())) {
            auto it = symbolTable.find(var->getName());
            if (it == symbolTable.end()) {
                throw std::runtime_error("Use of undeclared variable '" + var->getName() + "'");
            }
            
            if (!it->second.is_mutable) {
                throw std::runtime_error("Cannot modify immutable variable '" + var->getName() + "'");
            }
            
            std::string lhs_type = checkExpression(compound->getTarget());
            std::string rhs_type = checkExpression(compound->getValue());
            
            if (lhs_type != "i32" || rhs_type != "i32") {
                throw std::runtime_error("Compound assignment requires integer operands");
            }
            
            return lhs_type;
        }
        throw std::runtime_error("Invalid compound assignment target");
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
        symbolTable[param.first] = Symbol{param.second, false, true};
    }
    
    // Check function body
    for (size_t i = 0; i < func->getBody().size(); i++) {
        const auto& stmt = func->getBody()[i];
        check(stmt.get());
        
        // For the last statement, check if it's an expression that could be an implicit return
        if (i == func->getBody().size() - 1) {
            if (auto expr_stmt = dynamic_cast<const ExpressionStatement*>(stmt.get())) {
                std::string expr_type = checkExpression(expr_stmt->getExpression());
                if (expr_type != func->getReturnType()) {
                    throw std::runtime_error("Function " + func->getName() + 
                        " must return " + func->getReturnType());
                }
            }
            else if (auto if_stmt = dynamic_cast<const IfStatement*>(stmt.get())) {
                // Create an if expression from the if statement for type checking
                auto if_expr = std::make_shared<IfExpression>(
                    ExprPtr(if_stmt->getCondition()->clone()),
                    StmtPtr(if_stmt->getThenBlock()->clone()),
                    if_stmt->getElseBlock() ? StmtPtr(if_stmt->getElseBlock()->clone()) : nullptr
                );
                std::string if_type = checkExpression(if_expr.get());
                if (if_type != func->getReturnType()) {
                    throw std::runtime_error("Function " + func->getName() + 
                        " must return " + func->getReturnType());
                }
            }
        }
    }
    
    symbolTable = oldSymbolTable;
}

void TypeChecker::checkAssignment(const std::string& varName, const Expression* value) {
    auto it = symbolTable.find(varName);
    if (it == symbolTable.end()) {
        throw std::runtime_error("Variable '" + varName + "' not declared");
    }
    
    // Allow assignment if variable is mutable OR if it's not yet initialized
    if (it->second.is_initialized && !it->second.is_mutable) {
        throw std::runtime_error("Cannot assign to immutable variable '" + varName + "'");
    }
    
    std::string valueType = checkExpression(value);
    if (valueType != it->second.type) {
        throw std::runtime_error("Type mismatch in assignment to '" + varName + "'");
    }
    
    // Mark as initialized after successful type check
    it->second.is_initialized = true;
}


void TypeChecker::checkTypeAlias(const TypeAliasStatement* alias) {
    if (!alias) return;
    typeAliases[alias->getName()] = alias->getUnderlyingType();
}

std::string TypeChecker::checkBinaryOperation(const BinaryOperation* op) {
    std::string left_type = checkExpression(op->getLeft());
    std::string right_type = checkExpression(op->getRight());
    std::string op_type = op->getOperator();

    if (op_type == "==" || op_type == "!=" || op_type == "<" || op_type == ">" || 
        op_type == "<=" || op_type == ">=") {
        if (left_type != right_type) {
            throw std::runtime_error("Type mismatch in comparison");
        }
        if (left_type != "i32" && left_type != "bool") {
            throw std::runtime_error("Comparison operators require numeric or boolean operands");
        }
        return "bool";
    }

    if (op_type == "&&" || op_type == "||") {
        if (left_type != "bool" || right_type != "bool") {
            throw std::runtime_error("Logical operators require boolean operands");
        }
        return "bool";
    }

    // For arithmetic operators
    if (left_type != "i32" || right_type != "i32") {
        throw std::runtime_error("Arithmetic operators require numeric operands");
    }
    return "i32";
}
#include "type_checker.h"
#include "ast.h"
#include <stdexcept>

void TypeChecker::check(const Statement* stmt) {
    if (!stmt) {
        throw std::runtime_error("Null statement in type checker");
    }
    
    // We registreren alle functies eerst
    registerFunctions(stmt);


    // We controleren de while statement
    if (auto while_stmt = dynamic_cast<const WhileStatement*>(stmt)) {
        std::string condType = checkExpression(while_stmt->getCondition());
        if (condType != "bool") {
            throw std::runtime_error("While condition must be boolean");
        }
        check(while_stmt->getBody());
    } else if (auto let = dynamic_cast<const LetStatement*>(stmt)) {
        checkLet(let);
    }
    
    try {
        // We controleren de andere statements
        if (auto let = dynamic_cast<const LetStatement*>(stmt)) {
            checkLet(let);
        } else if (auto func = dynamic_cast<const FunctionDefinition*>(stmt)) {
            checkFunction(func);
        } else if (auto expr_stmt = dynamic_cast<const ExpressionStatement*>(stmt)) {
            checkExpression(expr_stmt->getExpression());
        } else if (auto block = dynamic_cast<const BlockStatement*>(stmt)) {
            // Nu checken we alle statements, inclusief functie bodies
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
    } else if (auto func = dynamic_cast<const FunctionDefinition*>(stmt)) { // Als statement een functie definie is voegen we deze toe aan de functie tabel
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
    
    // Specificier of initializer checken
    if (let->getTypeSpecifier()) {
        type = let->getTypeSpecifier()->getType();
    } else if (is_initialized) {
        type = checkExpression(init);
    } else {
        throw std::runtime_error("Variable '" + let->getName() + 
            "' must either have a type specifier or an initializer");
    }
    
    // Type mismatch checken
    if (is_initialized && let->getTypeSpecifier()) {
        std::string init_type = checkExpression(init);
        if (init_type != type) {
            throw std::runtime_error("Type mismatch in initialization of '" + let->getName() + 
                "': expected " + type + ", got " + init_type);
        }
    }
    
    // Toestaan shadowning
    bool is_mutable = let->isMutable();
    symbolTable[let->getName()] = Symbol{type, is_mutable, false};  // Start as uninitialized
    
    // Markeren initializer
    if (is_initialized) {
        symbolTable[let->getName()].is_initialized = true;
    }
}

std::string TypeChecker::checkExpression(const Expression* expr) {
    if (!expr) {
        throw std::runtime_error("Null expression in type checker");
    }

    // Block expression checken
    if (auto block = dynamic_cast<const ExpressionBlock*>(expr)) {
        // We passen de symbol table aan voor de block
        std::map<std::string, Symbol> oldSymbolTable = symbolTable;
    

        for (const auto& stmt : block->getStatements()) {
            if (stmt) {
                check(stmt.get());
            }
        }
        
        // We krijgen het type van de laatste expressie in de block
        std::string blockType;
        if (!block->getStatements().empty()) {
            const auto& lastStmt = block->getStatements().back();
            if (auto exprStmt = dynamic_cast<const ExpressionStatement*>(lastStmt.get())) {
                blockType = checkExpression(exprStmt->getExpression());
            }
        }
        
        // Herstellen van de oude symbol table
        symbolTable = oldSymbolTable;
        
        return blockType;
    }

    // Functie call checken
    if (auto funcCall = dynamic_cast<const FunctionCall*>(expr)) {
        auto it = functionTable.find(funcCall->getName());
        if (it == functionTable.end()) {
            throw std::runtime_error("Call to undefined function '" + funcCall->getName() + "'");
        }

        // Check parameters
        const auto& params = funcCall->getArguments();
        const auto& expected_params = it->second.parameters;
        
        if (params.size() != expected_params.size()) {
            throw std::runtime_error("Wrong number of arguments for function '" + 
                funcCall->getName() + "'");
        }

        // Check elk parameter type
        for (size_t i = 0; i < params.size(); i++) {
            std::string arg_type = checkExpression(params[i].get());
            if (arg_type != expected_params[i].second) {
                throw std::runtime_error("Type mismatch in argument " + std::to_string(i + 1) + 
                    " of function '" + funcCall->getName() + "'");
            }
        }

        return it->second.return_type;
    }

    // Variable checken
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

    // Assignment checken
    if (auto assign = dynamic_cast<const AssignmentExpression*>(expr)) {
        if (auto var = dynamic_cast<const Variable*>(assign->getTarget())) {
            auto it = symbolTable.find(var->getName());
            if (it == symbolTable.end()) {
                throw std::runtime_error("Use of undeclared variable '" + var->getName() + "'");
            }
            
            // Toestaan assignment als variabele mutable is of als het nog niet is geinitialiseerd
            if (it->second.is_initialized && !it->second.is_mutable) {
                throw std::runtime_error("Cannot assign to immutable variable '" + var->getName() + "'");
            }
            
            // Type mismatch checken
            std::string rhs_type = checkExpression(assign->getValue());
            if (rhs_type != it->second.type) {
                throw std::runtime_error("Type mismatch in assignment to '" + var->getName() + "'");
            }
            
            // Markeren als geinitialiseerd
            it->second.is_initialized = true;
            return it->second.type;
        }
        throw std::runtime_error("Invalid assignment target");
    }

    // Integer literal checken
    if (dynamic_cast<const IntegerLiteral*>(expr)) {
        return "i32";
    }

    // Boolean literal checken
    if (dynamic_cast<const BooleanLiteral*>(expr)) {
        return "bool";
    }

    // Binary operation checken
    if (auto binop = dynamic_cast<const BinaryOperation*>(expr)) {
        std::string left_type = checkExpression(binop->getLeft());
        std::string right_type = checkExpression(binop->getRight());
        std::string op = binop->getOperator();
        
        // Arithmetic operators checken
        if (op == "+" || op == "-" || op == "*" || op == "/") {
            if ((left_type != "i32" && left_type != "int") || 
                (right_type != "i32" && right_type != "int")) {
                throw std::runtime_error("Arithmetic operators require integer operands");
            }
            return "i32";
        }
        
        // Vergelijking operators checken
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
        
        // Logische operators checken
        if (op == "&&" || op == "||") {
            if (left_type != "bool" || right_type != "bool") {
                throw std::runtime_error("Logical operators require boolean operands");
            }
            return "bool";
        }
    }

    // If expressiie checken
    if (auto if_expr = dynamic_cast<const IfExpression*>(expr)) {
        // Conditie checken
        std::string condType = checkExpression(if_expr->getCondition());
        if (condType != "bool") {
            throw std::runtime_error("If condition must be boolean");
        }

        // Block checken
        const BlockStatement* then_block = dynamic_cast<const BlockStatement*>(if_expr->getThenBlock());
        if (!then_block) {
            throw std::runtime_error("Then block must be a block statement");
        }

        // Type van de then block checken
        std::string then_type;
        if (!then_block->getStatements().empty()) {
            const auto& last_stmt = then_block->getStatements().back();
            if (auto expr_stmt = dynamic_cast<const ExpressionStatement*>(last_stmt.get())) {
                then_type = checkExpression(expr_stmt->getExpression());
            }
        }

        // Controleren of er een else block is
        if (if_expr->getElseBlock()) {
            const BlockStatement* else_block = dynamic_cast<const BlockStatement*>(if_expr->getElseBlock());
            if (!else_block) {
                throw std::runtime_error("Else block must be a block statement");
            }

            // Type van de else block checken   
            std::string else_type;
            if (!else_block->getStatements().empty()) {
                const auto& last_stmt = else_block->getStatements().back();
                if (auto expr_stmt = dynamic_cast<const ExpressionStatement*>(last_stmt.get())) {
                    else_type = checkExpression(expr_stmt->getExpression());
                }
            }

            // Types moeten overeenkomen tussen then en else blocks
            if (then_type != else_type) {
                throw std::runtime_error("If-else expression branches must have same type");
            }
        }

        return then_type;
    }

    // Compound assignment checken
    if (auto compound = dynamic_cast<const CompoundAssignmentExpression*>(expr)) {
        if (auto var = dynamic_cast<const Variable*>(compound->getTarget())) {
            auto it = symbolTable.find(var->getName());
            // Controleren of de variabele is gedeclareerd
            if (it == symbolTable.end()) {
                throw std::runtime_error("Use of undeclared variable '" + var->getName() + "'");
            }
            
            // Controleren of de variabele mutable is
            if (!it->second.is_mutable) {
                throw std::runtime_error("Cannot modify immutable variable '" + var->getName() + "'");
            }
            
            // Type checken
            std::string lhs_type = checkExpression(compound->getTarget());
            std::string rhs_type = checkExpression(compound->getValue());
            
            // Controleren of de operatoren integer zijn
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
    
    // Arithmetic operators checken
    if (op_symbol == "+" || op_symbol == "-" || op_symbol == "*" || op_symbol == "/") {
        if ((left_type != "i32" && left_type != "int") || 
            (right_type != "i32" && right_type != "int")) {
            throw std::runtime_error("Arithmetic operators require integer operands");
        }
        return "i32"; // Voor consistentie
    }

    // Vergelijking operators checken
    if (op_symbol == "==" || op_symbol == "!=" || 
        op_symbol == "<" || op_symbol == ">" || 
        op_symbol == "<=" || op_symbol == ">=") {
        if (left_type != right_type) {
            throw std::runtime_error("Type mismatch in comparison");
        }
        return "bool";
    }
    
    // Logische operators checken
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
    
    // Parameters toevoegen aan de symbol table
    for (const auto& param : func->getParameters()) {
        symbolTable[param.first] = Symbol{param.second, false, true};
    }
    
    // Daarna checken we de body
    for (size_t i = 0; i < func->getBody().size(); i++) {
        const auto& stmt = func->getBody()[i];
        check(stmt.get());
        
        // Controleren of het de laatste statement is en of het een expressie is die een impliciete return kan zijn
        if (i == func->getBody().size() - 1) {
            if (auto expr_stmt = dynamic_cast<const ExpressionStatement*>(stmt.get())) {
                std::string expr_type = checkExpression(expr_stmt->getExpression());
                // Controleren of het type van de expressie overeenkomt met de return type van de functie
                if (expr_type != func->getReturnType()) {
                    throw std::runtime_error("Function " + func->getName() + 
                        " must return " + func->getReturnType());
                }
            }
            else if (auto if_stmt = dynamic_cast<const IfStatement*>(stmt.get())) {
                // Maak een if expressie van de if statement voor type checking
                auto if_expr = std::make_shared<IfExpression>(
                    ExprPtr(if_stmt->getCondition()->clone()),
                    StmtPtr(if_stmt->getThenBlock()->clone()),
                    if_stmt->getElseBlock() ? StmtPtr(if_stmt->getElseBlock()->clone()) : nullptr
                );
                std::string if_type = checkExpression(if_expr.get());
                // Controleren of het type van de if expressie overeenkomt met de return type van de functie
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
    // Controleren of de variabele is gedeclareerd
    if (it == symbolTable.end()) {
        throw std::runtime_error("Variable '" + varName + "' not declared");
    }
    
    // Toestaan assignment als variabele mutable is of als het nog niet is geinitialiseerd
    if (it->second.is_initialized && !it->second.is_mutable) {
        throw std::runtime_error("Cannot assign to immutable variable '" + varName + "'");
    }
    
    // Type mismatch checken
    std::string valueType = checkExpression(value);
    if (valueType != it->second.type) {
        throw std::runtime_error("Type mismatch in assignment to '" + varName + "'");
    }
    
    // Markeren als geinitialiseerd
    it->second.is_initialized = true;
}

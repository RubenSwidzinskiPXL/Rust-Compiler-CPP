#pragma once
#include "ast.h"
#include <map>
#include <stdexcept>

class TypeChecker {
private:
    struct Symbol {
        std::string type;
        bool is_mutable;
        bool is_initialized;
    };
    
    std::map<std::string, Symbol> symbolTable;
    
public:
    void check(const Statement* stmt);
    
private:
    void checkLet(const LetStatement* let);
    std::string checkExpression(const Expression* expr);
    std::string checkBinaryOp(const BinaryOperation* op);
    void checkFunction(const FunctionDefinition* func);
    void checkAssignment(const std::string& varName, const Expression* value);
};

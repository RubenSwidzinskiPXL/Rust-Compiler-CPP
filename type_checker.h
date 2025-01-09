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
    
    struct FunctionSignature {
        std::string return_type;
        std::vector<std::pair<std::string, std::string>> parameters;
    };
    
    std::map<std::string, Symbol> symbolTable;
    std::map<std::string, FunctionSignature> functionTable;
    
public:
    void check(const Statement* stmt);
    
private:
    void registerFunctions(const Statement* stmt);
    void checkLet(const LetStatement* let);
    std::string checkExpression(const Expression* expr);
    std::string checkBinaryOp(const BinaryOperation* op);
    void checkFunction(const FunctionDefinition* func);
    void checkAssignment(const std::string& varName, const Expression* value);
};

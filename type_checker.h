#pragma once
#include "ast.h"
#include <map>
#include <string>

// Valideert type correctheid van de AST door static type checking
class TypeChecker {
public:
    void check(const Statement* stmt); // Startpunt voor type checking van de AST
    
private:
    struct Symbol {
        std::string type; // Type van de variabele
        bool is_mutable;
        bool is_initialized;
    };
    
    struct FunctionSignature {
        std::string return_type;
        std::vector<std::pair<std::string, std::string>> parameters; // (naam, type) voor parameters
    };
    
    std::map<std::string, Symbol> symbolTable; // Scope variabelen
    std::map<std::string, FunctionSignature> functionTable; // Functie definities

    void registerFunctions(const Statement* stmt); // Functie definities verzamelen
    void checkLet(const LetStatement* let); // Let statements valideren
    std::string checkExpression(const Expression* expr); // Type checking voor expressies
    std::string checkBinaryOp(const BinaryOperation* op); // Type checking voor binary operaties
    void checkFunction(const FunctionDefinition* func); // Functie definities valideren
    void checkAssignment(const std::string& varName, const Expression* value); // Assignment statements valideren
};

#pragma once
#include <map>
#include <string>
#include <memory>
#include "ast.h"

class Interpreter {
public:
    Interpreter();
    void interpret(const std::vector<std::unique_ptr<Statement>>& statements);
    ~Interpreter();
    
private:
    struct Value { // Waardes opslaan
        enum class Type { Int, Bool };
        Type type;
        bool is_mutable;
        union {
            int int_val;
            bool bool_val;
        };
        
        Value();
        Value(int v, bool mut = false);
        Value(bool v, bool mut = false);
        Value(const Value& other);
        Value& operator=(const Value& other);
    };

    struct StackFrame { // Beheer scope van variabelen
        std::map<std::string, Value> variables;
        StackFrame* parent; // Voor nested scopes
        
        explicit StackFrame(StackFrame* p = nullptr);
    };

    /* Scope Management:
    1. Elke block krijgt eigen StackFrame
    2. Variables worden opgezocht in chain van frames*/

    StackFrame* current_frame; // Huidige scope
    std::map<std::string, const FunctionDefinition*> functions;

    Value evaluateExpression(const Expression* expr); // Expressies evalueren
    void executeStatement(const Statement* stmt); // Statements uitvoeren
    void executeFunctionCall(const std::string& name, const std::vector<Value>& args); // Functie calls uitvoeren
    Value getValue(const std::string& name); // Waarde ophalen
    void setValue(const std::string& name, const Value& value); // Waarde instellen
    Value evaluateInitializer(const Expression* init); // Initializer evalueren
};

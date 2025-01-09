#pragma once
#include <map>
#include <string>
#include <memory>
#include "ast.h"

class Interpreter {
private:
    struct Value {
        enum class Type { Int, Bool };
        Type type;
        bool is_mutable;
        union {
            int int_val;
            bool bool_val;
        };
        
        Value() : type(Type::Int), is_mutable(false), int_val(0) {}
        Value(int v, bool mut = false) : type(Type::Int), is_mutable(mut), int_val(v) {}
        Value(bool v, bool mut = false) : type(Type::Bool), is_mutable(mut), bool_val(v) {}
        
        Value(const Value& other) : type(other.type), is_mutable(other.is_mutable) {
            if (type == Type::Int) {
                int_val = other.int_val;
            } else {
                bool_val = other.bool_val;
            }
        }
        
        Value& operator=(const Value& other) {
            type = other.type;
            is_mutable = other.is_mutable;
            if (type == Type::Int) {
                int_val = other.int_val;
            } else {
                bool_val = other.bool_val;
            }
            return *this;
        }
    };

    struct StackFrame {
        std::map<std::string, Value> variables;
        StackFrame* parent;
        
        StackFrame(StackFrame* p = nullptr) : parent(p) {}
    };

    StackFrame* current_frame;
    std::map<std::string, const FunctionDefinition*> functions;

public:
    Interpreter() : current_frame(nullptr) {}
    
    void interpret(const std::vector<std::unique_ptr<Statement>>& statements);
    
    ~Interpreter() {
        while (current_frame) {
            StackFrame* old_frame = current_frame;
            current_frame = current_frame->parent;
            delete old_frame;
        }
    }
    
private:
    Value evaluateExpression(const Expression* expr);
    void executeStatement(const Statement* stmt);
    void executeFunctionCall(const std::string& name, const std::vector<Value>& args);
    Value getValue(const std::string& name);
    void setValue(const std::string& name, const Value& value);
    Value evaluateInitializer(const Expression* init);
};

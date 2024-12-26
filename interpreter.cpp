#include "interpreter.h"
#include <iostream>
#include <stdexcept>

void Interpreter::interpret(const std::vector<std::unique_ptr<Statement>>& statements) {
    // First pass: collect all function definitions
    for (const auto& stmt : statements) {
        if (auto func = dynamic_cast<const FunctionDefinition*>(stmt.get())) {
            functions[func->getName()] = func;
        }
    }
    
    // Find and execute main function
    auto main_it = functions.find("main");
    if (main_it == functions.end()) {
        throw std::runtime_error("No main function found");
    }
    
    // Create new stack frame for main
    current_frame = new StackFrame();
    executeFunctionCall("main", {});
}

Interpreter::Value Interpreter::evaluateExpression(const Expression* expr) {
    if (!expr) {
        throw std::runtime_error("Null expression in interpreter");
    }

    if (auto intLit = dynamic_cast<const IntegerLiteral*>(expr)) {
        return Value(intLit->getValue());
    }
    if (auto boolLit = dynamic_cast<const BooleanLiteral*>(expr)) {
        return Value(boolLit->getValue());
    }
    if (auto var = dynamic_cast<const Variable*>(expr)) {
        return getValue(var->getName());
    }
    if (auto assign = dynamic_cast<const AssignmentExpression*>(expr)) {
        if (auto var = dynamic_cast<const Variable*>(assign->getTarget())) {
            // Check if variable exists and is mutable
            StackFrame* frame = current_frame;
            bool found = false;
            bool is_mutable = false;
            while (frame) {
                auto it = frame->variables.find(var->getName());
                if (it != frame->variables.end()) {
                    found = true;
                    is_mutable = true;  // For now, assume all variables are mutable
                    break;
                }
                frame = frame->parent;
            }
            
            if (!found) {
                throw std::runtime_error("Variable not found: " + var->getName());
            }
            if (!is_mutable) {
                throw std::runtime_error("Cannot assign to immutable variable '" + var->getName() + "'");
            }
            
            Value rhs = evaluateExpression(assign->getValue());
            setValue(var->getName(), rhs);
            return rhs;
        }
        throw std::runtime_error("Invalid assignment target");
    }
    if (dynamic_cast<const TypeSpecifier*>(expr)) {
        // TypeSpecifier is only used during type checking, not during interpretation
        return Value(0);  // Return a dummy value since this won't be used
    }
    if (auto binop = dynamic_cast<const BinaryOperation*>(expr)) {
        std::string op = binop->getOperator();
        Value left = evaluateExpression(binop->getLeft());
        Value right = evaluateExpression(binop->getRight());
        
        // Handle arithmetic operations
        if (op == "+" || op == "-" || op == "*" || op == "/") {
            if (left.type != Value::Type::Int || right.type != Value::Type::Int) {
                throw std::runtime_error("Type mismatch in arithmetic operation");
            }
            
            if (op == "+") return Value(left.int_val + right.int_val);
            if (op == "-") return Value(left.int_val - right.int_val);
            if (op == "*") return Value(left.int_val * right.int_val);
            if (op == "/") {
                if (right.int_val == 0) throw std::runtime_error("Division by zero");
                return Value(left.int_val / right.int_val);
            }
        }
        
        // Handle comparison operations
        if (op == "==" || op == "!=" || op == "<" || op == ">" || op == "<=" || op == ">=") {
            if (left.type != right.type) {
                throw std::runtime_error("Type mismatch in comparison");
            }
            
            if (left.type == Value::Type::Int) {
                if (op == "==") return Value(left.int_val == right.int_val);
                if (op == "!=") return Value(left.int_val != right.int_val);
                if (op == "<")  return Value(left.int_val < right.int_val);
                if (op == ">")  return Value(left.int_val > right.int_val);
                if (op == "<=") return Value(left.int_val <= right.int_val);
                if (op == ">=") return Value(left.int_val >= right.int_val);
            } else {
                if (op == "==") return Value(left.bool_val == right.bool_val);
                if (op == "!=") return Value(left.bool_val != right.bool_val);
            }
        }
        
        // Handle logical operations
        if (op == "&&" || op == "||") {
            if (left.type != Value::Type::Bool || right.type != Value::Type::Bool) {
                throw std::runtime_error("Logical operators require boolean operands");
            }
            if (op == "&&") return Value(left.bool_val && right.bool_val);
            if (op == "||") return Value(left.bool_val || right.bool_val);
        }
    }
    
    if (auto strLit = dynamic_cast<const StringLiteral*>(expr)) {
        // For now, we don't have a string type in Value, so this shouldn't actually happen
        throw std::runtime_error("String literals not supported in this version");
    }
    
    throw std::runtime_error("Unknown expression type in interpreter");
}

void Interpreter::executeStatement(const Statement* stmt) {
    if (auto let = dynamic_cast<const LetStatement*>(stmt)) {
        if (let->getInitializer()) {
            Value val = evaluateExpression(let->getInitializer());
            val.is_mutable = let->isMutable();  // Set mutability based on let statement
            current_frame->variables[let->getName()] = val;
        } else {
            // Initialize with default value based on type
            if (let->getTypeSpecifier()->getType() == "i32") {
                current_frame->variables[let->getName()] = Value(0, let->isMutable());
            } else if (let->getTypeSpecifier()->getType() == "bool") {
                current_frame->variables[let->getName()] = Value(false, let->isMutable());
            }
        }
    }
    else if (auto print = dynamic_cast<const PrintStatement*>(stmt)) {
        if (auto var = dynamic_cast<const Variable*>(print->getExpression())) {
            std::string varName = var->getName();
            // Remove braces if present
            if (varName.front() == '{' && varName.back() == '}') {
                varName = varName.substr(1, varName.length() - 2);
            }
            Value val = getValue(varName);
            if (val.type == Value::Type::Int) {
                std::cout << val.int_val << std::endl;
            } else {
                std::cout << (val.bool_val ? "true" : "false") << std::endl;
            }
        } else if (auto strLit = dynamic_cast<const StringLiteral*>(print->getExpression())) {
            // Handle string literal by extracting variable name from within braces
            std::string content = strLit->getValue();
            // Remove the quotes if they exist
            if (content.front() == '"' && content.back() == '"') {
                content = content.substr(1, content.length() - 2);
            }
            if (content.front() == '{' && content.back() == '}') {
                std::string varName = content.substr(1, content.length() - 2);
                Value val = getValue(varName);
                if (val.type == Value::Type::Int) {
                    std::cout << val.int_val << std::endl;
                } else {
                    std::cout << (val.bool_val ? "true" : "false") << std::endl;
                }
            } else {
                throw std::runtime_error("Invalid print format - expected {variable}");
            }
        } else {
            // Regular print statement
            Value val = evaluateExpression(print->getExpression());
            if (val.type == Value::Type::Int) {
                std::cout << val.int_val << std::endl;
            } else {
                std::cout << (val.bool_val ? "true" : "false") << std::endl;
            }
        }
    }
    else if (auto block = dynamic_cast<const BlockStatement*>(stmt)) {
        StackFrame* old_frame = current_frame;
        current_frame = new StackFrame(old_frame);
        
        for (const auto& s : block->getStatements()) {
            executeStatement(s.get());
        }
        
        delete current_frame;
        current_frame = old_frame;
    }
    else if (auto expr_stmt = dynamic_cast<const ExpressionStatement*>(stmt)) {
        try {
            evaluateExpression(expr_stmt->getExpression());
        } catch (const std::runtime_error& e) {
            // Add more context to the error
            throw std::runtime_error(std::string("Runtime error in expression: ") + e.what());
        }
    }
}

Interpreter::Value Interpreter::getValue(const std::string& name) {
    StackFrame* frame = current_frame;
    while (frame) {
        auto it = frame->variables.find(name);
        if (it != frame->variables.end()) {
            return it->second;
        }
        frame = frame->parent;
    }
    throw std::runtime_error("Variable not found: " + name);
}

void Interpreter::setValue(const std::string& name, const Value& value) {
    StackFrame* frame = current_frame;
    while (frame) {
        auto it = frame->variables.find(name);
        if (it != frame->variables.end()) {
            it->second = value;
            return;
        }
        frame = frame->parent;
    }
    throw std::runtime_error("Variable not found: " + name);
}

void Interpreter::executeFunctionCall(const std::string& name, const std::vector<Value>& args) {
    auto func_it = functions.find(name);
    if (func_it == functions.end()) {
        throw std::runtime_error("Function not found: " + name);
    }
    
    const FunctionDefinition* func = func_it->second;
    if (args.size() != func->getParameters().size()) {
        throw std::runtime_error("Wrong number of arguments for function: " + name);
    }
    
    // Create new stack frame for function call
    StackFrame* old_frame = current_frame;
    current_frame = new StackFrame(nullptr); // Functions don't need access to outer scope
    
    // Set up parameters
    auto param_it = func->getParameters().begin();
    auto arg_it = args.begin();
    while (param_it != func->getParameters().end() && arg_it != args.end()) {
        current_frame->variables[*param_it] = *arg_it;
        ++param_it;
        ++arg_it;
    }
    
    // Execute function body
    for (const auto& stmt : func->getBody()) {
        executeStatement(stmt.get());
    }
    
    // Clean up
    delete current_frame;
    current_frame = old_frame;
}
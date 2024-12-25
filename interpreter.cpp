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
    if (auto intLit = dynamic_cast<const IntegerLiteral*>(expr)) {
        return Value(intLit->getValue());
    }
    if (auto boolLit = dynamic_cast<const BooleanLiteral*>(expr)) {
        return Value(boolLit->getValue());
    }
    if (auto var = dynamic_cast<const Variable*>(expr)) {
        return getValue(var->getName());
    }
    if (auto binop = dynamic_cast<const BinaryOperation*>(expr)) {
        std::string op = binop->getOperator();
        
        // Handle multiplication and division first
        if (op == "*" || op == "/") {
            Value left = evaluateExpression(binop->getLeft());
            Value right = evaluateExpression(binop->getRight());
            
            if (left.type != Value::Type::Int || right.type != Value::Type::Int) {
                throw std::runtime_error("Type mismatch in arithmetic operation");
            }
            
            if (op == "*") return Value(left.int_val * right.int_val);
            if (op == "/") {
                if (right.int_val == 0) throw std::runtime_error("Division by zero");
                return Value(left.int_val / right.int_val);
            }
        }
        
        // Then handle addition and subtraction
        if (op == "+" || op == "-") {
            Value left = evaluateExpression(binop->getLeft());
            Value right = evaluateExpression(binop->getRight());
            
            if (left.type != Value::Type::Int || right.type != Value::Type::Int) {
                throw std::runtime_error("Type mismatch in arithmetic operation");
            }
            
            if (op == "+") return Value(left.int_val + right.int_val);
            if (op == "-") return Value(left.int_val - right.int_val);
        }
        
        // Comparison operators
        if (op == "==" || op == "!=" || op == "<" || op == ">" || op == "<=" || op == ">=") {
            Value left = evaluateExpression(binop->getLeft());
            Value right = evaluateExpression(binop->getRight());
            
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
        
        // Logical operators
        if (op == "&&" || op == "||") {
            Value left = evaluateExpression(binop->getLeft());
            Value right = evaluateExpression(binop->getRight());
            
            if (left.type != Value::Type::Bool || right.type != Value::Type::Bool) {
                throw std::runtime_error("Logical operators require boolean operands");
            }
            if (op == "&&") return Value(left.bool_val && right.bool_val);
            if (op == "||") return Value(left.bool_val || right.bool_val);
        }
    }
    
    if (auto assign = dynamic_cast<const AssignmentExpression*>(expr)) {
        Value rhs = evaluateExpression(assign->getValue());
        if (auto var = dynamic_cast<const Variable*>(assign->getTarget())) {
            setValue(var->getName(), rhs);
            return rhs;
        }
        throw std::runtime_error("Invalid assignment target");
    }
    
    throw std::runtime_error("Unknown expression type in interpreter");
}

void Interpreter::executeStatement(const Statement* stmt) {
    if (auto let = dynamic_cast<const LetStatement*>(stmt)) {
        Value val = evaluateExpression(let->getInitializer());
        current_frame->variables[let->getName()] = val;
    }
    else if (auto if_stmt = dynamic_cast<const IfStatement*>(stmt)) {
        Value cond = evaluateExpression(if_stmt->getCondition());
        if (cond.type != Value::Type::Bool) {
            throw std::runtime_error("If condition must be boolean");
        }
        if (cond.bool_val) {
            executeStatement(if_stmt->getThenBlock());
        } else if (if_stmt->getElseBlock()) {
            executeStatement(if_stmt->getElseBlock());
        }
    }
    else if (auto while_stmt = dynamic_cast<const WhileStatement*>(stmt)) {
        while (true) {
            Value cond = evaluateExpression(while_stmt->getCondition());
            if (cond.type != Value::Type::Bool) {
                throw std::runtime_error("While condition must be boolean");
            }
            if (!cond.bool_val) break;
            executeStatement(while_stmt->getBody());
        }
    }
    else if (auto print = dynamic_cast<const PrintStatement*>(stmt)) {
        if (auto var = dynamic_cast<const Variable*>(print->getExpression())) {
            // Strip "{" and "}" from variable name if present
            std::string varName = var->getName();
            if (varName.front() == '{' && varName.back() == '}') {
                varName = varName.substr(1, varName.length() - 2);
                Value val = getValue(varName);
                if (val.type == Value::Type::Int) {
                    std::cout << val.int_val << std::endl;
                } else {
                    std::cout << (val.bool_val ? "true" : "false") << std::endl;
                }
                return;
            }
        }
        // If not a variable with braces, evaluate normally
        Value val = evaluateExpression(print->getExpression());
        if (val.type == Value::Type::Int) {
            std::cout << val.int_val << std::endl;
        } else {
            std::cout << (val.bool_val ? "true" : "false") << std::endl;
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
        evaluateExpression(expr_stmt->getExpression());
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
#include "optimizer.h"
#include "ast.h"
#include <memory>
#include <stdexcept>

ExprPtr Optimizer::optimizeExpression(const Expression* expr) {
    if (!expr) {
        throw std::runtime_error("Null expression in optimizer");
    }
    
    if (auto binop = dynamic_cast<const BinaryOperation*>(expr)) {
        return optimizeBinaryOp(binop);
    }
    // If it's not a BinaryOperation, make a copy
    return ExprPtr(expr->clone());
}

ExprPtr Optimizer::optimizeBinaryOp(const BinaryOperation* binop) {
    // Recursively optimize left and right operands
    ExprPtr left = optimizeExpression(binop->getLeft());
    ExprPtr right = optimizeExpression(binop->getRight());
    
    // Check if both operands are constants
    auto left_literal = dynamic_cast<const IntegerLiteral*>(left.get());
    auto right_literal = dynamic_cast<const IntegerLiteral*>(right.get());
    
    if (left_literal && right_literal) {
        // Constant folding for two integer literals
        int result;
        std::string op = binop->getOperator();
        
        if (op == "+") result = left_literal->getValue() + right_literal->getValue();
        else if (op == "-") result = left_literal->getValue() - right_literal->getValue();
        else if (op == "*") result = left_literal->getValue() * right_literal->getValue();
        else if (op == "/") {
            if (right_literal->getValue() == 0) {
                throw std::runtime_error("Division by zero");
            }
            result = left_literal->getValue() / right_literal->getValue();
        }
        else {
            // If the operator cannot be optimized,
            // create a new BinaryOperation
            return std::make_shared<BinaryOperation>(
                std::move(left), op, std::move(right));
        }
        
        return std::make_shared<IntegerLiteral>(result);
    }
    
    // If we can't optimize, create a new BinaryOperation
    return std::make_shared<BinaryOperation>(
        std::move(left), binop->getOperator(), std::move(right));
}

#include "optimizer.h"

void Optimizer::optimize(const Statement* stmt) {
    if (auto let = dynamic_cast<const LetStatement*>(stmt)) {
        // Optimize let statement's initializer
        ExprPtr optimized = optimizeExpression(let->getInitializer());
        // TODO: Update the let statement with optimized expression
    } else if (auto func = dynamic_cast<const FunctionDefinition*>(stmt)) {
        // Optimize function body
        for (const auto& stmt : func->getBody()) {
            optimize(stmt.get());
        }
    }
}

ExprPtr Optimizer::optimizeExpression(const Expression* expr) {
    if (auto binop = dynamic_cast<const BinaryOperation*>(expr)) {
        return optimizeBinaryOp(binop);
    }
    // For other expressions, return a clone for now
    return ExprPtr(expr->clone());
}

ExprPtr Optimizer::optimizeBinaryOp(const BinaryOperation* binop) {
    ExprPtr left = optimizeExpression(binop->getLeft());
    ExprPtr right = optimizeExpression(binop->getRight());
    
    // Try to evaluate constant expressions
    auto left_literal = dynamic_cast<const IntegerLiteral*>(left.get());
    auto right_literal = dynamic_cast<const IntegerLiteral*>(right.get());
    
    if (left_literal && right_literal) {
        int left_val = left_literal->getValue();
        int right_val = right_literal->getValue();
        
        // Constant folding
        if (binop->getOperator() == "+") {
            return ExprPtr(new IntegerLiteral(left_val + right_val));
        } else if (binop->getOperator() == "*") {
            return ExprPtr(new IntegerLiteral(left_val * right_val));
        }
    }
    
    // If no optimization possible, return new binary operation with optimized operands
    return ExprPtr(new BinaryOperation(left, binop->getOperator(), right));
}

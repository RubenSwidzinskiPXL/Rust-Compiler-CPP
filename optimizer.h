#pragma once
#include "ast.h"
#include <memory>

class Optimizer {
public:
    void optimize(const Statement* stmt);
    ExprPtr optimizeExpression(const Expression* expr);
    
private:
    ExprPtr optimizeBinaryOp(const BinaryOperation* binop);
};

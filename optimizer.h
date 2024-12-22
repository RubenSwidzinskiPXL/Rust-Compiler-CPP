#pragma once
#include "ast.h"
#include <memory>

class Optimizer {
public:
    ExprPtr optimizeExpression(const Expression* expr);
    
private:
    ExprPtr optimizeBinaryOp(const BinaryOperation* binop);
};

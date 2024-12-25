#include "ast.h"

void ASTNode::printIndent(int indent) const {
    for (int i = 0; i < indent; ++i) std::cout << "  ";
}

// IntegerLiteral implementations
IntegerLiteral::IntegerLiteral(int v) : value(v) {}
int IntegerLiteral::getValue() const { return value; }
std::string IntegerLiteral::getType() const { return "int"; }
ExprPtr IntegerLiteral::clone() const { 
    return std::make_shared<IntegerLiteral>(value); 
}
void IntegerLiteral::print(int indent) const {
    printIndent(indent);
    std::cout << "IntegerLiteral: " << value << std::endl;
}

// BooleanLiteral implementations
BooleanLiteral::BooleanLiteral(bool val) : value(val) {}
std::string BooleanLiteral::getType() const { return "bool"; }
ExprPtr BooleanLiteral::clone() const { 
    return std::make_shared<BooleanLiteral>(value); 
}
void BooleanLiteral::print(int indent) const {
    printIndent(indent);
    std::cout << "BooleanLiteral: " << (value ? "true" : "false") << std::endl;
}

// Variable implementations
Variable::Variable(const std::string& n) : name(n) {}
const std::string& Variable::getName() const { return name; }
std::string Variable::getType() const { return "unknown"; }
ExprPtr Variable::clone() const { 
    return std::make_shared<Variable>(name); 
}
void Variable::print(int indent) const {
    printIndent(indent);
    std::cout << "Variable: " << name << std::endl;
}

// BinaryOperation implementations
BinaryOperation::BinaryOperation(ExprPtr l, std::string o, ExprPtr r)
    : left(std::move(l)), op(std::move(o)), right(std::move(r)) {}

std::string BinaryOperation::getType() const {
    if (op == "+" || op == "-" || op == "*" || op == "/") return "int";
    if (op == "==" || op == "!=" || op == "<" || op == ">" || 
        op == "<=" || op == ">=" || op == "&&" || op == "||") return "bool";
    return "unknown";
}

const Expression* BinaryOperation::getLeft() const { return left.get(); }
const Expression* BinaryOperation::getRight() const { return right.get(); }
const std::string& BinaryOperation::getOperator() const { return op; }
ExprPtr BinaryOperation::clone() const {
    return std::make_shared<BinaryOperation>(
        left->clone(), 
        op, 
        right->clone()
    );
}
void BinaryOperation::print(int indent) const {
    printIndent(indent);
    std::cout << "BinaryOp: " << op << std::endl;
    left->print(indent + 1);
    right->print(indent + 1);
}

// LetStatement implementations
LetStatement::LetStatement(const std::string& n, bool mut, ExprPtr init)
    : name(n), is_mutable(mut), initializer(std::move(init)) {}
const std::string& LetStatement::getName() const { return name; }
bool LetStatement::isMutable() const { return is_mutable; }
const Expression* LetStatement::getInitializer() const { return initializer.get(); }
void LetStatement::print(int indent) const {
    printIndent(indent);
    std::cout << "Let " << (is_mutable ? "mut " : "") << name << std::endl;
    initializer->print(indent + 1);
}

// FunctionDefinition implementations
FunctionDefinition::FunctionDefinition(const std::string& n, 
                                     const std::vector<std::string>& param_names,
                                     const std::string& ret_type, 
                                     std::vector<StmtPtr> b)
    : name(n), return_type(ret_type), body(std::move(b)) {
    parameters.reserve(param_names.size());
    for (const auto& param : param_names) {
        parameters.emplace_back(param, "int");
    }
}

const std::string& FunctionDefinition::getName() const { return name; }
const std::string& FunctionDefinition::getReturnType() const { return return_type; }
const std::vector<StmtPtr>& FunctionDefinition::getBody() const { return body; }
const std::vector<std::pair<std::string, std::string>>& FunctionDefinition::getParameters() const { return parameters; }

std::string FunctionDefinition::getParameterType(const std::string& param_name) const {
    for (const auto& param : parameters) {
        if (param.first == param_name) {
            return param.second;
        }
    }
    throw std::runtime_error("Parameter " + param_name + " not found");
}

void FunctionDefinition::print(int indent) const {
    printIndent(indent);
    std::cout << "Function: " << name << " -> " << return_type << std::endl;
    for (const auto& param : parameters) {
        printIndent(indent + 1);
        std::cout << "Param: " << param.first << ": " << param.second << std::endl;
    }
    for (const auto& stmt : body) {
        if (stmt) {
            stmt->print(indent + 1);
        }
    }
}

// ReturnStatement implementations
ReturnStatement::ReturnStatement(ExprPtr expr) : expression(std::move(expr)) {}
const Expression* ReturnStatement::getExpression() const { return expression.get(); }
void ReturnStatement::print(int indent) const {
    printIndent(indent);
    std::cout << "Return" << std::endl;
    if (expression) {
        expression->print(indent + 1);
    }
}

// IfStatement implementations
IfStatement::IfStatement(ExprPtr cond, StmtPtr then_stmt, StmtPtr else_stmt)
    : condition(std::move(cond)), then_block(std::move(then_stmt)), else_block(std::move(else_stmt)) {}

const Expression* IfStatement::getCondition() const { return condition.get(); }
const Statement* IfStatement::getThenBlock() const { return then_block.get(); }
const Statement* IfStatement::getElseBlock() const { return else_block.get(); }

void IfStatement::print(int indent) const {
    printIndent(indent);
    std::cout << "If Statement" << std::endl;
    condition->print(indent + 1);
    then_block->print(indent + 1);
    if (else_block) {
        printIndent(indent);
        std::cout << "Else" << std::endl;
        else_block->print(indent + 1);
    }
}

// BlockStatement implementations
BlockStatement::BlockStatement(std::vector<StmtPtr> stmts)
    : statements(std::move(stmts)) {}

const std::vector<StmtPtr>& BlockStatement::getStatements() const { 
    return statements; 
}

void BlockStatement::print(int indent) const {
    printIndent(indent);
    std::cout << "Block Statement" << std::endl;
    for (const auto& stmt : statements) {
        if (stmt) {
            stmt->print(indent + 1);
        }
    }
}

// PrintStatement implementations
PrintStatement::PrintStatement(ExprPtr expr) 
    : expression(std::move(expr)) {}

void PrintStatement::print(int indent) const {
    printIndent(indent);
    std::cout << "Print Statement" << std::endl;
    expression->print(indent + 1);
}

// WhileStatement implementations
WhileStatement::WhileStatement(ExprPtr cond, StmtPtr b) : condition(std::move(cond)), body(std::move(b)) {}
void WhileStatement::print(int indent) const {
    printIndent(indent);
    std::cout << "While Statement" << std::endl;
    condition->print(indent + 1);
    body->print(indent + 1);
}

// ExpressionStatement implementations
ExpressionStatement::ExpressionStatement(ExprPtr expr) : expression(std::move(expr)) {}
void ExpressionStatement::print(int indent) const {
    printIndent(indent);
    std::cout << "Expression Statement" << std::endl;
    expression->print(indent + 1);
}

AssignmentExpression::AssignmentExpression(ExprPtr l, ExprPtr r)
    : lhs(std::move(l)), rhs(std::move(r)) {}

ExprPtr AssignmentExpression::clone() const {
    return std::make_shared<AssignmentExpression>(
        lhs->clone(),
        rhs->clone()
    );
}

std::string AssignmentExpression::getType() const {
    return rhs->getType();
}

void AssignmentExpression::print(int indent) const {
    printIndent(indent);
    std::cout << "Assignment:" << std::endl;
    printIndent(indent + 1);
    std::cout << "LHS:" << std::endl;
    lhs->print(indent + 2);
    printIndent(indent + 1);
    std::cout << "RHS:" << std::endl;
    rhs->print(indent + 2);
}
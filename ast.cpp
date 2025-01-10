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

// StringLiteral implementations
StringLiteral::StringLiteral(const std::string& v) : value(v) {}
const std::string& StringLiteral::getValue() const { return value; }
std::string StringLiteral::getType() const { return "string"; }
ExprPtr StringLiteral::clone() const {
    return std::make_shared<StringLiteral>(value);
}
void StringLiteral::print(int indent) const {
    printIndent(indent);
    std::cout << "StringLiteral: " << value << std::endl;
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

// TypeSpecifier implementations
TypeSpecifier::TypeSpecifier(const std::string& name) : type_name(name) {}
std::string TypeSpecifier::getType() const { return type_name; }
ExprPtr TypeSpecifier::clone() const { 
    return std::make_shared<TypeSpecifier>(type_name); 
}
void TypeSpecifier::print(int indent) const {
    printIndent(indent);
    std::cout << "Type: " << type_name << std::endl;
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
    return std::make_shared<BinaryOperation>(left->clone(), op, right->clone());
}
void BinaryOperation::print(int indent) const {
    left->print(indent + 1);
    right->print(indent + 1);
}

// UnaryOperation implementations
UnaryOperation::UnaryOperation(std::string o, ExprPtr expr)
    : op(std::move(o)), operand(std::move(expr)) {}
std::string UnaryOperation::getType() const {
    if (op == "-") return "int";
    if (op == "!") return "bool";
    return "unknown";
}
const Expression* UnaryOperation::getOperand() const { return operand.get(); }
const std::string& UnaryOperation::getOperator() const { return op; }
ExprPtr UnaryOperation::clone() const {
    return std::make_shared<UnaryOperation>(op, operand->clone());
}
void UnaryOperation::print(int indent) const {
    printIndent(indent);
    std::cout << "UnaryOperation: " << op << std::endl;
    operand->print(indent + 1);
}

// AssignmentExpression implementations
AssignmentExpression::AssignmentExpression(ExprPtr l, ExprPtr r)
    : lhs(std::move(l)), rhs(std::move(r)) {}
ExprPtr AssignmentExpression::clone() const {
    return std::make_shared<AssignmentExpression>(lhs->clone(), rhs->clone());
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

// CompoundAssignmentExpression implementations
CompoundAssignmentExpression::CompoundAssignmentExpression(ExprPtr l, std::string op, ExprPtr r)
    : lhs(std::move(l)), operator_type(std::move(op)), rhs(std::move(r)) {}
std::string CompoundAssignmentExpression::getType() const { return lhs->getType(); }
ExprPtr CompoundAssignmentExpression::clone() const {
    return std::make_shared<CompoundAssignmentExpression>(lhs->clone(), operator_type, rhs->clone());
}
const Expression* CompoundAssignmentExpression::getTarget() const { return lhs.get(); }
const Expression* CompoundAssignmentExpression::getValue() const { return rhs.get(); }
const std::string& CompoundAssignmentExpression::getOperator() const { return operator_type; }
void CompoundAssignmentExpression::print(int indent) const {
    printIndent(indent);
    std::cout << "CompoundAssignment (" << operator_type << "):" << std::endl;
    printIndent(indent + 1);
    std::cout << "LHS:" << std::endl;
    lhs->print(indent + 2);
    printIndent(indent + 1);
    std::cout << "RHS:" << std::endl;
    rhs->print(indent + 2);
}

// FunctionCall implementations
FunctionCall::FunctionCall(const std::string& n, std::vector<ExprPtr> args)
    : name(n), arguments(std::move(args)) {}
const std::string& FunctionCall::getName() const { return name; }
const std::vector<ExprPtr>& FunctionCall::getArguments() const { return arguments; }
std::string FunctionCall::getType() const { return "unknown"; }
ExprPtr FunctionCall::clone() const {
    std::vector<ExprPtr> new_args;
    for (const auto& arg : arguments) {
        new_args.push_back(arg->clone());
    }
    return std::make_shared<FunctionCall>(name, std::move(new_args));
}
void FunctionCall::print(int indent) const {
    printIndent(indent);
    std::cout << "Function Call: " << name << std::endl;
    for (const auto& arg : arguments) {
        arg->print(indent + 1);
    }
}

// IfExpression implementations
IfExpression::IfExpression(ExprPtr cond, StmtPtr then_b, StmtPtr else_b)
    : condition(std::move(cond)), then_block(std::move(then_b)), else_block(std::move(else_b)) {}
const Expression* IfExpression::getCondition() const { return condition.get(); }
const Statement* IfExpression::getThenBlock() const { return then_block.get(); }
const Statement* IfExpression::getElseBlock() const { return else_block.get(); }
std::string IfExpression::getType() const { return "unknown"; }
ExprPtr IfExpression::clone() const {
    return std::make_shared<IfExpression>(
        condition->clone(),
        StmtPtr(then_block->clone()),
        else_block ? StmtPtr(else_block->clone()) : nullptr
    );
}
void IfExpression::print(int indent) const {
    printIndent(indent);
    std::cout << "If Expression:" << std::endl;
    condition->print(indent + 1);
    then_block->print(indent + 1);
    if (else_block) {
        printIndent(indent);
        std::cout << "Else:" << std::endl;
        else_block->print(indent + 1);
    }
}

// ExpressionBlock implementations
ExpressionBlock::ExpressionBlock(std::vector<std::unique_ptr<Statement>> statements)
    : statements_(std::move(statements)) {}
const std::vector<std::unique_ptr<Statement>>& ExpressionBlock::getStatements() const {
    return statements_;
}
std::string ExpressionBlock::getType() const {
    if (!statements_.empty()) {
        if (auto* exprStmt = dynamic_cast<ExpressionStatement*>(statements_.back().get())) {
            return exprStmt->getExpression()->getType();
        }
    }
    return "void";
}
void ExpressionBlock::print(int indent) const {
    std::string indentation(indent, ' ');
    std::cout << indentation << "ExpressionBlock {\n";
    for (const auto& stmt : statements_) {
        stmt->print(indent + 2);
    }
    std::cout << indentation << "}\n";
}
ExprPtr ExpressionBlock::clone() const {
    std::vector<std::unique_ptr<Statement>> clonedStmts;
    for (const auto& stmt : statements_) {
        clonedStmts.push_back(std::unique_ptr<Statement>(stmt->clone()));
    }
    return std::make_unique<ExpressionBlock>(std::move(clonedStmts));
}

// Statement Implementations

// LetStatement implementations
const std::string& LetStatement::getName() const { return name; }
bool LetStatement::isMutable() const { return is_mutable; }
const Expression* LetStatement::getInitializer() const { return initializer.get(); }
const Expression* LetStatement::getTypeSpecifier() const { return type_specifier.get(); }
void LetStatement::print(int indent) const {
    printIndent(indent);
    std::cout << "Let " << (is_mutable ? "mut " : "") << name;
    if (type_specifier) {
        std::cout << " : ";
        type_specifier->print(0);
    }
    if (initializer) {
        std::cout << " = ";
        initializer->print(0);
    }
    std::cout << std::endl;
}
Statement* LetStatement::clone() const {
    return new LetStatement(
        name,
        is_mutable,
        type_specifier ? type_specifier->clone() : nullptr,
        initializer ? initializer->clone() : nullptr
    );
}

// BlockStatement implementations
BlockStatement::BlockStatement(std::vector<std::unique_ptr<Statement>>&& stmts)
    : statements(std::move(stmts)) {}
Statement* BlockStatement::clone() const {
    std::vector<std::unique_ptr<Statement>> new_stmts;
    for (const auto& stmt : statements) {
        new_stmts.push_back(std::unique_ptr<Statement>(stmt->clone()));
    }
    return new BlockStatement(std::move(new_stmts));
}
const std::vector<std::unique_ptr<Statement>>& BlockStatement::getStatements() const {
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

// FunctionDefinition implementations
FunctionDefinition::FunctionDefinition(const std::string& n,
                                     const std::vector<std::pair<std::string, std::string>>& params,
                                     const std::string& ret_type,
                                     std::vector<std::unique_ptr<Statement>> b)
    : name(n), parameters(params), return_type(ret_type), body(std::move(b)) {}
Statement* FunctionDefinition::clone() const {
    std::vector<std::unique_ptr<Statement>> new_body;
    for (const auto& stmt : body) {
        new_body.push_back(std::unique_ptr<Statement>(stmt->clone()));
    }
    return new FunctionDefinition(name, parameters, return_type, std::move(new_body));
}
const std::string& FunctionDefinition::getName() const { return name; }
const std::vector<std::pair<std::string, std::string>>& FunctionDefinition::getParameters() const { return parameters; }
const std::string& FunctionDefinition::getReturnType() const { return return_type; }
const std::vector<std::unique_ptr<Statement>>& FunctionDefinition::getBody() const { return body; }
void FunctionDefinition::print(int indent) const {
    printIndent(indent);
    std::cout << "Function: " << name << "(";
    for (size_t i = 0; i < parameters.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << parameters[i].first << ": " << parameters[i].second;
    }
    std::cout << ") -> " << return_type << std::endl;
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
Statement* ReturnStatement::clone() const {
    return new ReturnStatement(
        expression ? ExprPtr(expression->clone()) : nullptr
    );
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
Statement* IfStatement::clone() const {
    return new IfStatement(
        ExprPtr(condition->clone()),
        std::unique_ptr<Statement>(then_block->clone()),
        else_block ? std::unique_ptr<Statement>(else_block->clone()) : nullptr
    );
}

// PrintStatement implementations
PrintStatement::PrintStatement(ExprPtr expr) : expression(std::move(expr)) {}
void PrintStatement::print(int indent) const {
    printIndent(indent);
    std::cout << "Print Statement" << std::endl;
    expression->print(indent + 1);
}
Statement* PrintStatement::clone() const {
    return new PrintStatement(ExprPtr(expression->clone()));
}

// WhileStatement implementations
WhileStatement::WhileStatement(ExprPtr cond, StmtPtr b) 
    : condition(std::move(cond)), body(std::move(b)) {}
void WhileStatement::print(int indent) const {
    printIndent(indent);
    std::cout << "While Statement" << std::endl;
    condition->print(indent + 1);
    body->print(indent + 1);
}
Statement* WhileStatement::clone() const {
    return new WhileStatement(
        ExprPtr(condition->clone()),
        std::unique_ptr<Statement>(body->clone())
    );
}

// ExpressionStatement implementations
ExpressionStatement::ExpressionStatement(ExprPtr expr) : expression(std::move(expr)) {}
void ExpressionStatement::print(int indent) const {
    printIndent(indent);
    std::cout << "Expression Statement" << std::endl;
    expression->print(indent + 1);
}
Statement* ExpressionStatement::clone() const {
    return new ExpressionStatement(ExprPtr(expression->clone()));
}

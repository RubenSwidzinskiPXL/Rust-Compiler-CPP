#include "ast.h"

void ASTNode::printIndent(int indent) const {
    for (int i = 0; i < indent; ++i) std::cout << "  ";
}

// IntegerLiteral implementations
IntegerLiteral::IntegerLiteral(int v) : value(v) {}
int IntegerLiteral::getValue() const { return value; }
std::string IntegerLiteral::getType() const { return "int"; }
Expression* IntegerLiteral::clone() const { return new IntegerLiteral(value); }
void IntegerLiteral::print(int indent) const {
    printIndent(indent);
    std::cout << "IntegerLiteral: " << value << std::endl;
}

// BooleanLiteral implementations
BooleanLiteral::BooleanLiteral(bool val) : value(val) {}
std::string BooleanLiteral::getType() const { return "bool"; }
Expression* BooleanLiteral::clone() const { return new BooleanLiteral(value); }
void BooleanLiteral::print(int indent) const {
    printIndent(indent);
    std::cout << "BooleanLiteral: " << (value ? "true" : "false") << std::endl;
}

// Variable implementations
Variable::Variable(const std::string& n) : name(n) {}
const std::string& Variable::getName() const { return name; }
std::string Variable::getType() const { return "unknown"; }
Expression* Variable::clone() const { return new Variable(name); }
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
Expression* BinaryOperation::clone() const {
    return new BinaryOperation(ExprPtr(left->clone()), op, ExprPtr(right->clone()));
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
    for (const auto& param : param_names) {
        parameters.push_back({param, "int"});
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
        stmt->print(indent + 1);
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
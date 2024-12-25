#pragma once
#include <string>
#include <vector>
#include <memory>
#include <iostream>

// Forward declarations
class Expression;
class Statement;
typedef std::shared_ptr<Expression> ExprPtr;
typedef std::shared_ptr<Statement> StmtPtr;

// Base class voor alle AST nodes
class ASTNode {
public:
    virtual ~ASTNode() = default;
    virtual void print(int indent = 0) const = 0;
protected:
    void printIndent(int indent) const;
};

// Base class voor alle expressies
class Expression : public ASTNode {
public:
    virtual ~Expression() = default;
    virtual std::string getType() const = 0;
    virtual ExprPtr clone() const = 0;
    virtual void print(int indent = 0) const = 0;
};

// Base class voor alle statements
class Statement : public ASTNode {
public:
    virtual ~Statement() = default;
};

// Integer literal
class IntegerLiteral : public Expression {
    int value;
public:
    explicit IntegerLiteral(int v);
    int getValue() const;
    std::string getType() const override;
    ExprPtr clone() const override;
    void print(int indent) const override;
};

// Boolean literal
class BooleanLiteral : public Expression {
    bool value;
public:
    explicit BooleanLiteral(bool val);
    std::string getType() const override;
    ExprPtr clone() const override;
    void print(int indent) const override;
};

// Variable reference
class Variable : public Expression {
    std::string name;
public:
    explicit Variable(const std::string& n);
    const std::string& getName() const;
    std::string getType() const override;
    ExprPtr clone() const override;
    void print(int indent) const override;
};

// Binary operations
class BinaryOperation : public Expression {
    ExprPtr left;
    std::string op;
    ExprPtr right;

public:
    BinaryOperation(ExprPtr l, std::string o, ExprPtr r);
    std::string getType() const override;
    const Expression* getLeft() const;
    const Expression* getRight() const;
    const std::string& getOperator() const;
    ExprPtr clone() const override;
    void print(int indent) const override;
};

// Let statement
class LetStatement : public Statement {
    std::string name;
    bool is_mutable;
    ExprPtr initializer;
public:
    LetStatement(const std::string& n, bool mut, ExprPtr init);
    const std::string& getName() const;
    bool isMutable() const;
    const Expression* getInitializer() const;
    void print(int indent) const override;
};

// Function definition
class FunctionDefinition : public Statement {
    std::string name;
    std::vector<std::pair<std::string, std::string>> parameters;
    std::string return_type;
    std::vector<StmtPtr> body;

public:
    FunctionDefinition(const std::string& n, 
                      const std::vector<std::string>& param_names,
                      const std::string& ret_type, 
                      std::vector<StmtPtr> b);
    
    const std::string& getName() const;
    const std::string& getReturnType() const;
    const std::vector<StmtPtr>& getBody() const;
    const std::vector<std::pair<std::string, std::string>>& getParameters() const;
    std::string getParameterType(const std::string& param_name) const;
    void print(int indent) const override;
};

// Return statement
class ReturnStatement : public Statement {
    ExprPtr expression;
public:
    explicit ReturnStatement(ExprPtr expr);
    const Expression* getExpression() const;
    void print(int indent) const override;
};

// If statement
class IfStatement : public Statement {
private:
    ExprPtr condition;
    StmtPtr then_block;
    StmtPtr else_block;

public:
    IfStatement(ExprPtr cond, StmtPtr then_stmt, StmtPtr else_stmt = nullptr);
    const Expression* getCondition() const;
    const Statement* getThenBlock() const;
    const Statement* getElseBlock() const;
    void print(int indent) const override;
};

// Print statement
class PrintStatement : public Statement {
private:
    ExprPtr expression;
public:
    explicit PrintStatement(ExprPtr expr);
    void print(int indent) const override;
};

// While statement
class WhileStatement : public Statement {
private:
    ExprPtr condition;
    StmtPtr body;
public:
    WhileStatement(ExprPtr cond, StmtPtr b);
    void print(int indent) const override;
};

// Expression statement
class ExpressionStatement : public Statement {
private:
    ExprPtr expression;
public:
    explicit ExpressionStatement(ExprPtr expr);
    const Expression* getExpression() const { return expression.get(); }
    void print(int indent) const override;
};

class BlockStatement : public Statement {
private:
    std::vector<StmtPtr> statements;

public:
    explicit BlockStatement(std::vector<StmtPtr> stmts);
    const std::vector<StmtPtr>& getStatements() const;
    void print(int indent) const override;
};

class AssignmentExpression : public Expression {
public:
    AssignmentExpression(ExprPtr l, ExprPtr r);
    ~AssignmentExpression() override = default;
    std::string getType() const override;
    ExprPtr clone() const override;
    void print(int indent = 0) const override;
    const Expression* getTarget() const { return lhs.get(); }
    const Expression* getValue() const { return rhs.get(); }
private:
    ExprPtr lhs;
    ExprPtr rhs;
};
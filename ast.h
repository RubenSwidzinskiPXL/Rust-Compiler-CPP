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
class TypeAliasStatement;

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
    virtual std::string getType() const = 0; // i32 of bool bij ons
    virtual ExprPtr clone() const = 0; // Maak kopie van de expressie
    virtual void print(int indent = 0) const = 0;
};

// Base class voor alle statements
class Statement : public ASTNode {
public:
    virtual ~Statement() = default;
    virtual Statement* clone() const = 0;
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
    bool getValue() const { return value; }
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
public:
    LetStatement(const std::string& n, bool mut, ExprPtr type, ExprPtr init = nullptr)
        : name(n), is_mutable(mut), type_specifier(std::move(type)), initializer(std::move(init)) {
    }
    
    // Add a setter for the initializer
    void setInitializer(ExprPtr init) {
        initializer = std::move(init);
    }
    
    const std::string& getName() const;
    bool isMutable() const;
    const Expression* getInitializer() const;
    const Expression* getTypeSpecifier() const;
    
    void print(int indent) const override;
    Statement* clone() const override;

private:
    std::string name;
    bool is_mutable;
    ExprPtr type_specifier;
    ExprPtr initializer;
};

// Function definition
class FunctionDefinition : public Statement {
private:
    std::string name;
    std::vector<std::pair<std::string, std::string>> parameters; // pair of (name, type)
    std::string return_type;
    std::vector<std::unique_ptr<Statement>> body;

public:
    FunctionDefinition(const std::string& n,
                      const std::vector<std::pair<std::string, std::string>>& params,
                      const std::string& ret_type,
                      std::vector<std::unique_ptr<Statement>> b);

    Statement* clone() const override;
    const std::string& getName() const;
    const std::vector<std::pair<std::string, std::string>>& getParameters() const;
    const std::string& getReturnType() const;
    const std::vector<std::unique_ptr<Statement>>& getBody() const;
    void print(int indent) const override;
};

// Return statement
class ReturnStatement : public Statement {
    ExprPtr expression;
public:
    explicit ReturnStatement(ExprPtr expr);
    const Expression* getExpression() const;
    void print(int indent) const override;
    Statement* clone() const override;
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
    Statement* clone() const override;
};

// Print statement
class PrintStatement : public Statement {
private:
    ExprPtr expression;
public:
    explicit PrintStatement(ExprPtr expr);
    const Expression* getExpression() const { return expression.get(); }
    void print(int indent) const override;
    Statement* clone() const override;
};

// While statement
class WhileStatement : public Statement {
private:
    ExprPtr condition;
    StmtPtr body;
public:
    WhileStatement(ExprPtr cond, StmtPtr b);
    const Expression* getCondition() const { return condition.get(); }
    const Statement* getBody() const { return body.get(); }
    void print(int indent) const override;
    Statement* clone() const override;
};

// Expression statement
class ExpressionStatement : public Statement {
private:
    ExprPtr expression;
public:
    explicit ExpressionStatement(ExprPtr expr);
    const Expression* getExpression() const { return expression.get(); }
    void print(int indent) const override;
    Statement* clone() const override;
};

class BlockStatement : public Statement {
private:
    std::vector<std::unique_ptr<Statement>> statements;
public:
    explicit BlockStatement(std::vector<std::unique_ptr<Statement>>&& stmts);
    Statement* clone() const override;
    const std::vector<std::unique_ptr<Statement>>& getStatements() const;
    std::vector<std::unique_ptr<Statement>>&& moveStatements() {
        return std::move(statements);
    }
    void print(int indent) const override;
};

class AssignmentExpression : public Expression {
public:
    AssignmentExpression(ExprPtr l, ExprPtr r); // Constructor met links en rechts van =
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

class TypeSpecifier : public Expression {
private:
    std::string type_name;
public:
    explicit TypeSpecifier(const std::string& name);
    std::string getType() const override;
    ExprPtr clone() const override;
    void print(int indent) const override;
};

class StringLiteral : public Expression {
    std::string value;
public:
    explicit StringLiteral(const std::string& v);
    const std::string& getValue() const;
    std::string getType() const override;
    ExprPtr clone() const override;
    void print(int indent) const override;
};

class IfExpression : public Expression {
    ExprPtr condition;
    StmtPtr then_block;
    StmtPtr else_block;

public:
    IfExpression(ExprPtr cond, StmtPtr then_b, StmtPtr else_b = nullptr);
    const Expression* getCondition() const;
    const Statement* getThenBlock() const;
    const Statement* getElseBlock() const;
    std::string getType() const override;
    ExprPtr clone() const override;
    void print(int indent) const override;
};

class FunctionCall : public Expression {
private:
    std::string name;
    std::vector<ExprPtr> arguments;

public:
    FunctionCall(const std::string& n, std::vector<ExprPtr> args);
    const std::string& getName() const;
    const std::vector<ExprPtr>& getArguments() const;
    std::string getType() const override;
    ExprPtr clone() const override;
    void print(int indent) const override;
};

class CompoundAssignmentExpression : public Expression {
public:
    CompoundAssignmentExpression(ExprPtr l, std::string op, ExprPtr r);
    std::string getType() const override;
    ExprPtr clone() const override;
    const Expression* getTarget() const;
    const Expression* getValue() const;
    const std::string& getOperator() const;
    void print(int indent) const override;

private:
    ExprPtr lhs;
    std::string operator_type;
    ExprPtr rhs;
};

class ExpressionBlock : public Expression {
public:
    ExpressionBlock(std::vector<std::unique_ptr<Statement>> statements);
    virtual ~ExpressionBlock() = default;
    const std::vector<std::unique_ptr<Statement>>& getStatements() const;
    std::string getType() const override;
    void print(int indent = 0) const override;
    ExprPtr clone() const override;

private:
    std::vector<std::unique_ptr<Statement>> statements_;
};

class UnaryOperation : public Expression {
private:
    std::string op;
    ExprPtr operand;

public:
    UnaryOperation(std::string o, ExprPtr expr);
    std::string getType() const override;
    const Expression* getOperand() const;
    const std::string& getOperator() const;
    ExprPtr clone() const override;
    void print(int indent) const override;
};
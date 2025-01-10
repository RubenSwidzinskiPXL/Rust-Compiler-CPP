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
    virtual std::string getType() const = 0;
    virtual ExprPtr clone() const = 0;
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

class TypeSpecifier : public Expression {
private:
    std::string type_name;
public:
    explicit TypeSpecifier(const std::string& name) : type_name(name) {}
    std::string getType() const override { return type_name; }
    ExprPtr clone() const override { 
        return std::make_shared<TypeSpecifier>(type_name); 
    }
    void print(int indent) const override {
        printIndent(indent);
        std::cout << "Type: " << type_name << std::endl;
    }
};

class StringLiteral : public Expression {
    std::string value;
public:
    explicit StringLiteral(const std::string& v) : value(v) {}
    const std::string& getValue() const { return value; }
    std::string getType() const override { return "string"; }
    ExprPtr clone() const override {
        return std::make_shared<StringLiteral>(value);
    }
    void print(int indent) const override {
        printIndent(indent);
        std::cout << "StringLiteral: " << value << std::endl;
    }
};

class IfExpression : public Expression {
    ExprPtr condition;
    StmtPtr then_block;
    StmtPtr else_block;

public:
    IfExpression(ExprPtr cond, StmtPtr then_b, StmtPtr else_b = nullptr)
        : condition(std::move(cond)), then_block(std::move(then_b)), else_block(std::move(else_b)) {}
    
    const Expression* getCondition() const { return condition.get(); }
    const Statement* getThenBlock() const { return then_block.get(); }
    const Statement* getElseBlock() const { return else_block.get(); }
    
    std::string getType() const override { return "unknown"; }
    
    ExprPtr clone() const override {
        return std::make_shared<IfExpression>(
            condition->clone(),
            StmtPtr(then_block->clone()),
            else_block ? StmtPtr(else_block->clone()) : nullptr
        );
    }
    
    void print(int indent) const override {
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
};

class FunctionCall : public Expression {
private:
    std::string name;
    std::vector<ExprPtr> arguments;

public:
    FunctionCall(const std::string& n, std::vector<ExprPtr> args)
        : name(n), arguments(std::move(args)) {}

    const std::string& getName() const { return name; }
    const std::vector<ExprPtr>& getArguments() const { return arguments; }
    
    std::string getType() const override { return "unknown"; }
    
    ExprPtr clone() const override {
        std::vector<ExprPtr> new_args;
        for (const auto& arg : arguments) {
            new_args.push_back(arg->clone());
        }
        return std::make_shared<FunctionCall>(name, std::move(new_args));
    }
    
    void print(int indent) const override {
        printIndent(indent);
        std::cout << "Function Call: " << name << std::endl;
        for (const auto& arg : arguments) {
            arg->print(indent + 1);
        }
    }
};

class CompoundAssignmentExpression : public Expression {
public:
    CompoundAssignmentExpression(ExprPtr l, std::string op, ExprPtr r)
        : lhs(std::move(l)), operator_type(std::move(op)), rhs(std::move(r)) {}
    
    std::string getType() const override { return lhs->getType(); }
    ExprPtr clone() const override {
        return std::make_shared<CompoundAssignmentExpression>(
            lhs->clone(),
            operator_type,
            rhs->clone()
        );
    }
    
    const Expression* getTarget() const { return lhs.get(); }
    const Expression* getValue() const { return rhs.get(); }
    const std::string& getOperator() const { return operator_type; }
    
    void print(int indent) const override {
        printIndent(indent);
        std::cout << "CompoundAssignment (" << operator_type << "):" << std::endl;
        printIndent(indent + 1);
        std::cout << "LHS:" << std::endl;
        lhs->print(indent + 2);
        printIndent(indent + 1);
        std::cout << "RHS:" << std::endl;
        rhs->print(indent + 2);
    }

private:
    ExprPtr lhs;
    std::string operator_type;
    ExprPtr rhs;
};

class ExpressionBlock : public Expression {
public:
    ExpressionBlock(std::vector<std::unique_ptr<Statement>> statements)
        : statements_(std::move(statements)) {}
    
    virtual ~ExpressionBlock() = default;
    
    const std::vector<std::unique_ptr<Statement>>& getStatements() const {
        return statements_;
    }

    virtual std::string getType() const override {
        // Return the type of the last expression in the block
        if (!statements_.empty()) {
            if (auto* exprStmt = dynamic_cast<ExpressionStatement*>(statements_.back().get())) {
                return exprStmt->getExpression()->getType();
            }
        }
        return "void";
    }

    virtual void print(int indent = 0) const override {
        std::string indentation(indent, ' ');
        std::cout << indentation << "ExpressionBlock {\n";
        for (const auto& stmt : statements_) {
            stmt->print(indent + 2);
        }
        std::cout << indentation << "}\n";
    }

    virtual ExprPtr clone() const override {
        std::vector<std::unique_ptr<Statement>> clonedStmts;
        for (const auto& stmt : statements_) {
            clonedStmts.push_back(std::unique_ptr<Statement>(stmt->clone()));
        }
        return std::make_unique<ExpressionBlock>(std::move(clonedStmts));
    }

private:
    std::vector<std::unique_ptr<Statement>> statements_;
};

class TypeAliasStatement : public Statement {
private:
    std::string name;
    std::string underlyingType;

public:
    TypeAliasStatement(const std::string& name, const std::string& type)
        : name(name), underlyingType(type) {}
    
    const std::string& getName() const { return name; }
    const std::string& getUnderlyingType() const { return underlyingType; }
    
    virtual Statement* clone() const override {
        return new TypeAliasStatement(name, underlyingType);
    }
    
    void print(int indent = 0) const override {
        printIndent(indent);
        std::cout << "TypeAlias: " << name << " = " << underlyingType << std::endl;
    }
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
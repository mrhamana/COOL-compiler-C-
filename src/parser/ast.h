#pragma once
#include "lexer/token.h"
#include <memory>
#include <vector>
#include <string>

class Expr;
class Stmt;

class Expr
{
public:
    virtual ~Expr() = default;
    virtual std::string toString() const = 0;
};

class BinaryExpr : public Expr
{
public:
    std::unique_ptr<Expr> left;
    Token operator_;
    std::unique_ptr<Expr> right;

    BinaryExpr(std::unique_ptr<Expr> left, Token operator_, std::unique_ptr<Expr> right);
    std::string toString() const override;
};

class UnaryExpr : public Expr
{
public:
    Token operator_;
    std::unique_ptr<Expr> right;

    UnaryExpr(Token operator_, std::unique_ptr<Expr> right);
    std::string toString() const override;
};

class LiteralExpr : public Expr
{
public:
    TokenValue value;

    LiteralExpr(TokenValue value);
    std::string toString() const override;
};

class GroupingExpr : public Expr
{
public:
    std::unique_ptr<Expr> expression;

    GroupingExpr(std::unique_ptr<Expr> expression);
    std::string toString() const override;
};

class VariableExpr : public Expr
{
public:
    Token name;

    VariableExpr(Token name);
    std::string toString() const override;
};

class Stmt
{
public:
    virtual ~Stmt() = default;
    virtual std::string toString() const = 0;
};

class ExpressionStmt : public Stmt
{
public:
    std::unique_ptr<Expr> expression;

    ExpressionStmt(std::unique_ptr<Expr> expression);
    std::string toString() const override;
};

class PrintStmt : public Stmt
{
public:
    std::unique_ptr<Expr> expression;

    PrintStmt(std::unique_ptr<Expr> expression);
    std::string toString() const override;
};

class BlockStmt : public Stmt
{
public:
    std::vector<std::unique_ptr<Stmt>> statements;

    BlockStmt(std::vector<std::unique_ptr<Stmt>> statements);
    std::string toString() const override;
};

class IfStmt : public Stmt
{
public:
    std::unique_ptr<Expr> condition;
    std::unique_ptr<Stmt> thenBranch;
    std::unique_ptr<Stmt> elseBranch;

    IfStmt(std::unique_ptr<Expr> condition, std::unique_ptr<Stmt> thenBranch, std::unique_ptr<Stmt> elseBranch);
    std::string toString() const override;
};

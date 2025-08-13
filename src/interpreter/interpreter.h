#pragma once
#include "parser/ast.h"
#include "lexer/token.h"
#include <variant>
#include <string>
#include <stdexcept>
#include <unordered_map>

using RuntimeValue = std::variant<std::monostate, std::string, double, bool>;

class RuntimeError : public std::runtime_error
{
public:
    Token token;
    RuntimeError(const Token &token, const std::string &message);
};

class Environment
{
private:
    std::unordered_map<std::string, RuntimeValue> values;
    std::shared_ptr<Environment> enclosing;

public:
    Environment();
    Environment(std::shared_ptr<Environment> enclosing);

    void define(const std::string &name, RuntimeValue value);
    RuntimeValue get(const Token &name);
    void assign(const Token &name, RuntimeValue value);
};

class Interpreter
{
private:
    std::shared_ptr<Environment> globals;
    std::shared_ptr<Environment> environment;

    RuntimeValue evaluate(const Expr *expr);
    void execute(const Stmt *stmt);
    void executeBlock(const std::vector<std::unique_ptr<Stmt>> &statements, std::shared_ptr<Environment> environment);

    bool isTruthy(RuntimeValue value);
    bool isEqual(RuntimeValue a, RuntimeValue b);
    void checkNumberOperand(const Token &operator_, RuntimeValue operand);
    void checkNumberOperands(const Token &operator_, RuntimeValue left, RuntimeValue right);
    std::string stringify(RuntimeValue value);

public:
    Interpreter();
    void interpret(const std::vector<std::unique_ptr<Stmt>> &statements);

    RuntimeValue visitBinaryExpr(const BinaryExpr *expr);
    RuntimeValue visitUnaryExpr(const UnaryExpr *expr);
    RuntimeValue visitLiteralExpr(const LiteralExpr *expr);
    RuntimeValue visitGroupingExpr(const GroupingExpr *expr);
    RuntimeValue visitVariableExpr(const VariableExpr *expr);

    void visitExpressionStmt(const ExpressionStmt *stmt);
    void visitPrintStmt(const PrintStmt *stmt);
    void visitBlockStmt(const BlockStmt *stmt);
    void visitIfStmt(const IfStmt *stmt);
};

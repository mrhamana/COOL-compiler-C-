#include "ast.h"
#include <sstream>

BinaryExpr::BinaryExpr(std::unique_ptr<Expr> left, Token operator_, std::unique_ptr<Expr> right)
    : left(std::move(left)), operator_(operator_), right(std::move(right)) {}

std::string BinaryExpr::toString() const
{
    return "(" + operator_.lexeme + " " + left->toString() + " " + right->toString() + ")";
}

UnaryExpr::UnaryExpr(Token operator_, std::unique_ptr<Expr> right)
    : operator_(operator_), right(std::move(right)) {}

std::string UnaryExpr::toString() const
{
    return "(" + operator_.lexeme + " " + right->toString() + ")";
}

LiteralExpr::LiteralExpr(TokenValue value) : value(value) {}

std::string LiteralExpr::toString() const
{
    if (std::holds_alternative<std::string>(value))
    {
        return "\"" + std::get<std::string>(value) + "\"";
    }
    else if (std::holds_alternative<double>(value))
    {
        std::ostringstream oss;
        oss << std::get<double>(value);
        return oss.str();
    }
    else
    {
        return "nil";
    }
}

GroupingExpr::GroupingExpr(std::unique_ptr<Expr> expression) : expression(std::move(expression)) {}

std::string GroupingExpr::toString() const
{
    return "(group " + expression->toString() + ")";
}

VariableExpr::VariableExpr(Token name) : name(name) {}

std::string VariableExpr::toString() const
{
    return name.lexeme;
}

ExpressionStmt::ExpressionStmt(std::unique_ptr<Expr> expression) : expression(std::move(expression)) {}

std::string ExpressionStmt::toString() const
{
    return expression->toString() + ";";
}

PrintStmt::PrintStmt(std::unique_ptr<Expr> expression) : expression(std::move(expression)) {}

std::string PrintStmt::toString() const
{
    return "print " + expression->toString() + ";";
}

BlockStmt::BlockStmt(std::vector<std::unique_ptr<Stmt>> statements) : statements(std::move(statements)) {}

std::string BlockStmt::toString() const
{
    std::string result = "{\n";
    for (const auto &stmt : statements)
    {
        result += "  " + stmt->toString() + "\n";
    }
    result += "}";
    return result;
}

IfStmt::IfStmt(std::unique_ptr<Expr> condition, std::unique_ptr<Stmt> thenBranch, std::unique_ptr<Stmt> elseBranch)
    : condition(std::move(condition)), thenBranch(std::move(thenBranch)), elseBranch(std::move(elseBranch)) {}

std::string IfStmt::toString() const
{
    std::string result = "if (" + condition->toString() + ") " + thenBranch->toString();
    if (elseBranch)
    {
        result += " else " + elseBranch->toString();
    }
    return result;
}

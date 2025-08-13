#include "interpreter.h"
#include <iostream>
#include <sstream>

RuntimeError::RuntimeError(const Token &token, const std::string &message)
    : std::runtime_error(message), token(token) {}

Environment::Environment() : enclosing(nullptr) {}

Environment::Environment(std::shared_ptr<Environment> enclosing) : enclosing(enclosing) {}

void Environment::define(const std::string &name, RuntimeValue value)
{
    values[name] = value;
}

RuntimeValue Environment::get(const Token &name)
{
    auto it = values.find(name.lexeme);
    if (it != values.end())
    {
        return it->second;
    }

    if (enclosing != nullptr)
    {
        return enclosing->get(name);
    }

    throw RuntimeError(name, "Undefined variable '" + name.lexeme + "'.");
}

void Environment::assign(const Token &name, RuntimeValue value)
{
    auto it = values.find(name.lexeme);
    if (it != values.end())
    {
        it->second = value;
        return;
    }

    if (enclosing != nullptr)
    {
        enclosing->assign(name, value);
        return;
    }

    throw RuntimeError(name, "Undefined variable '" + name.lexeme + "'.");
}

Interpreter::Interpreter()
{
    globals = std::make_shared<Environment>();
    environment = globals;
}

void Interpreter::interpret(const std::vector<std::unique_ptr<Stmt>> &statements)
{
    try
    {
        for (const auto &statement : statements)
        {
            execute(statement.get());
        }
    }
    catch (const RuntimeError &error)
    {
        std::cerr << "Runtime error at line " << error.token.line
                  << ": " << error.what() << std::endl;
    }
}

RuntimeValue Interpreter::evaluate(const Expr *expr)
{

    if (const auto *binaryExpr = dynamic_cast<const BinaryExpr *>(expr))
    {
        return visitBinaryExpr(binaryExpr);
    }
    else if (const auto *unaryExpr = dynamic_cast<const UnaryExpr *>(expr))
    {
        return visitUnaryExpr(unaryExpr);
    }
    else if (const auto *literalExpr = dynamic_cast<const LiteralExpr *>(expr))
    {
        return visitLiteralExpr(literalExpr);
    }
    else if (const auto *groupingExpr = dynamic_cast<const GroupingExpr *>(expr))
    {
        return visitGroupingExpr(groupingExpr);
    }
    else if (const auto *variableExpr = dynamic_cast<const VariableExpr *>(expr))
    {
        return visitVariableExpr(variableExpr);
    }

    throw std::runtime_error("Unknown expression type");
}

void Interpreter::execute(const Stmt *stmt)
{

    if (const auto *exprStmt = dynamic_cast<const ExpressionStmt *>(stmt))
    {
        visitExpressionStmt(exprStmt);
    }
    else if (const auto *printStmt = dynamic_cast<const PrintStmt *>(stmt))
    {
        visitPrintStmt(printStmt);
    }
    else if (const auto *blockStmt = dynamic_cast<const BlockStmt *>(stmt))
    {
        visitBlockStmt(blockStmt);
    }
    else if (const auto *ifStmt = dynamic_cast<const IfStmt *>(stmt))
    {
        visitIfStmt(ifStmt);
    }
    else
    {
        throw std::runtime_error("Unknown statement type");
    }
}

void Interpreter::executeBlock(const std::vector<std::unique_ptr<Stmt>> &statements,
                               std::shared_ptr<Environment> environment)
{
    std::shared_ptr<Environment> previous = this->environment;

    try
    {
        this->environment = environment;

        for (const auto &statement : statements)
        {
            execute(statement.get());
        }
    }
    catch (...)
    {
        this->environment = previous;
        throw;
    }

    this->environment = previous;
}

bool Interpreter::isTruthy(RuntimeValue value)
{
    if (std::holds_alternative<std::monostate>(value))
        return false;
    if (std::holds_alternative<bool>(value))
        return std::get<bool>(value);
    return true;
}

bool Interpreter::isEqual(RuntimeValue a, RuntimeValue b)
{
    if (a.index() != b.index())
        return false;

    if (std::holds_alternative<std::monostate>(a))
        return true;
    if (std::holds_alternative<bool>(a))
        return std::get<bool>(a) == std::get<bool>(b);
    if (std::holds_alternative<double>(a))
        return std::get<double>(a) == std::get<double>(b);
    if (std::holds_alternative<std::string>(a))
        return std::get<std::string>(a) == std::get<std::string>(b);

    return false;
}

void Interpreter::checkNumberOperand(const Token &operator_, RuntimeValue operand)
{
    if (!std::holds_alternative<double>(operand))
    {
        throw RuntimeError(operator_, "Operand must be a number.");
    }
}

void Interpreter::checkNumberOperands(const Token &operator_, RuntimeValue left, RuntimeValue right)
{
    if (!std::holds_alternative<double>(left) || !std::holds_alternative<double>(right))
    {
        throw RuntimeError(operator_, "Operands must be numbers.");
    }
}

std::string Interpreter::stringify(RuntimeValue value)
{
    if (std::holds_alternative<std::monostate>(value))
        return "nil";
    if (std::holds_alternative<bool>(value))
    {
        return std::get<bool>(value) ? "true" : "false";
    }
    if (std::holds_alternative<double>(value))
    {
        std::ostringstream oss;
        double num = std::get<double>(value);
        oss << num;
        std::string text = oss.str();
        if (text.find('.') != std::string::npos && text.back() == '0')
        {
            text.pop_back();
            if (text.back() == '.')
                text.pop_back();
        }
        return text;
    }
    if (std::holds_alternative<std::string>(value))
    {
        return std::get<std::string>(value);
    }

    return "unknown";
}

RuntimeValue Interpreter::visitBinaryExpr(const BinaryExpr *expr)
{
    RuntimeValue left = evaluate(expr->left.get());
    RuntimeValue right = evaluate(expr->right.get());

    switch (expr->operator_.type)
    {
    case TokenType::GREATER:
        checkNumberOperands(expr->operator_, left, right);
        return std::get<double>(left) > std::get<double>(right);

    case TokenType::GREATER_EQUAL:
        checkNumberOperands(expr->operator_, left, right);
        return std::get<double>(left) >= std::get<double>(right);

    case TokenType::LESS:
        checkNumberOperands(expr->operator_, left, right);
        return std::get<double>(left) < std::get<double>(right);

    case TokenType::LESS_EQUAL:
        checkNumberOperands(expr->operator_, left, right);
        return std::get<double>(left) <= std::get<double>(right);

    case TokenType::BANG_EQUAL:
        return !isEqual(left, right);

    case TokenType::EQUAL_EQUAL:
        return isEqual(left, right);

    case TokenType::MINUS:
        checkNumberOperands(expr->operator_, left, right);
        return std::get<double>(left) - std::get<double>(right);

    case TokenType::PLUS:
        if (std::holds_alternative<double>(left) && std::holds_alternative<double>(right))
        {
            return std::get<double>(left) + std::get<double>(right);
        }
        if (std::holds_alternative<std::string>(left) && std::holds_alternative<std::string>(right))
        {
            return std::get<std::string>(left) + std::get<std::string>(right);
        }
        throw RuntimeError(expr->operator_, "Operands must be two numbers or two strings.");

    case TokenType::SLASH:
        checkNumberOperands(expr->operator_, left, right);
        if (std::get<double>(right) == 0)
        {
            throw RuntimeError(expr->operator_, "Division by zero.");
        }
        return std::get<double>(left) / std::get<double>(right);

    case TokenType::STAR:
        checkNumberOperands(expr->operator_, left, right);
        return std::get<double>(left) * std::get<double>(right);

    default:
        break;
    }

    throw RuntimeError(expr->operator_, "Unknown binary operator.");
}

RuntimeValue Interpreter::visitUnaryExpr(const UnaryExpr *expr)
{
    RuntimeValue right = evaluate(expr->right.get());

    switch (expr->operator_.type)
    {
    case TokenType::MINUS:
        checkNumberOperand(expr->operator_, right);
        return -std::get<double>(right);

    case TokenType::BANG:
        return !isTruthy(right);

    default:
        break;
    }

    throw RuntimeError(expr->operator_, "Unknown unary operator.");
}

RuntimeValue Interpreter::visitLiteralExpr(const LiteralExpr *expr)
{
    if (std::holds_alternative<std::string>(expr->value))
    {
        std::string val = std::get<std::string>(expr->value);
        if (val == "true")
            return true;
        if (val == "false")
            return false;
        return val;
    }
    if (std::holds_alternative<double>(expr->value))
    {
        return std::get<double>(expr->value);
    }
    return std::monostate{};
}

RuntimeValue Interpreter::visitGroupingExpr(const GroupingExpr *expr)
{
    return evaluate(expr->expression.get());
}

RuntimeValue Interpreter::visitVariableExpr(const VariableExpr *expr)
{
    return environment->get(expr->name);
}

void Interpreter::visitExpressionStmt(const ExpressionStmt *stmt)
{
    evaluate(stmt->expression.get());
}

void Interpreter::visitPrintStmt(const PrintStmt *stmt)
{
    RuntimeValue value = evaluate(stmt->expression.get());
    std::cout << stringify(value) << std::endl;
}

void Interpreter::visitBlockStmt(const BlockStmt *stmt)
{
    executeBlock(stmt->statements, std::make_shared<Environment>(environment));
}

void Interpreter::visitIfStmt(const IfStmt *stmt)
{
    RuntimeValue condition = evaluate(stmt->condition.get());

    if (isTruthy(condition))
    {
        execute(stmt->thenBranch.get());
    }
    else if (stmt->elseBranch != nullptr)
    {
        execute(stmt->elseBranch.get());
    }
}

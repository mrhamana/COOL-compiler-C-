#include "parser.h"
#include <iostream>

Parser::Parser(std::vector<Token> tokens) : tokens(std::move(tokens)) {}

std::vector<std::unique_ptr<Stmt>> Parser::parse()
{
    std::vector<std::unique_ptr<Stmt>> statements;

    while (!isAtEnd())
    {
        try
        {
            statements.push_back(statement());
        }
        catch (const ParseError &error)
        {
            std::cerr << "Parse error: " << error.what() << std::endl;
            synchronize();
        }
    }

    return statements;
}

bool Parser::isAtEnd() const
{
    return peek().type == TokenType::EOF_TOKEN;
}

Token Parser::peek() const
{
    return tokens[current];
}

Token Parser::previous() const
{
    return tokens[current - 1];
}

bool Parser::check(TokenType type) const
{
    if (isAtEnd())
        return false;
    return peek().type == type;
}

Token Parser::advance()
{
    if (!isAtEnd())
        current++;
    return previous();
}

bool Parser::match(std::initializer_list<TokenType> types)
{
    for (TokenType type : types)
    {
        if (check(type))
        {
            advance();
            return true;
        }
    }
    return false;
}

Token Parser::consume(TokenType type, const std::string &message)
{
    if (check(type))
        return advance();
    throw error(peek(), message);
}

void Parser::synchronize()
{
    advance();

    while (!isAtEnd())
    {
        if (previous().type == TokenType::SEMICOLON)
            return;

        switch (peek().type)
        {
        case TokenType::CLASS:
        case TokenType::FUN:
        case TokenType::FOR:
        case TokenType::IF:
        case TokenType::WHILE:
        case TokenType::PRINT:
        case TokenType::RETURN:
            return;
        default:
            break;
        }

        advance();
    }
}

ParseError Parser::error(const Token &token, const std::string &message)
{
    std::string errorMsg = "Line " + std::to_string(token.line) + " at '" + token.lexeme + "': " + message;
    return ParseError(errorMsg);
}

std::unique_ptr<Expr> Parser::expression()
{
    return equality();
}

std::unique_ptr<Expr> Parser::equality()
{
    auto expr = comparison();

    while (match({TokenType::BANG_EQUAL, TokenType::EQUAL_EQUAL}))
    {
        Token operator_ = previous();
        auto right = comparison();
        expr = std::make_unique<BinaryExpr>(std::move(expr), operator_, std::move(right));
    }

    return expr;
}

std::unique_ptr<Expr> Parser::comparison()
{
    auto expr = term();

    while (match({TokenType::GREATER, TokenType::GREATER_EQUAL, TokenType::LESS, TokenType::LESS_EQUAL}))
    {
        Token operator_ = previous();
        auto right = term();
        expr = std::make_unique<BinaryExpr>(std::move(expr), operator_, std::move(right));
    }

    return expr;
}

std::unique_ptr<Expr> Parser::term()
{
    auto expr = factor();

    while (match({TokenType::MINUS, TokenType::PLUS}))
    {
        Token operator_ = previous();
        auto right = factor();
        expr = std::make_unique<BinaryExpr>(std::move(expr), operator_, std::move(right));
    }

    return expr;
}

std::unique_ptr<Expr> Parser::factor()
{
    auto expr = unary();

    while (match({TokenType::SLASH, TokenType::STAR}))
    {
        Token operator_ = previous();
        auto right = unary();
        expr = std::make_unique<BinaryExpr>(std::move(expr), operator_, std::move(right));
    }

    return expr;
}

std::unique_ptr<Expr> Parser::unary()
{
    if (match({TokenType::BANG, TokenType::MINUS}))
    {
        Token operator_ = previous();
        auto right = unary();
        return std::make_unique<UnaryExpr>(operator_, std::move(right));
    }

    return primary();
}

std::unique_ptr<Expr> Parser::primary()
{
    if (match({TokenType::TRUE}))
    {
        return std::make_unique<LiteralExpr>(std::string("true"));
    }

    if (match({TokenType::FALSE}))
    {
        return std::make_unique<LiteralExpr>(std::string("false"));
    }

    if (match({TokenType::NIL}))
    {
        return std::make_unique<LiteralExpr>(std::monostate{});
    }

    if (match({TokenType::NUMBER}))
    {
        return std::make_unique<LiteralExpr>(std::get<double>(previous().literal));
    }

    if (match({TokenType::STRING}))
    {
        return std::make_unique<LiteralExpr>(std::get<std::string>(previous().literal));
    }

    if (match({TokenType::IDENTIFIER}))
    {
        return std::make_unique<VariableExpr>(previous());
    }

    if (match({TokenType::LEFT_PAREN}))
    {
        auto expr = expression();
        consume(TokenType::RIGHT_PAREN, "Expected ')' after expression.");
        return std::make_unique<GroupingExpr>(std::move(expr));
    }

    throw error(peek(), "Expected expression.");
}

std::unique_ptr<Stmt> Parser::statement()
{
    if (match({TokenType::PRINT}))
        return printStatement();
    if (match({TokenType::IF}))
        return ifStatement();
    if (match({TokenType::LEFT_BRACE}))
        return blockStatement();

    return expressionStatement();
}

std::unique_ptr<Stmt> Parser::printStatement()
{
    auto expr = expression();
    consume(TokenType::SEMICOLON, "Expected ';' after print statement.");
    return std::make_unique<PrintStmt>(std::move(expr));
}

std::unique_ptr<Stmt> Parser::ifStatement()
{
    consume(TokenType::LEFT_PAREN, "Expected '(' after 'if'.");
    auto condition = expression();
    consume(TokenType::RIGHT_PAREN, "Expected ')' after if condition.");

    auto thenBranch = statement();
    std::unique_ptr<Stmt> elseBranch = nullptr;
    if (match({TokenType::ELSE}))
    {
        elseBranch = statement();
    }

    return std::make_unique<IfStmt>(std::move(condition), std::move(thenBranch), std::move(elseBranch));
}

std::unique_ptr<Stmt> Parser::blockStatement()
{
    std::vector<std::unique_ptr<Stmt>> statements;

    while (!check(TokenType::RIGHT_BRACE) && !isAtEnd())
    {
        statements.push_back(statement());
    }

    consume(TokenType::RIGHT_BRACE, "Expected '}' after block.");
    return std::make_unique<BlockStmt>(std::move(statements));
}

std::unique_ptr<Stmt> Parser::expressionStatement()
{
    auto expr = expression();
    consume(TokenType::SEMICOLON, "Expected ';' after expression.");
    return std::make_unique<ExpressionStmt>(std::move(expr));
}

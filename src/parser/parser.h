#pragma once
#include "ast.h"
#include "lexer/token.h"
#include <vector>
#include <stdexcept>

class ParseError : public std::runtime_error
{
public:
    ParseError(const std::string &message) : std::runtime_error(message) {}
};

class Parser
{
private:
    std::vector<Token> tokens;
    int current = 0;

    bool isAtEnd() const;
    Token peek() const;
    Token previous() const;
    bool check(TokenType type) const;
    Token advance();
    bool match(std::initializer_list<TokenType> types);
    Token consume(TokenType type, const std::string &message);
    void synchronize();
    ParseError error(const Token &token, const std::string &message);

    std::unique_ptr<Expr> expression();
    std::unique_ptr<Expr> equality();
    std::unique_ptr<Expr> comparison();
    std::unique_ptr<Expr> term();
    std::unique_ptr<Expr> factor();
    std::unique_ptr<Expr> unary();
    std::unique_ptr<Expr> primary();

    std::unique_ptr<Stmt> statement();
    std::unique_ptr<Stmt> printStatement();
    std::unique_ptr<Stmt> ifStatement();
    std::unique_ptr<Stmt> blockStatement();
    std::unique_ptr<Stmt> expressionStatement();

public:
    Parser(std::vector<Token> tokens);
    std::vector<std::unique_ptr<Stmt>> parse();
};

#pragma once
#include "token.h"
#include <string>
#include <vector>
#include <unordered_map>

class Lexer
{
private:
    std::string source;
    std::vector<Token> tokens;
    int start = 0;
    int current = 0;
    int line = 1;

    static std::unordered_map<std::string, TokenType> keywords;

    bool isAtEnd() const;
    char advance();
    void addToken(TokenType type);
    void addToken(TokenType type, TokenValue literal);
    bool match(char expected);
    char peek() const;
    char peekNext() const;
    void string();
    void number();
    void identifier();
    bool isDigit(char c) const;
    bool isAlpha(char c) const;
    bool isAlphaNumeric(char c) const;
    void scanToken();

public:
    Lexer(const std::string &source);
    std::vector<Token> scanTokens();
    void printTokens() const;
};

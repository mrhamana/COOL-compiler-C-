#pragma once
#include <string>
#include <variant>

enum class TokenType
{

    LEFT_PAREN,
    RIGHT_PAREN,
    LEFT_BRACE,
    RIGHT_BRACE,
    COMMA,
    DOT,
    MINUS,
    PLUS,
    SEMICOLON,
    SLASH,
    STAR,

    BANG,
    BANG_EQUAL,
    EQUAL,
    EQUAL_EQUAL,
    GREATER,
    GREATER_EQUAL,
    LESS,
    LESS_EQUAL,

    IDENTIFIER,
    STRING,
    NUMBER,

    AND,
    CLASS,
    ELSE,
    FALSE,
    FUN,
    FOR,
    IF,
    NIL,
    OR,
    PRINT,
    RETURN,
    SUPER,
    THIS,
    TRUE,
    WHILE,

    EOF_TOKEN
};

using TokenValue = std::variant<std::monostate, std::string, double>;

class Token
{
public:
    TokenType type;
    std::string lexeme;
    TokenValue literal;
    int line;

    Token(TokenType type, const std::string &lexeme, TokenValue literal, int line);

    std::string toString() const;
    std::string typeToString() const;
};

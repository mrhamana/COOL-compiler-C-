#include "lexer/lexer.h"
#include <iostream>
#include <string>
#include <fstream>

void testBasicTokens()
{
    std::cout << "=== Testing Basic Tokens ===" << std::endl;

    std::string code = "print \"Hello World\";";
    Lexer lexer(code);
    auto tokens = lexer.scanTokens();

    std::cout << "Input: " << code << std::endl;
    std::cout << "Tokens:" << std::endl;
    for (const auto &token : tokens)
    {
        std::cout << "  " << token.toString() << std::endl;
    }
    std::cout << std::endl;
}

void testComplexExpression()
{
    std::cout << "=== Testing Complex Expression ===" << std::endl;

    std::string code = R"(
        print "Hello, World!";
        print 42 + 3.14;
        if (true) {
            print "Inside block";
        }
    )";

    Lexer lexer(code);
    auto tokens = lexer.scanTokens();

    std::cout << "Input:" << std::endl
              << code << std::endl;
    std::cout << "Tokens:" << std::endl;
    for (const auto &token : tokens)
    {
        std::cout << "  " << token.toString() << std::endl;
    }
    std::cout << std::endl;
}

int main()
{
    std::cout << "Simple Compiler Lexer Test" << std::endl;
    std::cout << "===========================" << std::endl
              << std::endl;

    testBasicTokens();
    testComplexExpression();

    return 0;
}

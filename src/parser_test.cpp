#include "lexer/lexer.h"
#include "parser/parser.h"
#include <iostream>
#include <string>

void testParser(const std::string &code, const std::string &description)
{
    std::cout << "=== " << description << " ===" << std::endl;
    std::cout << "Source code:" << std::endl;
    std::cout << code << std::endl
              << std::endl;

    Lexer lexer(code);
    auto tokens = lexer.scanTokens();

    std::cout << "Tokens:" << std::endl;
    for (const auto &token : tokens)
    {
        std::cout << "  " << token.toString() << std::endl;
    }
    std::cout << std::endl;

    try
    {
        Parser parser(tokens);
        auto statements = parser.parse();

        std::cout << "Abstract Syntax Tree:" << std::endl;
        for (const auto &stmt : statements)
        {
            std::cout << "  " << stmt->toString() << std::endl;
        }
    }
    catch (const std::exception &e)
    {
        std::cout << "Parser error: " << e.what() << std::endl;
    }

    std::cout << std::endl
              << "----------------------------------------" << std::endl
              << std::endl;
}

int main()
{
    std::cout << "Simple Compiler - Lexer + Parser Test" << std::endl;
    std::cout << "======================================" << std::endl
              << std::endl;

    testParser(
        "print \"Hello, World!\";",
        "Simple Print Statement");

    testParser(
        "print 42 + 3.14;",
        "Print with Arithmetic Expression");

    testParser(
        "print (10 + 5) * 2;",
        "Print with Complex Expression");

    testParser(
        "print true == false;",
        "Print with Boolean Expression");

    testParser(
        R"(
        if (true) {
            print "This is true";
        }
        )",
        "If Statement with Block");

    testParser(
        R"(
        if (false) {
            print "This won't print";
        } else {
            print "This will print";
        }
        )",
        "If-Else Statement");

    testParser(
        R"(
        print "First statement";
        print 2 + 3;
        if (true) {
            print "Inside if block";
            print "Another statement";
        }
        )",
        "Multiple Statements");

    return 0;
}

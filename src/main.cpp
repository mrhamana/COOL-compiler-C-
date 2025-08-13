#include "lexer/lexer.h"
#include "parser/parser.h"
#include <iostream>
#include <string>

int main()
{
    std::cout << "Simple Compiler - Full Pipeline\n";
    std::cout << "===============================\n\n";

    std::string testCode = R"(
        print "Hello, World!";
        print 42 + 8;
        
        if (true) {
            print "Inside if block";
            print 3.14 * 2;
        }
    )";

    std::cout << "Source code:\n"
              << testCode << "\n\n";

    std::cout << "=== LEXICAL ANALYSIS ===\n";
    Lexer lexer(testCode);
    auto tokens = lexer.scanTokens();

    std::cout << "Tokens:\n";
    for (const auto &token : tokens)
    {
        std::cout << "  " << token.toString() << std::endl;
    }
    std::cout << "\n";

    std::cout << "=== SYNTAX ANALYSIS ===\n";
    try
    {
        Parser parser(tokens);
        auto statements = parser.parse();

        std::cout << "Abstract Syntax Tree:\n";
        for (const auto &stmt : statements)
        {
            std::cout << "  " << stmt->toString() << std::endl;
        }
    }
    catch (const std::exception &e)
    {
        std::cout << "Parse error: " << e.what() << std::endl;
    }

    return 0;
}

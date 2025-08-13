#include "lexer/lexer.h"
#include "parser/parser.h"
#include "interpreter/interpreter.h"
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

class Compiler
{
private:
    Interpreter interpreter;
    bool hadError = false;
    bool hadRuntimeError = false;

public:
    void run(const std::string &source)
    {

        Lexer lexer(source);
        auto tokens = lexer.scanTokens();

        Parser parser(tokens);
        auto statements = parser.parse();

        if (hadError)
            return;

        interpreter.interpret(statements);
    }

    void runFile(const std::string &path)
    {
        std::ifstream file(path);
        if (!file.is_open())
        {
            std::cerr << "Error: Could not open file '" << path << "'" << std::endl;
            return;
        }

        std::stringstream buffer;
        buffer << file.rdbuf();
        std::string source = buffer.str();

        run(source);

        if (hadError)
            exit(65);
        if (hadRuntimeError)
            exit(70);
    }

    void runPrompt()
    {
        std::string line;
        std::cout << "Cool Language REPL v1.0" << std::endl;
        std::cout << "Type 'exit' to quit." << std::endl;

        while (true)
        {
            std::cout << "> ";
            if (!std::getline(std::cin, line))
                break;

            if (line == "exit")
                break;
            if (line.empty())
                continue;

            run(line);
            hadError = false;
        }
    }

    void runTests()
    {
        std::cout << "Running Compiler Tests" << std::endl;
        std::cout << "======================" << std::endl
                  << std::endl;

        std::cout << "Test 1: Basic Arithmetic" << std::endl;
        std::cout << "Code: print 2 + 3 * 4;" << std::endl;
        std::cout << "Expected: 14" << std::endl;
        std::cout << "Output: ";
        run("print 2 + 3 * 4;");
        std::cout << std::endl;

        std::cout << "Test 2: String Concatenation" << std::endl;
        std::cout << "Code: print \"Hello, \" + \"World!\";" << std::endl;
        std::cout << "Expected: Hello, World!" << std::endl;
        std::cout << "Output: ";
        run("print \"Hello, \" + \"World!\";");
        std::cout << std::endl;

        std::cout << "Test 3: Boolean Logic" << std::endl;
        std::cout << "Code: print true == false;" << std::endl;
        std::cout << "Expected: false" << std::endl;
        std::cout << "Output: ";
        run("print true == false;");
        std::cout << std::endl;

        std::cout << "Test 4: Conditional Statement" << std::endl;
        std::cout << "Code: if (5 > 3) print \"Five is greater than three\";" << std::endl;
        std::cout << "Expected: Five is greater than three" << std::endl;
        std::cout << "Output: ";
        run("if (5 > 3) print \"Five is greater than three\";");
        std::cout << std::endl;

        std::cout << "Test 5: Block Statement" << std::endl;
        std::cout << "Code: { print \"First\"; print \"Second\"; }" << std::endl;
        std::cout << "Expected: First\\nSecond" << std::endl;
        std::cout << "Output: ";
        run("{ print \"First\"; print \"Second\"; }");
        std::cout << std::endl;

        std::cout << "Test 6: Complex Expression" << std::endl;
        std::cout << "Code: print (10 + 5) * 2 - 3;" << std::endl;
        std::cout << "Expected: 27" << std::endl;
        std::cout << "Output: ";
        run("print (10 + 5) * 2 - 3;");
        std::cout << std::endl;

        std::cout << "Test 7: If-Else Statement" << std::endl;
        std::cout << "Code: if (false) print \"Won't print\"; else print \"Will print\";" << std::endl;
        std::cout << "Expected: Will print" << std::endl;
        std::cout << "Output: ";
        run("if (false) print \"Won't print\"; else print \"Will print\";");
        std::cout << std::endl;
    }
};

void printUsage()
{
    std::cout << "Usage:" << std::endl;
    std::cout << "  compiler [script]    - Run a script file" << std::endl;
    std::cout << "  compiler             - Start REPL mode" << std::endl;
    std::cout << "  compiler --test      - Run built-in tests" << std::endl;
    std::cout << "  compiler --help      - Show this help" << std::endl;
}

int main(int argc, char *argv[])
{
    Compiler compiler;

    if (argc == 1)
    {

        compiler.runPrompt();
    }
    else if (argc == 2)
    {
        std::string arg = argv[1];
        if (arg == "--help" || arg == "-h")
        {
            printUsage();
        }
        else if (arg == "--test" || arg == "-t")
        {
            compiler.runTests();
        }
        else
        {

            compiler.runFile(arg);
        }
    }
    else
    {
        printUsage();
        return 64;
    }

    return 0;
}

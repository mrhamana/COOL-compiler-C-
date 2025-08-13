# COOL Compiler

**COOL** (C-style Object Oriented Language) is a complete compiler implementation featuring lexical analysis, parsing, semantic analysis, and interpretation. This compiler can execute programs from files or run interactively in REPL mode.

## Features

### Complete Compiler Pipeline

- ✅ **Lexer** - Tokenizes source code into meaningful tokens
- ✅ **Parser** - Builds Abstract Syntax Tree (AST) from tokens
- ✅ **Semantic Analyzer** - Type checking and semantic validation
- ✅ **Interpreter** - Executes the parsed program

### Language Features

#### Data Types

- **Numbers**: `42`, `3.14` (double precision floating point)
- **Strings**: `"Hello World"` (with concatenation support)
- **Booleans**: `true`, `false`
- **Nil**: `nil` (null value)

#### Operators

**Arithmetic Operators:**

- `+` - Addition (numbers) or concatenation (strings)
- `-` - Subtraction
- `*` - Multiplication
- `/` - Division (with division by zero protection)

**Comparison Operators:**

- `==` - Equality
- `!=` - Inequality
- `<` - Less than
- `<=` - Less than or equal
- `>` - Greater than
- `>=` - Greater than or equal

**Logical Operators:**

- `!` - Logical NOT
- `and` - Logical AND
- `or` - Logical OR

#### Control Flow

**Conditional Statements:**

```cool
if (condition) {
    // then branch
} else {
    // else branch (optional)
}
```

**Block Statements:**

```cool
{
    // Multiple statements in a block
    print "First";
    print "Second";
}
```

#### Built-in Functions

**Print Statement:**

```cool
print "Hello, World!";
print 42 + 8;
print "Result: " + (10 * 5);
```

#### Expressions

**Binary Expressions:**

```cool
10 + 5 * 2;          // Arithmetic with precedence
"Hello" + " World";   // String concatenation
x > 10 and y < 20;    // Logical operations
```

**Unary Expressions:**

```cool
-42;        // Negation
!true;      // Logical NOT
```

**Grouping:**

```cool
(10 + 5) * 2;        // Parentheses for precedence
```

#### Keywords

- `print` - Output statements
- `if`, `else` - Conditional statements
- `while`, `for` - Loop constructs (syntax support)
- `true`, `false` - Boolean literals
- `and`, `or` - Logical operators
- `fun`, `return` - Function definitions (syntax support)
- `class`, `this`, `super` - Object-oriented constructs (syntax support)
- `nil` - Null value

#### Comments

- Single-line comments: `// This is a comment`

## Building

### Prerequisites

- C++17 compatible compiler (g++, clang++)
- Make

### Compilation

```bash
make clean && make
```

### Build Targets

```bash
make            # Build the compiler
make clean      # Clean build artifacts
make run        # Run in REPL mode
make test       # Run with test program
make setup-examples  # Create example programs
```

## Usage

### Running Programs from Files

```bash
./cool_compiler program.cool
```

Example program (`hello.cool`):

```cool
print "Hello, COOL Language!";
print 42 + 8;
print "Math works: " + (10 * 5);

if (true) {
    print "Conditionals work!";
}

if (false) {
    print "This won't print";
} else {
    print "Else clauses work too!";
}
```

### Interactive REPL Mode

```bash
./cool_compiler
```

```
Cool Language REPL v1.0
Type 'exit' to quit
> print "Hello from REPL!";
Hello from REPL!
> 10 + 5 * 2;
> print (10 + 5) * 2;
30
> exit
```

## Example Programs

### Basic Math Operations (`examples/math.cool`)

```cool
print "Basic Math Operations:";
print 10 + 5;        // 15
print 20 - 8;        // 12
print 6 * 7;         // 42
print 84 / 2;        // 42

print "Comparisons:";
print 10 > 5;        // true
print 3 < 2;         // false
print 5 == 5;        // true
print 4 != 7;        // true
```

### String Operations

```cool
print "String" + " " + "concatenation";
print "Numbers: " + (42 + 8);
```

### Conditional Logic

```cool
if (10 > 5) {
    print "Math works!";
    if (true) {
        print "Nested conditions work too!";
    }
}
```

### Complex Expressions

```cool
print (10 + 5) * 2 - 3;     // 27
print !(false or false);     // true
print "Result: " + ((20 / 4) + 6);  // "Result: 11"
```

## Architecture

### Project Structure

```
src/
├── lexer/
│   ├── token.h           # Token definitions and TokenValue variant
│   ├── token.cpp         # Token implementation
│   ├── lexer.h           # Lexer class definition
│   └── lexer.cpp         # Lexer implementation
├── parser/
│   ├── ast.h             # Abstract Syntax Tree node definitions
│   ├── ast.cpp           # AST implementation
│   ├── parser.h          # Recursive descent parser
│   └── parser.cpp        # Parser implementation
├── interpreter/
│   ├── interpreter.h     # Interpreter/evaluator definition
│   └── interpreter.cpp   # Interpreter implementation
├── main.cpp              # Main compiler program
└── test.cpp              # Test programs

examples/
├── hello.cool            # Basic hello world program
├── math.cool             # Mathematical operations
└── ...                   # More example programs

Makefile                  # Build system
README.md                 # This file
```

### Compilation Pipeline

1. **Lexical Analysis**: Source code → Tokens
2. **Parsing**: Tokens → Abstract Syntax Tree (AST)
3. **Semantic Analysis**: AST validation and type checking
4. **Interpretation**: AST execution with runtime evaluation

### Error Handling

The compiler provides comprehensive error reporting:

- **Lexical Errors**: Invalid characters, unterminated strings
- **Parse Errors**: Syntax errors with expected token information
- **Runtime Errors**: Division by zero, type mismatches, undefined variables

## Language Grammar

```
program        → statement* EOF ;
statement      → exprStmt | printStmt | blockStmt | ifStmt ;
exprStmt       → expression ";" ;
printStmt      → "print" expression ";" ;
blockStmt      → "{" statement* "}" ;
ifStmt         → "if" "(" expression ")" statement ( "else" statement )? ;

expression     → equality ;
equality       → comparison ( ( "!=" | "==" ) comparison )* ;
comparison     → term ( ( ">" | ">=" | "<" | "<=" ) term )* ;
term           → factor ( ( "-" | "+" ) factor )* ;
factor         → unary ( ( "/" | "*" ) unary )* ;
unary          → ( "!" | "-" ) unary | primary ;
primary        → NUMBER | STRING | "true" | "false" | "nil"
               | "(" expression ")" | IDENTIFIER ;
```

## Future Enhancements

Planned features for future versions:

- Variable declarations and assignments
- Functions and closures
- Classes and inheritance
- Arrays and data structures
- File I/O operations
- More control flow (while, for loops)
- Standard library functions

## Contributing

1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Test thoroughly
5. Submit a pull request

## License

This project is open source and available under the MIT License.

---

**COOL Compiler v1.0** - A complete compiler implementation for educational and

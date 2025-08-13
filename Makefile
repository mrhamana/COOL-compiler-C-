CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g
SRCDIR = src
OBJDIR = obj
BINDIR = bin


LEXER_SOURCES = $(SRCDIR)/lexer/token.cpp $(SRCDIR)/lexer/lexer.cpp
PARSER_SOURCES = $(SRCDIR)/parser/ast.cpp $(SRCDIR)/parser/parser.cpp
INTERPRETER_SOURCES = $(SRCDIR)/interpreter/interpreter.cpp
MAIN_SOURCES = $(SRCDIR)/main.cpp
COMPILER_SOURCES = $(SRCDIR)/compiler.cpp
TEST_SOURCES = $(SRCDIR)/parser_test.cpp


SOURCES = $(MAIN_SOURCES) $(LEXER_SOURCES) $(PARSER_SOURCES)
OBJECTS = $(SOURCES:$(SRCDIR)/%.cpp=$(OBJDIR)/%.o)
TARGET = $(BINDIR)/old_main


COMPILER_OBJECTS = $(COMPILER_SOURCES:$(SRCDIR)/%.cpp=$(OBJDIR)/%.o) $(LEXER_SOURCES:$(SRCDIR)/%.cpp=$(OBJDIR)/%.o) $(PARSER_SOURCES:$(SRCDIR)/%.cpp=$(OBJDIR)/%.o) $(INTERPRETER_SOURCES:$(SRCDIR)/%.cpp=$(OBJDIR)/%.o)
COMPILER_TARGET = $(BINDIR)/compiler


TEST_OBJECTS = $(TEST_SOURCES:$(SRCDIR)/%.cpp=$(OBJDIR)/%.o) $(LEXER_SOURCES:$(SRCDIR)/%.cpp=$(OBJDIR)/%.o) $(PARSER_SOURCES:$(SRCDIR)/%.cpp=$(OBJDIR)/%.o)
TEST_TARGET = $(BINDIR)/parser_test

.PHONY: all clean test compiler

all: $(COMPILER_TARGET) $(TARGET) $(TEST_TARGET)

$(COMPILER_TARGET): $(COMPILER_OBJECTS) | $(BINDIR)
	$(CXX) $(COMPILER_OBJECTS) -o $@

$(TARGET): $(OBJECTS) | $(BINDIR)
	$(CXX) $(OBJECTS) -o $@

$(TEST_TARGET): $(TEST_OBJECTS) | $(BINDIR)
	$(CXX) $(TEST_OBJECTS) -o $@

$(OBJDIR)/%.o: $(SRCDIR)/%.cpp | $(OBJDIR)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -I$(SRCDIR) -c $< -o $@

$(OBJDIR):
	mkdir -p $(OBJDIR)

$(BINDIR):
	mkdir -p $(BINDIR)

clean:
	rm -rf $(OBJDIR) $(BINDIR)

run: $(TARGET)
	./$(TARGET)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

compiler: $(COMPILER_TARGET)
	./$(COMPILER_TARGET) --test

repl: $(COMPILER_TARGET)
	./$(COMPILER_TARGET)

.PHONY: run test compiler repl

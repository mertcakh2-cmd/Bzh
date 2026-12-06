
#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <variant>
#include <unordered_map>
#include <stdexcept>

namespace bzh {

enum class TokenType {
    Identifier, Number, String,
    Let, Print, True, False,
    Plus, Minus, Star, Slash,
    Equal, EqualEqual, BangEqual,
    Greater, GreaterEqual, Less, LessEqual,
    LeftParen, RightParen,
    Newline, Semicolon, End
};

struct Token {
    TokenType type;
    std::string lexeme;
    int line;
};

class Lexer {
public:
    explicit Lexer(const std::string& source);
    std::vector<Token> scan();

private:
    std::string source;
    std::vector<Token> tokens;
    size_t start = 0;
    size_t current = 0;
    int line = 1;

    bool isAtEnd() const;
    char advance();
    char peek() const;
    char peekNext() const;
    bool match(char expected);
    void add(TokenType type);
    void scanToken();
    void identifier();
    void number();
    void stringLiteral();
};

struct Expr {
    enum class Kind {
        Literal, Variable, Binary, Unary, Grouping
    };

    Kind kind;
    Token token;
    std::string value;
    std::shared_ptr<Expr> left;
    std::shared_ptr<Expr> right;
};

struct Stmt {
    enum class Kind {
        Let, Print, Expression
    };

    Kind kind;
    std::string name;
    Expr expression;
};

class Parser {
public:
    explicit Parser(const std::vector<Token>& tokens);
    std::vector<Stmt> parse();

private:
    const std::vector<Token>& tokens;
    size_t current = 0;

    bool isAtEnd() const;
    const Token& peek() const;
    const Token& previous() const;
    const Token& advance();
    bool check(TokenType type) const;
    bool match(TokenType type);
    const Token& consume(TokenType type, const std::string& message);

    Stmt statement();
    Stmt letStatement();
    Stmt printStatement();

    Expr expression();
    Expr equality();
    Expr comparison();
    Expr term();
    Expr factor();
    Expr unary();
    Expr primary();

    void separators();
};

using Value = std::variant<
    std::monostate,
    double,
    std::string,
    bool
>;

class Interpreter {
public:
    void run(const std::vector<Stmt>& statements);

private:
    std::unordered_map<std::string, Value> variables;

    Value evaluate(const Expr& expr);
    void execute(const Stmt& statement);
    std::string stringify(const Value& value);
};

}

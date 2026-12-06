
#include "bzh.hpp"

namespace bzh {

Parser::Parser(const std::vector<Token>& input)
    : tokens(input) {}

bool Parser::isAtEnd() const {
    return peek().type == TokenType::End;
}

const Token& Parser::peek() const {
    return tokens[current];
}

const Token& Parser::previous() const {
    return tokens[current - 1];
}

const Token& Parser::advance() {
    if (!isAtEnd()) current++;
    return previous();
}

bool Parser::check(TokenType type) const {
    return peek().type == type;
}

bool Parser::match(TokenType type) {
    if (!check(type)) return false;
    advance();
    return true;
}

const Token& Parser::consume(
    TokenType type,
    const std::string& message
) {
    if (check(type)) return advance();

    throw std::runtime_error(
        message + " at line " +
        std::to_string(peek().line)
    );
}

void Parser::separators() {
    while (match(TokenType::Newline) ||
           match(TokenType::Semicolon)) {}
}

std::vector<Stmt> Parser::parse() {
    std::vector<Stmt> statements;

    separators();

    while (!isAtEnd()) {
        statements.push_back(statement());
        separators();
    }

    return statements;
}

Stmt Parser::statement() {
    if (match(TokenType::Let))
        return letStatement();

    if (match(TokenType::Print))
        return printStatement();

    return {
        Stmt::Kind::Expression,
        "",
        expression()
    };
}

Stmt Parser::letStatement() {
    Token name = consume(
        TokenType::Identifier,
        "Expected variable name"
    );

    consume(
        TokenType::Equal,
        "Expected '=' after variable name"
    );

    return {
        Stmt::Kind::Let,
        name.lexeme,
        expression()
    };
}

Stmt Parser::printStatement() {
    consume(
        TokenType::LeftParen,
        "Expected '(' after print"
    );

    Expr value = expression();

    consume(
        TokenType::RightParen,
        "Expected ')' after print expression"
    );

    return {
        Stmt::Kind::Print,
        "",
        value
    };
}

Expr Parser::expression() {
    return equality();
}

Expr Parser::equality() {
    Expr expr = comparison();

    while (match(TokenType::EqualEqual) ||
           match(TokenType::BangEqual)) {
        Token op = previous();
        Expr right = comparison();

        Expr binary{
            Expr::Kind::Binary,
            op,
            "",
            std::make_shared<Expr>(expr),
            std::make_shared<Expr>(right)
        };

        expr = binary;
    }

    return expr;
}

Expr Parser::comparison() {
    Expr expr = term();

    while (match(TokenType::Greater) ||
           match(TokenType::GreaterEqual) ||
           match(TokenType::Less) ||
           match(TokenType::LessEqual)) {
        Token op = previous();
        Expr right = term();

        expr = {
            Expr::Kind::Binary,
            op,
            "",
            std::make_shared<Expr>(expr),
            std::make_shared<Expr>(right)
        };
    }

    return expr;
}

Expr Parser::term() {
    Expr expr = factor();

    while (match(TokenType::Plus) ||
           match(TokenType::Minus)) {
        Token op = previous();
        Expr right = factor();

        expr = {
            Expr::Kind::Binary,
            op,
            "",
            std::make_shared<Expr>(expr),
            std::make_shared<Expr>(right)
        };
    }

    return expr;
}

Expr Parser::factor() {
    Expr expr = unary();

    while (match(TokenType::Star) ||
           match(TokenType::Slash)) {
        Token op = previous();
        Expr right = unary();

        expr = {
            Expr::Kind::Binary,
            op,
            "",
            std::make_shared<Expr>(expr),
            std::make_shared<Expr>(right)
        };
    }

    return expr;
}

Expr Parser::unary() {
    if (match(TokenType::Minus)) {
        Token op = previous();
        Expr right = unary();

        return {
            Expr::Kind::Unary,
            op,
            "",
            nullptr,
            std::make_shared<Expr>(right)
        };
    }

    return primary();
}

Expr Parser::primary() {
    if (match(TokenType::Number) ||
        match(TokenType::String) ||
        match(TokenType::True) ||
        match(TokenType::False)) {
        return {
            Expr::Kind::Literal,
            previous(),
            previous().lexeme,
            nullptr,
            nullptr
        };
    }

    if (match(TokenType::Identifier)) {
        return {
            Expr::Kind::Variable,
            previous(),
            previous().lexeme,
            nullptr,
            nullptr
        };
    }

    if (match(TokenType::LeftParen)) {
        Expr expr = expression();

        consume(
            TokenType::RightParen,
            "Expected ')' after expression"
        );

        return {
            Expr::Kind::Grouping,
            previous(),
            "",
            std::make_shared<Expr>(expr),
            nullptr
        };
    }

    throw std::runtime_error(
        "Expected expression at line " +
        std::to_string(peek().line)
    );
}

}

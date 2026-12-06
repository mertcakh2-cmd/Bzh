
#include "bzh.hpp"
#include <cctype>

namespace bzh {

Lexer::Lexer(const std::string& input)
    : source(input) {}

bool Lexer::isAtEnd() const {
    return current >= source.size();
}

char Lexer::advance() {
    return source[current++];
}

char Lexer::peek() const {
    return isAtEnd() ? '\0' : source[current];
}

char Lexer::peekNext() const {
    return current + 1 >= source.size()
        ? '\0' : source[current + 1];
}

bool Lexer::match(char expected) {
    if (isAtEnd() || source[current] != expected)
        return false;

    current++;
    return true;
}

void Lexer::add(TokenType type) {
    tokens.push_back({
        type,
        source.substr(start, current - start),
        line
    });
}

void Lexer::identifier() {
    while (std::isalnum(
        static_cast<unsigned char>(peek())
    ) || peek() == '_') {
        advance();
    }

    std::string text =
        source.substr(start, current - start);

    TokenType type = TokenType::Identifier;

    if (text == "let") type = TokenType::Let;
    else if (text == "print") type = TokenType::Print;
    else if (text == "true") type = TokenType::True;
    else if (text == "false") type = TokenType::False;

    add(type);
}

void Lexer::number() {
    while (std::isdigit(
        static_cast<unsigned char>(peek())
    )) {
        advance();
    }

    if (peek() == '.' &&
        std::isdigit(static_cast<unsigned char>(peekNext()))) {
        advance();

        while (std::isdigit(
            static_cast<unsigned char>(peek())
        )) {
            advance();
        }
    }

    add(TokenType::Number);
}

void Lexer::stringLiteral() {
    while (!isAtEnd() && peek() != '"') {
        if (peek() == '\n') line++;
        if (peek() == '\\') {
            advance();
            if (!isAtEnd()) advance();
        } else {
            advance();
        }
    }

    if (isAtEnd())
        throw std::runtime_error(
            "Unterminated string at line " +
            std::to_string(line)
        );

    advance();

    add(TokenType::String);
}

void Lexer::scanToken() {
    char c = advance();

    switch (c) {
        case '+': add(TokenType::Plus); break;
        case '-': add(TokenType::Minus); break;
        case '*': add(TokenType::Star); break;
        case '/':
            if (match('/')) {
                while (!isAtEnd() && peek() != '\n')
                    advance();
            } else {
                add(TokenType::Slash);
            }
            break;

        case '=':
            add(match('=') ?
                TokenType::EqualEqual :
                TokenType::Equal);
            break;

        case '!':
            if (match('='))
                add(TokenType::BangEqual);
            else
                throw std::runtime_error(
                    "Unexpected ! at line " +
                    std::to_string(line)
                );
            break;

        case '>':
            add(match('=') ?
                TokenType::GreaterEqual :
                TokenType::Greater);
            break;

        case '<':
            add(match('=') ?
                TokenType::LessEqual :
                TokenType::Less);
            break;

        case '(': add(TokenType::LeftParen); break;
        case ')': add(TokenType::RightParen); break;
        case ';': add(TokenType::Semicolon); break;

        case '\n':
            add(TokenType::Newline);
            line++;
            break;

        case ' ':
        case '\r':
        case '\t':
            break;

        case '"':
            stringLiteral();
            break;

        default:
            if (std::isdigit(static_cast<unsigned char>(c))) {
                number();
            } else if (std::isalpha(
                static_cast<unsigned char>(c)) || c == '_') {
                identifier();
            } else {
                throw std::runtime_error(
                    "Unexpected character '" +
                    std::string(1, c) +
                    "' at line " + std::to_string(line)
                );
            }
    }
}

std::vector<Token> Lexer::scan() {
    while (!isAtEnd()) {
        start = current;
        scanToken();
    }

    tokens.push_back({
        TokenType::End,
        "",
        line
    });

    return tokens;
}

}

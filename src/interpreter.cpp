
#include "bzh.hpp"
#include <sstream>
#include <cmath>

namespace bzh {

std::string Interpreter::stringify(const Value& value) {
    if (std::holds_alternative<std::monostate>(value))
        return "null";

    if (std::holds_alternative<double>(value)) {
        double n = std::get<double>(value);
        std::ostringstream out;
        out << n;
        return out.str();
    }

    if (std::holds_alternative<std::string>(value))
        return std::get<std::string>(value);

    return std::get<bool>(value) ? "true" : "false";
}

Value Interpreter::evaluate(const Expr& expr) {
    switch (expr.kind) {
        case Expr::Kind::Literal: {
            switch (expr.token.type) {
                case TokenType::Number:
                    return std::stod(expr.value);

                case TokenType::String: {
                    std::string result;

                    for (size_t i = 1; i + 1 < expr.value.size(); i++) {
                        char c = expr.value[i];

                        if (c == '\\' && i + 2 < expr.value.size()) {
                            char next = expr.value[++i];

                            switch (next) {
                                case 'n': result += '\n'; break;
                                case 't': result += '\t'; break;
                                case '"': result += '"'; break;
                                case '\\': result += '\\'; break;
                                default: result += next; break;
                            }
                        } else {
                            result += c;
                        }
                    }

                    return result;
                }

                case TokenType::True:
                    return true;

                case TokenType::False:
                    return false;

                default:
                    return std::monostate{};
            }
        }

        case Expr::Kind::Variable: {
            auto it = variables.find(expr.value);

            if (it == variables.end())
                throw std::runtime_error(
                    "Undefined variable: " + expr.value
                );

            return it->second;
        }

        case Expr::Kind::Grouping:
            return evaluate(*expr.left);

        case Expr::Kind::Unary: {
            Value right = evaluate(*expr.right);

            if (expr.token.type == TokenType::Minus) {
                if (!std::holds_alternative<double>(right))
                    throw std::runtime_error(
                        "Unary '-' requires a number"
                    );

                return -std::get<double>(right);
            }

            break;
        }

        case Expr::Kind::Binary: {
            Value left = evaluate(*expr.left);
            Value right = evaluate(*expr.right);

            auto number = [](const Value& v) -> double {
                if (!std::holds_alternative<double>(v))
                    throw std::runtime_error(
                        "Expected a number"
                    );

                return std::get<double>(v);
            };

            switch (expr.token.type) {
                case TokenType::Plus:
                    if (std::holds_alternative<std::string>(left) ||
                        std::holds_alternative<std::string>(right)) {
                        return stringify(left) + stringify(right);
                    }
                    return number(left) + number(right);

                case TokenType::Minus:
                    return number(left) - number(right);

                case TokenType::Star:
                    return number(left) * number(right);

                case TokenType::Slash: {
                    double divisor = number(right);

                    if (divisor == 0)
                        throw std::runtime_error(
                            "Division by zero"
                        );

                    return number(left) / divisor;
                }

                case TokenType::EqualEqual:
                    return left == right;

                case TokenType::BangEqual:
                    return left != right;

                case TokenType::Greater:
                    return number(left) > number(right);

                case TokenType::GreaterEqual:
                    return number(left) >= number(right);

                case TokenType::Less:
                    return number(left) < number(right);

                case TokenType::LessEqual:
                    return number(left) <= number(right);

                default:
                    break;
            }
        }
    }

    throw std::runtime_error("Invalid expression");
}

void Interpreter::execute(const Stmt& statement) {
    Value value = evaluate(statement.expression);

    switch (statement.kind) {
        case Stmt::Kind::Let:
            variables[statement.name] = value;
            break;

        case Stmt::Kind::Print:
            std::cout << stringify(value) << '\n';
            break;

        case Stmt::Kind::Expression:
            break;
    }
}

void Interpreter::run(const std::vector<Stmt>& statements) {
    for (const auto& statement : statements) {
        execute(statement);
    }
}

}

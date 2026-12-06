
#include "bzh.hpp"
#include <fstream>
#include <sstream>

int main(int argc, char* argv[]) {
    std::cout << std::unitbuf;

    if (argc < 2) {
        std::cout
            << "BZH Programming Language v0.1.0\n"
            << "Usage: bzh <file.bzh>\n"
            << "       bzh --version\n"
            << "       bzh --help\n";

        return 0;
    }

    std::string argument = argv[1];

    if (argument == "--version" || argument == "-v") {
        std::cout << "BZH v0.1.0\n";
        return 0;
    }

    if (argument == "--help" || argument == "-h") {
        std::cout
            << "BZH Interpreter\n\n"
            << "Usage: bzh <file.bzh>\n"
            << "Options:\n"
            << "  --version  Show version\n"
            << "  --help     Show help\n";

        return 0;
    }

    if (argument.size() < 4 ||
        argument.substr(argument.size() - 4) != ".bzh") {
        std::cerr << "BZH Error: Expected a .bzh file\n";
        return 1;
    }

    std::ifstream file(argument);

    if (!file.is_open()) {
        std::cerr << "BZH Error: Cannot open file: "
                  << argument << '\n';
        return 1;
    }

    std::stringstream buffer;
    buffer << file.rdbuf();

    try {
        bzh::Lexer lexer(buffer.str());
        auto tokens = lexer.scan();

        bzh::Parser parser(tokens);
        auto statements = parser.parse();

        bzh::Interpreter interpreter;
        interpreter.run(statements);

    } catch (const std::exception& error) {
        std::cerr << "BZH Error: "
                  << error.what() << '\n';

        return 1;
    }

    return 0;
}

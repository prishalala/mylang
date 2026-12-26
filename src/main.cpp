#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "scanner.h"

void run(const std::string& source) {
    Scanner scanner(source);
    std::vector<Token> tokens = scanner.scanTokens();

    // For now, just print the tokens.
    // Later: tokens -> Parser -> AST -> Interpreter
    for (const Token& token : tokens) {
        std::cout << tokenTypeToString(token.type) << " '" << token.lexeme
                  << "' (line " << token.line << ")\n";
    }
}

void runFile(const std::string& path) {
    std::ifstream file(path);
    if (!file) {
        std::cerr << "Could not open file: " << path << "\n";
        std::exit(74);
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    run(buffer.str());
}

void runPrompt() {
    std::string line;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) break;  // Ctrl+D to exit
        run(line);
    }
    std::cout << "\n";
}

int main(int argc, char* argv[]) {
    if (argc > 2) {
        std::cerr << "Usage: mylang [script]\n";
        return 64;
    } else if (argc == 2) {
        runFile(argv[1]);
    } else {
        runPrompt();
    }
    return 0;
}

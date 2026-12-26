#include "scanner.h"

#include <iostream>
#include <utility>

Scanner::Scanner(std::string source) : source_(std::move(source)) {}

std::vector<Token> Scanner::scanTokens() {
    while (!isAtEnd()) {
        start_ = current_;
        scanToken();
    }
    tokens_.push_back(Token{TokenType::END_OF_FILE, "", line_});
    return tokens_;
}

bool Scanner::isAtEnd() const {
    return current_ >= static_cast<int>(source_.size());
}

char Scanner::advance() {
    return source_[current_++];
}

void Scanner::addToken(TokenType type) {
    tokens_.push_back(Token{type, source_.substr(start_, current_ - start_), line_});
}

void Scanner::scanToken() {
    char c = advance();
    switch (c) {
        case '(': addToken(TokenType::LEFT_PAREN); break;
        case ')': addToken(TokenType::RIGHT_PAREN); break;

        // TODO: the rest of the single-character tokens
        // TODO: two-character tokens like != == <= >=
        // TODO: comments (//), strings, numbers, identifiers + keywords

        case ' ':
        case '\r':
        case '\t':
            break;  // ignore whitespace
        case '\n':
            line_++;
            break;

        default:
            std::cerr << "[line " << line_ << "] Error: Unexpected character '"
                      << c << "'\n";
            break;
    }
}

std::string tokenTypeToString(TokenType type) {
    switch (type) {
        case TokenType::LEFT_PAREN: return "LEFT_PAREN";
        case TokenType::RIGHT_PAREN: return "RIGHT_PAREN";
        case TokenType::END_OF_FILE: return "EOF";
        // TODO: add the rest
        default: return "UNKNOWN";
    }
}

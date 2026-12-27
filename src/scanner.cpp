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

bool Scanner::match(char expected) {
    if (isAtEnd()) return false;
    if (source_[current_] != expected) return false;
    current_++;
    return true;
}

// Look at the current character without consuming it.
char Scanner::peek() const {
    if (isAtEnd()) return '\0';
    return source_[current_];
}

// Called after an opening " has been consumed.
void Scanner::scanString() {
    while (peek() != '"' && !isAtEnd()) {
        if (peek() == '\n') line_++;  // strings can span lines
        advance();
    }

    if (isAtEnd()) {
        std::cerr << "[line " << line_ << "] Error: Unterminated string.\n";
        return;
    }

    advance();  // consume the closing "
    addToken(TokenType::STRING);
}

void Scanner::scanToken() {
    char c = advance();
    switch (c) {
        case '(': addToken(TokenType::LEFT_PAREN); break;
        case ')': addToken(TokenType::RIGHT_PAREN); break;
        case '{': addToken(TokenType::LEFT_BRACE); break;
        case '}': addToken(TokenType::RIGHT_BRACE); break;
        case ',': addToken(TokenType::COMMA); break;
        case ';': addToken(TokenType::SEMICOLON); break;
        case '+': addToken(TokenType::PLUS); break;
        case '-': addToken(TokenType::MINUS); break;
        case '*': addToken(TokenType::STAR); break;
        case '/': addToken(TokenType::SLASH); break;
        case '%': addToken(TokenType::PERCENT); break;
        case '=': addToken(match('=') ? TokenType::EQUAL_EQUAL : TokenType::EQUAL); break;
        case '<': addToken(match('=') ? TokenType::LESS_EQUAL : TokenType::LESS); break;
        case '>': addToken(match('=') ? TokenType::GREATER_EQUAL : TokenType::GREATER); break;
        case '.': addToken(match('.') ? TokenType::DOT_DOT : TokenType::DOT); break;
        case '!':
            if (match('=')) {
                addToken(TokenType::BANG_EQUAL);
            } else {
                std::cerr << "[line " << line_ << "] Error: Use 'not' instead of '!'\n";
            }
            break;

            case '#':
            // Comment: skip until the end of the line
            while (peek() != '\n' && !isAtEnd()) advance();
            break;

            case '"': scanString(); break;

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
        case TokenType::LEFT_BRACE: return "LEFT_BRACE";
        case TokenType::RIGHT_BRACE: return "RIGHT_BRACE";
        case TokenType::COMMA: return "COMMA";
        case TokenType::SEMICOLON: return "SEMICOLON";
        case TokenType::PLUS: return "PLUS";
        case TokenType::MINUS: return "MINUS";
        case TokenType::STAR: return "STAR";
        case TokenType::SLASH: return "SLASH";
        case TokenType::PERCENT: return "PERCENT";
        case TokenType::EQUAL: return "EQUAL";
        case TokenType::EQUAL_EQUAL: return "EQUAL_EQUAL";
        case TokenType::LESS: return "LESS";
        case TokenType::LESS_EQUAL: return "LESS_EQUAL";
        case TokenType::GREATER: return "GREATER";
        case TokenType::GREATER_EQUAL: return "GREATER_EQUAL";
        case TokenType::DOT: return "DOT";
        case TokenType::DOT_DOT: return "DOT_DOT";
        case TokenType::BANG_EQUAL: return "BANG_EQUAL";
        case TokenType::STRING: return "STRING";
        default: return "UNKNOWN";
    }
}

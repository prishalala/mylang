#include "scanner.h"

#include <iostream>
#include <unordered_map>
#include <utility>

static bool isDigit(char c) {
    return c >= '0' && c <= '9';
}

static bool isAlpha(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}

static bool isAlphaNumeric(char c) {
    return isAlpha(c) || isDigit(c);
}

// Every reserved word in the language.
static const std::unordered_map<std::string, TokenType> keywords = {
    {"let", TokenType::LET},       {"fn", TokenType::FN},
    {"return", TokenType::RETURN}, {"if", TokenType::IF},
    {"else", TokenType::ELSE},     {"while", TokenType::WHILE},
    {"for", TokenType::FOR},       {"in", TokenType::IN},
    {"and", TokenType::AND},       {"or", TokenType::OR},
    {"not", TokenType::NOT},       {"true", TokenType::TRUE},
    {"false", TokenType::FALSE},   {"none", TokenType::NONE},
};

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

// If the next character is `expected`, consume it and return true.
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

// Look two characters ahead without consuming anything.
char Scanner::peekNext() const {
    if (current_ + 1 >= static_cast<int>(source_.size())) return '\0';
    return source_[current_ + 1];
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

// Called after the first digit has been consumed.
void Scanner::scanNumber() {
    while (isDigit(peek())) advance();

    // Decimal part: only if '.' is followed by a digit (so 0..5 still works)
    if (peek() == '.' && isDigit(peekNext())) {
        advance();  // consume the '.'
        while (isDigit(peek())) advance();
    }

    addToken(TokenType::NUMBER);
}

// Called after the first letter has been consumed.
void Scanner::scanIdentifier() {
    while (isAlphaNumeric(peek())) advance();

    std::string text = source_.substr(start_, current_ - start_);
    auto it = keywords.find(text);
    if (it != keywords.end()) {
        addToken(it->second);              // it's a keyword
    } else {
        addToken(TokenType::IDENTIFIER);   // it's a name
    }
}

void Scanner::scanToken() {
    char c = advance();
    switch (c) {
        // Single-character tokens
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

        // One- or two-character tokens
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

        // Comments
        case '#':
            while (peek() != '\n' && !isAtEnd()) advance();
            break;

        // Strings
        case '"': scanString(); break;

        // Whitespace
        case ' ':
        case '\r':
        case '\t':
            break;
        case '\n':
            line_++;
            break;

        default:
            if (isDigit(c)) {
                scanNumber();
            } else if (isAlpha(c)) {
                scanIdentifier();
            } else {
                std::cerr << "[line " << line_ << "] Error: Unexpected character '"
                          << c << "'\n";
            }
            break;
    }
}

std::string tokenTypeToString(TokenType type) {
    switch (type) {
        case TokenType::LEFT_PAREN: return "LEFT_PAREN";
        case TokenType::RIGHT_PAREN: return "RIGHT_PAREN";
        case TokenType::LEFT_BRACE: return "LEFT_BRACE";
        case TokenType::RIGHT_BRACE: return "RIGHT_BRACE";
        case TokenType::COMMA: return "COMMA";
        case TokenType::DOT: return "DOT";
        case TokenType::SEMICOLON: return "SEMICOLON";
        case TokenType::PLUS: return "PLUS";
        case TokenType::MINUS: return "MINUS";
        case TokenType::STAR: return "STAR";
        case TokenType::SLASH: return "SLASH";
        case TokenType::PERCENT: return "PERCENT";
        case TokenType::BANG_EQUAL: return "BANG_EQUAL";
        case TokenType::EQUAL: return "EQUAL";
        case TokenType::EQUAL_EQUAL: return "EQUAL_EQUAL";
        case TokenType::GREATER: return "GREATER";
        case TokenType::GREATER_EQUAL: return "GREATER_EQUAL";
        case TokenType::LESS: return "LESS";
        case TokenType::LESS_EQUAL: return "LESS_EQUAL";
        case TokenType::DOT_DOT: return "DOT_DOT";
        case TokenType::IDENTIFIER: return "IDENTIFIER";
        case TokenType::STRING: return "STRING";
        case TokenType::NUMBER: return "NUMBER";
        case TokenType::LET: return "LET";
        case TokenType::FN: return "FN";
        case TokenType::RETURN: return "RETURN";
        case TokenType::IF: return "IF";
        case TokenType::ELSE: return "ELSE";
        case TokenType::WHILE: return "WHILE";
        case TokenType::FOR: return "FOR";
        case TokenType::IN: return "IN";
        case TokenType::AND: return "AND";
        case TokenType::OR: return "OR";
        case TokenType::NOT: return "NOT";
        case TokenType::TRUE: return "TRUE";
        case TokenType::FALSE: return "FALSE";
        case TokenType::NONE: return "NONE";
        case TokenType::END_OF_FILE: return "EOF";
    }
    return "UNKNOWN";
}
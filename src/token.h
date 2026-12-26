#pragma once

#include <string>

// Every kind of token your language understands.
// TODO: add the rest as you design your syntax (see examples/).
enum class TokenType {
    // Single-character tokens
    LEFT_PAREN, RIGHT_PAREN, LEFT_BRACE, RIGHT_BRACE,
    COMMA, DOT, MINUS, PLUS, SEMICOLON, SLASH, STAR,

    // One- or two-character tokens
    BANG, BANG_EQUAL,
    EQUAL, EQUAL_EQUAL,
    GREATER, GREATER_EQUAL,
    LESS, LESS_EQUAL,

    // Literals
    IDENTIFIER, STRING, NUMBER,

    // Keywords
    // TODO: match these to your language (let/var, fn/func, ...)
    LET, FN, RETURN, IF, ELSE, WHILE, FOR,
    TRUE, FALSE, NIL, AND, OR, PRINT,

    END_OF_FILE
};

struct Token {
    TokenType type;
    std::string lexeme;  // the exact text from the source, e.g. "123" or "fib"
    int line;            // for error messages

    // TODO (later): store the literal value too (number or string).
};

// Handy for debugging: turns a TokenType into "LEFT_PAREN" etc.
std::string tokenTypeToString(TokenType type);

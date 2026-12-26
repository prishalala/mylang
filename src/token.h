#pragma once

#include <string>

// Every kind of token the language understands.
// Syntax: Python-style readability, `let` / `fn`, curly braces, semicolons.
// See examples/tour.ml for every feature in use.
enum class TokenType {
    // Single-character tokens
    LEFT_PAREN, RIGHT_PAREN,   // ( )
    LEFT_BRACE, RIGHT_BRACE,   // { }
    COMMA, DOT, SEMICOLON,     // , . ;
    PLUS, MINUS, STAR, SLASH,  // + - * /
    PERCENT,                   // %

    // One- or two-character tokens
    BANG_EQUAL,                // !=   (a lone ! is an error: use `not`)
    EQUAL, EQUAL_EQUAL,        // =  ==
    GREATER, GREATER_EQUAL,    // >  >=
    LESS, LESS_EQUAL,          // <  <=
    DOT_DOT,                   // ..   (ranges: 0..5)

    // Literals
    IDENTIFIER, STRING, NUMBER,

    // Keywords
    LET, FN, RETURN,
    IF, ELSE, WHILE, FOR, IN,
    AND, OR, NOT,
    TRUE, FALSE, NONE,

    END_OF_FILE
};

// Notes for the scanner:
// - Comments start with # and run to the end of the line.
// - `print` is NOT a keyword: it's a built-in function, so it scans as an IDENTIFIER.

struct Token {
    TokenType type;
    std::string lexeme;  // the exact text from the source, e.g. "123" or "fib"
    int line;            // for error messages

    // TODO (later): store the literal value too (number or string).
};

// Handy for debugging: turns a TokenType into "LEFT_PAREN" etc.
std::string tokenTypeToString(TokenType type);
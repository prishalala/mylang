#pragma once

#include <string>
#include <vector>

#include "token.h"

// Turns source text into a list of tokens.
// Crafting Interpreters, chapter 4.
class Scanner {
public:
    explicit Scanner(std::string source);
    std::vector<Token> scanTokens();

private:
    std::string source_;
    std::vector<Token> tokens_;
    int start_ = 0;    // first character of the token being scanned
    int current_ = 0;  // character currently being looked at
    int line_ = 1;

    bool isAtEnd() const;
    void scanToken();
    char advance();
    void addToken(TokenType type);
    bool match(char expected);
    char peek() const;
    char peekNext() const;
    void scanString();
    void scanNumber();
    void scanIdentifier();
};

#include "lexer/Lexer.hpp"
#include <cctype>

using namespace std;

namespace tensorforge {

Lexer::Lexer(const string& source)
    : source(source), position(0), line(1), column(1) {}

char Lexer::currentChar() const {
    if (position >= source.size()) {
        return '\0';
    }

    return source[position];
}

char Lexer::peek() const {
    if (position + 1 >= source.size()) {
        return '\0';
    }

    return source[position + 1];
}

void Lexer::advance() {
    if (currentChar() == '\n') {
        line++;
        column = 1;
    } else {
        column++;
    }

    position++;
}

void Lexer::skipWhitespace() {
    while (currentChar() != '\0' &&
           isspace(static_cast<unsigned char>(currentChar()))) {
        advance();
    }
}

void Lexer::tokenizeIdentifier() {
    size_t start = position;
    size_t startLine = line;
    size_t startColumn = column;

    while (currentChar() != '\0' &&
           (isalnum(static_cast<unsigned char>(currentChar())) ||
            currentChar() == '_')) {
        advance();
    }

    string lexeme = source.substr(start, position - start);

    TokenType type = TokenType::Identifier;

    if (lexeme == "tensor") {
        type = TokenType::Tensor;
    }

    tokens.emplace_back(type, lexeme, startLine, startColumn);
}

void Lexer::tokenizeNumber() {
    size_t start = position;
    size_t startLine = line;
    size_t startColumn = column;

    while (currentChar() != '\0' &&
           isdigit(static_cast<unsigned char>(currentChar()))) {
        advance();
    }

    if (currentChar() == '.') {
        advance();

        while (currentChar() != '\0' &&
               isdigit(static_cast<unsigned char>(currentChar()))) {
            advance();
        }
    }

    if (currentChar() == 'e' || currentChar() == 'E') {
        size_t exponentPosition = position;
        size_t exponentColumn = column;

        advance();

        if (currentChar() == '+' || currentChar() == '-') {
            advance();
        }

        if (!isdigit(static_cast<unsigned char>(currentChar()))) {
            position = exponentPosition;
            column = exponentColumn;
        } else {
            while (currentChar() != '\0' &&
                   isdigit(static_cast<unsigned char>(currentChar()))) {
                advance();
            }
        }
    }

    string lexeme = source.substr(start, position - start);

    tokens.emplace_back(TokenType::Number, lexeme, startLine, startColumn);
}

vector<Token> Lexer::tokenize() {
    tokens.clear();

    while (currentChar() != '\0') {
        skipWhitespace();

        if (currentChar() == '\0') {
            break;
        }

        if (isalpha(static_cast<unsigned char>(currentChar())) ||
            currentChar() == '_') {
            tokenizeIdentifier();
            continue;
        }

        if (isdigit(static_cast<unsigned char>(currentChar())) ||
            (currentChar() == '.' &&
             isdigit(static_cast<unsigned char>(peek())))) {
            tokenizeNumber();
            continue;
        }

        size_t startLine = line;
        size_t startColumn = column;

        TokenType type = TokenType::Invalid;
        string lexeme(1, currentChar());

        switch (currentChar()) {
            case '+':
                type = TokenType::Plus;
                break;

            case '-':
                type = TokenType::Minus;
                break;

            case '*':
                type = TokenType::Star;
                break;

            case '/':
                type = TokenType::Slash;
                break;

            case '=':
                type = TokenType::Equal;
                break;

            case '(':
                type = TokenType::LeftParen;
                break;

            case ')':
                type = TokenType::RightParen;
                break;

            case ',':
                type = TokenType::Comma;
                break;

            case ';':
                type = TokenType::Semicolon;
                break;

            default:
                type = TokenType::Invalid;
                break;
        }

        tokens.emplace_back(type, lexeme, startLine, startColumn);
        advance();
    }

    tokens.emplace_back(TokenType::EndOfFile, "", line, column);

    return tokens;
}

}

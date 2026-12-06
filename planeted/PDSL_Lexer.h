#ifndef PLANETED_PDSL_LEXER_H
#define PLANETED_PDSL_LEXER_H

#include <string>
#include <unordered_map>
#include <vector>

#include "PDSL_Token.h"
#include "ITokenStream.h"

namespace Planeted
{
    class Lexer : public ITokenStream
    {
    public:
        Lexer(const std::string &source);
        Token Next() override;

        std::vector<Token> Tokenize();

    private:
        void readWhitespaceAndComments();

        Token readIdentifier();
        Token readNumber();
        Token readString();

        char peek() const;
        char peekNext() const;
        char advance();
        bool advanceIf(char expected);

        std::string source;
        size_t pos;
    };
}
#endif

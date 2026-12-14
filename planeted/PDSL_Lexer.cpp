#include "PDSL_Lexer.h"
#include "PLNames.h"

#include <stdexcept>

namespace Planeted
{
    static const std::unordered_map<std::string, TokenTypeEnum> keywordDict =
    {
        {PLNames::KeywordTrue, TokenTypeEnum::BoolLiteral},
        {PLNames::KeywordFalse, TokenTypeEnum::BoolLiteral},
        {PLNames::KeywordOr, TokenTypeEnum::Or},
        {PLNames::KeywordAnd, TokenTypeEnum::And},
        {PLNames::KeywordNot, TokenTypeEnum::Not},
        {PLNames::KeywordNull, TokenTypeEnum::NullLiteral},
        {PLNames::KeywordImport, TokenTypeEnum::Import},
        {PLNames::KeywordReturn, TokenTypeEnum::Return},
        {PLNames::KeywordFunc, TokenTypeEnum::Func},
    };

    Lexer::Lexer(const std::string &source) :
        source(source), pos(0)
    { }

    std::vector<Token> Lexer::Tokenize()
    {
        std::vector<Token> result;

        while(true)
        {
            Token current = this->Next();
            result.push_back(current);

            if(current.TokenType == TokenTypeEnum::End)
            {
                break;
            }
        }
        return result;
    }

    Token Lexer::Next()
    {
        this->readWhitespaceAndComments();

        char c = this->peek();

        if(c == '\0')
        {
            return {TokenTypeEnum::End, ""};
        }

        if(std::isalpha(c) || c == '_')
        {
            return this->readIdentifier();
        }

        if(std::isdigit(c))
        {
            return this->readNumber();
        }

        if(c == '"')
        {
            return this->readString();
        }

        this->advance();

        switch(c)
        {
        case '=':
            if(this->advanceIf('='))
            {
                return {TokenTypeEnum::EqualEqual, "=="};
            }
            return {TokenTypeEnum::Equals, "="};
            break;
        case '!':
            if(this->advanceIf('='))
            {
                return {TokenTypeEnum::BangEqual, "!="};
            }
            return {TokenTypeEnum::Bang, "!"};
            break;
        case '>':
            if(this->advanceIf('='))
            {
                return {TokenTypeEnum::GreaterEqual, ">="};
            }
            return {TokenTypeEnum::Greater, ">"};
            break;
        case '<':
            if(this->advanceIf('='))
            {
                return {TokenTypeEnum::LessEqual, "<="};
            }
            return {TokenTypeEnum::Less, "<"};
            break;
        case ':':
            return {TokenTypeEnum::Colon, ":"};
        case ';':
            return {TokenTypeEnum::Semicolon, ";"};
        case '(':
            return {TokenTypeEnum::LParen, "("};
        case ')':
            return {TokenTypeEnum::RParen, ")"};
        case '[':
            return {TokenTypeEnum::LBrack, "["};
        case ']':
            return {TokenTypeEnum::RBrack, "]"};
        case '{':
            return {TokenTypeEnum::LBrace, "{"};
        case '}':
            return {TokenTypeEnum::RBrace, "}"};
        case ',':
            return {TokenTypeEnum::Comma, ","};
        case '-':
            return {TokenTypeEnum::Minus, "-"};
        case '+':
            return {TokenTypeEnum::Plus, "+"};
        case '*':
            return {TokenTypeEnum::Star, "*"};
        default:
            throw std::runtime_error("unexpected character: " + c);
            break;
        }
    }

    void Lexer::readWhitespaceAndComments()
    {
        while(true)
        {
            while(std::isspace(this->peek()))
            {
                this->advance();
            }

            if(this->peek() == '/' && this->peekNext() == '/')
            {
                while(this->peek() != '\n' && this->peek() != '\0')
                {
                    this->advance();
                }
                continue;
            }

            if(this->peek() == '/' && this->peekNext() == '*')
            {
                this->advance(); // /
                this->advance(); // *

                while(true)
                {
                    if(this->peek() == '\0')
                    {
                        throw std::runtime_error("Unterminated block comment.");
                    }

                    if(this->peek() == '*' && this->peekNext() == '/')
                    {
                        this->advance(); // *
                        this->advance(); // /
                        break;
                    }
                    this->advance();
                }
                continue;
            }

            break;
        }
    }

    Token Lexer::readIdentifier()
    {
        std::string lexeme;

        while (std::isalnum(this->peek()) || this->peek() == '_')
        {
            lexeme += this->advance();
        }

        std::unordered_map<std::string, TokenTypeEnum>::const_iterator it;
        it = keywordDict.find(lexeme);
        if(it != keywordDict.end())
        {
            return {it->second, lexeme};
        }
        return {TokenTypeEnum::Identifier, lexeme};
    }

    Token Lexer::readNumber()
    {
        std::string lexeme;
        bool isFloat = false;

        while(std::isdigit(this->peek()) || this->peek() == '.')
        {
            if(this->peek() == '.')
            {
                if(isFloat)
                {
                    throw std::runtime_error("Invalid float.");
                }
                isFloat = true;
            }
            lexeme += this->advance();
        }

        if(isFloat)
        {
            return {TokenTypeEnum::FloatLiteral, lexeme};
        }
        return {TokenTypeEnum::IntLiteral, lexeme};
    }

    Token Lexer::readString()
    {
        std::string lexeme;

        if(this->peek() == '"')
        {
            this->advance(); // discard initial "

            while(this->peek() != '"')
            {
                if(this->peek() == '\0')
                {
                    throw std::runtime_error("unterminated string literal.");
                }
                lexeme += this->advance();
            }
            this->advance(); // discard final "
        }
        return {TokenTypeEnum::StringLiteral, lexeme};
    }

    char Lexer::peek() const
    {
        if(this->pos >= this->source.size())
        {
            return '\0';
        }
        return this->source[pos];
    }

    char Lexer::peekNext() const
    {
        size_t next = this->pos + 1;
        if(next >= this->source.size())
        {
            return '\0';
        }
        return this->source[next];
    }

    char Lexer::advance()
    {
        if(this->pos >= this->source.size())
        {
            return '\0';
        }
        return this->source[this->pos++];
    }

    bool Lexer::advanceIf(char expected)
    {
        if (this->pos >= this->source.size())
        {
            return false;
        }
        if (this->source[this->pos] != expected)
        {
            return false;
        }
        this->pos++;
        return true;
    }
}

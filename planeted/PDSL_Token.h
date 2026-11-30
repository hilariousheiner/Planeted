#ifndef PLANETED_PDSL_TOKEN_H
#define PLANETED_PDSL_TOKEN_H

#include <string>

namespace Planeted
{
    enum class TokenTypeEnum
    {
        Identifier,

        IntLiteral,
        FloatLiteral,
        BoolLiteral,
        StringLiteral,
        NullLiteral,

        Import,
        Return,

        Or,
        And,
        Not,

        Equals,
        Semicolon,
        LParen,
        RParen,
        LBrack,
        RBrack,
        Comma,
        Minus,
        Plus,
        Star,

        End
    };

    struct Token
    {
        TokenTypeEnum TokenType;
        std::string Lexeme;
    };

    inline std::string TokenTypeToString(TokenTypeEnum tokenType)
    {
        std::string result = "unknown token type";
        switch(tokenType)
        {
        case TokenTypeEnum::Identifier:
            result = "Identifier";
            break;
        case TokenTypeEnum::IntLiteral:
            result = "IntLiteral";
            break;
        case TokenTypeEnum::FloatLiteral:
            result = "FloatLiteral";
            break;
        case TokenTypeEnum::BoolLiteral:
            result = "BoolLiteral";
            break;
        case TokenTypeEnum::StringLiteral:
            result = "StringLiteral";
            break;
        case TokenTypeEnum::NullLiteral:
            result = "NullLiteral";
            break;
        case TokenTypeEnum::Import:
            result = "Import";
            break;
        case TokenTypeEnum::Return:
            result = "Return";
            break;
        case TokenTypeEnum::Or:
            result = "Or";
            break;
        case TokenTypeEnum::And:
            result = "And";
            break;
        case TokenTypeEnum::Not:
            result = "Not";
            break;
        case TokenTypeEnum::Equals:
            result = "Equals";
            break;
        case TokenTypeEnum::Semicolon:
            result = "Semicolon";
            break;
        case TokenTypeEnum::LParen:
            result = "(";
            break;
        case TokenTypeEnum::RParen:
            result = ")";
            break;
        case TokenTypeEnum::LBrack:
            result = "[";
            break;
        case TokenTypeEnum::RBrack:
            result = "]";
            break;
        case TokenTypeEnum::Comma:
            result = ",";
            break;
        case TokenTypeEnum::Minus:
            result = "-";
            break;
        case TokenTypeEnum::Plus:
            result = "+";
            break;
        case TokenTypeEnum::Star:
            result = "*";
            break;
        case TokenTypeEnum::End:
            result = "End";
            break;
        default:
            break;
        }
        return result;
    }
}
#endif

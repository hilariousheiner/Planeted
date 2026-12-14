#ifndef PLANETED_PDSL_TOKEN_H
#define PLANETED_PDSL_TOKEN_H

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>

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

        Func,

        Or,
        And,
        Not,

        Equals,
        Bang,
        Colon,
        Semicolon,
        LParen,
        RParen,
        LBrack,
        RBrack,
        LBrace,
        RBrace,
        Comma,
        Minus,
        Plus,
        Star,

        EqualEqual,
        BangEqual,
        Greater,
        Less,
        GreaterEqual,
        LessEqual,

        End
    };

    class Token
    {
    public:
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
        case TokenTypeEnum::Func:
            result = "Func";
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
        case TokenTypeEnum::Bang:
            result = "!";
            break;
        case TokenTypeEnum::Semicolon:
            result = "Semicolon";
            break;
        case TokenTypeEnum::Colon:
            result = ":";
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
        case TokenTypeEnum::LBrace:
            result = "{";
            break;
        case TokenTypeEnum::RBrace:
            result = "}";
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
        case TokenTypeEnum::EqualEqual:
            result = "==";
            break;
        case TokenTypeEnum::BangEqual:
            result = "!=";
            break;
        case TokenTypeEnum::Greater:
            result = ">";
            break;
        case TokenTypeEnum::Less:
            result = "<";
            break;
        case TokenTypeEnum::GreaterEqual:
            result = ">=";
            break;
        case TokenTypeEnum::LessEqual:
            result = "<=";
            break;
        case TokenTypeEnum::End:
            result = "End";
            break;
        default:
            break;
        }
        return result;
    }

    inline void PrintTokens(const std::vector<Token>& tokens)
    {
        std::cout << std::left
              << std::setw(20) << "Token Type"
              << std::setw(20) << "Lexeme"
              << '\n';

        std::cout << std::string(40, '-') << '\n';

        for (const Token &token : tokens)
        {
            std::cout << std::left
                  << std::setw(20) << TokenTypeToString(token.TokenType)
                  << std::setw(20) << token.Lexeme
                  << '\n';
        }
    }
}
#endif

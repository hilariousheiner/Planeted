#include "PDSL_Parser.h"

namespace Planeted
{
    Parser::Parser(ITokenStream &tokenStream)
        : tokenStream(tokenStream)
    {
        this->nextToken = this->tokenStream.Next();
        this->advance();
    }

    StatementBlock Parser::Parse()
    {
        StatementBlock result;

        while(this->currentToken.TokenType != TokenTypeEnum::End)
        {
            result.Statements.push_back(this->parseStatement());
        }
        return result;
    }

    std::unique_ptr<IStatementASTNode> Parser::parseStatement()
    {
        std::unique_ptr<IStatementASTNode> result;

        switch(this->currentToken.TokenType)
        {
        case TokenTypeEnum::LBrace:
            result = this->parseStatementBlock();
            break;
        case TokenTypeEnum::Func:
            result = this->parseFuncStatement();
            break;
        case TokenTypeEnum::Return:
            result = this->parseReturnStatement();
            break;
        case TokenTypeEnum::Import:
            result = this->parseImportStatement();
            break;
        case TokenTypeEnum::Equals:
            result = this->parseAssignmentStatement();
            break;
        default:
            if(this->nextToken.TokenType == TokenTypeEnum::Equals)
            {
                result = this->parseAssignmentStatement();
            }
            else
            {
                if(this->nextToken.TokenType == TokenTypeEnum::Colon)
                {
                    result = this->parseVariableDeclarationStatement();
                }
                else
                {
                    result = this->parseExpressionStatement();
                }
            }
            break;
        }
        return result;
    }

    std::unique_ptr<IStatementASTNode> Parser::parseStatementBlock()
    {
        std::unique_ptr<StatementBlock> result = std::make_unique<StatementBlock>();

        this->expect(TokenTypeEnum::LBrace);

        while(this->currentToken.TokenType != TokenTypeEnum::RBrace)
        {
            if(this->currentToken.TokenType == TokenTypeEnum::End)
            {
                throw std::runtime_error("unterminated statement block");
            }
            result->Statements.push_back(this->parseStatement());
        }

        this->expect(TokenTypeEnum::RBrace);

        return result;
    }

    std::unique_ptr<IStatementASTNode> Parser::parseFuncStatement()
    {
        // func
        this->expect(TokenTypeEnum::Func);

        // identifier
        std::string name = this->expect(TokenTypeEnum::Identifier).Lexeme;

        // signature
        std::unique_ptr<FunctionSignature> functionSignature = this->parseFunctionSignature();

        // body
        std::unique_ptr<IStatementASTNode> functionBody = this->parseStatementBlock();

        return std::make_unique<FuncStatement>(name, std::move(functionSignature), std::move(functionBody));
    }

    std::unique_ptr<IStatementASTNode> Parser::parseImportStatement()
    {
        this->expect(TokenTypeEnum::Import);

        std::string path = this->expect(TokenTypeEnum::StringLiteral).Lexeme;

        return std::make_unique<ImportStatement>(path);
    }

    std::unique_ptr<IStatementASTNode> Parser::parseReturnStatement()
    {
        // return
        this->expect(TokenTypeEnum::Return);

        // expression
        std::unique_ptr<IExpressionASTNode> expression = this->parseExpression();

        // ;
        this->expect(TokenTypeEnum::Semicolon);

        return std::make_unique<ReturnStatement>(std::move(expression));
    }

    std::unique_ptr<IStatementASTNode> Parser::parseVariableDeclarationStatement()
    {
        std::unique_ptr<TypedIdenfifier> typedIdenfifier = this->parseTypedIdentifier();
        std::unique_ptr<IExpressionASTNode> initializerExpression = nullptr;

        if(this->currentToken.TokenType == TokenTypeEnum::Semicolon)
        {
            this->advance();
        }
        else
        {
            if(this->currentToken.TokenType == TokenTypeEnum::Equals)
            {
                this->advance();
                initializerExpression = this->parseExpression();
                this->expect(TokenTypeEnum::Semicolon);
            }
            else
            {
                throw std::runtime_error("Unexpected token: " + TokenTypeToString(this->currentToken.TokenType) + " (expected ; or =)");
            }
        }
        return std::make_unique<VariableDeclarationStatement>(std::move(typedIdenfifier), std::move(initializerExpression));
    }


    std::unique_ptr<IStatementASTNode> Parser::parseAssignmentStatement()
    {
        // identifier
        std::string name = this->expect(TokenTypeEnum::Identifier).Lexeme;

        // =
        this->expect(TokenTypeEnum::Equals);

        // expression
        std::unique_ptr<IExpressionASTNode> expression = this->parseExpression();

        // ;
        this->expect(TokenTypeEnum::Semicolon);

        return std::make_unique<AssignmentStatement>(name, std::move(expression));
    }

    std::unique_ptr<IStatementASTNode> Parser::parseExpressionStatement()
    {
        std::unique_ptr<IExpressionASTNode> expression = this->parseExpression();

        // ;
        this->expect(TokenTypeEnum::Semicolon);

        return std::make_unique<ExpressionStatement>(std::move(expression));
    }

    std::unique_ptr<IExpressionASTNode> Parser::parseExpression()
    {
        return this->parseLogicalOrExpression();
    }

    std::unique_ptr<IExpressionASTNode> Parser::parseLogicalOrExpression()
    {
        std::unique_ptr<IExpressionASTNode> result = this->parseLogicalAndExpression();

        while(this->currentToken.TokenType == TokenTypeEnum::Or)
        {
            TokenTypeEnum op = TokenTypeEnum::Or;
            this->advance();

            std::unique_ptr<IExpressionASTNode> rhs = this->parseLogicalAndExpression();

            result = std::make_unique<LogicalBinaryExpression>(op, std::move(result), std::move(rhs));
        }
        return result;
    }

    std::unique_ptr<IExpressionASTNode> Parser::parseLogicalAndExpression()
    {
        std::unique_ptr<IExpressionASTNode> result = this->parseEqualityExpression();

        while(this->currentToken.TokenType == TokenTypeEnum::And)
        {
            TokenTypeEnum op = TokenTypeEnum::And;
            this->advance();

            std::unique_ptr<IExpressionASTNode> rhs = this->parseEqualityExpression();

            result = std::make_unique<LogicalBinaryExpression>(op, std::move(result), std::move(rhs));
        }
        return result;
    }

    std::unique_ptr<IExpressionASTNode> Parser::parseEqualityExpression()
    {
        std::unique_ptr<IExpressionASTNode> result = this->parseOrderExpression();

        if((this->currentToken.TokenType == TokenTypeEnum::EqualEqual) || (this->currentToken.TokenType == TokenTypeEnum::BangEqual))
        {
            TokenTypeEnum op = this->currentToken.TokenType;
            this->advance();

            std::unique_ptr<IExpressionASTNode> rhs = this->parseOrderExpression();

            result = std::make_unique<BinaryExpression>(op, std::move(result), std::move(rhs));
        }
        return result;
    }
    std::unique_ptr<IExpressionASTNode> Parser::parseOrderExpression()
    {
        std::unique_ptr<IExpressionASTNode> result = this->parseSumExpression();

        if((this->currentToken.TokenType == TokenTypeEnum::Greater)
           || (this->currentToken.TokenType == TokenTypeEnum::Less)
           || (this->currentToken.TokenType == TokenTypeEnum::GreaterEqual)
           || (this->currentToken.TokenType == TokenTypeEnum::LessEqual))
        {
            TokenTypeEnum op = this->currentToken.TokenType;
            this->advance();

            std::unique_ptr<IExpressionASTNode> rhs = this->parseSumExpression();

            result = std::make_unique<BinaryExpression>(op, std::move(result), std::move(rhs));
        }
        return result;
    }


    std::unique_ptr<IExpressionASTNode> Parser::parseSumExpression()
    {
        std::unique_ptr<IExpressionASTNode> result = this->parseProductExpression();

        while(this->currentToken.TokenType == TokenTypeEnum::Plus)
        {
            TokenTypeEnum op = TokenTypeEnum::Plus;
            this->advance();

            std::unique_ptr<IExpressionASTNode> rhs = this->parseProductExpression();

            result = std::make_unique<BinaryExpression>(op, std::move(result), std::move(rhs));
        }
        return result;
    }

    std::unique_ptr<IExpressionASTNode> Parser::parseProductExpression()
    {
        std::unique_ptr<IExpressionASTNode> result = this->parseUnaryExpression();

        while(this->currentToken.TokenType == TokenTypeEnum::Star)
        {
            TokenTypeEnum op = TokenTypeEnum::Star;
            this->advance();

            std::unique_ptr<IExpressionASTNode> rhs = this->parseUnaryExpression();

            result = std::make_unique<BinaryExpression>(op, std::move(result), std::move(rhs));
        }
        return result;
    }

    std::unique_ptr<IExpressionASTNode> Parser::parseUnaryExpression()
    {
        if( (this->currentToken.TokenType == TokenTypeEnum::Minus) || (this->currentToken.TokenType == TokenTypeEnum::Not) )
        {
            TokenTypeEnum op = this->currentToken.TokenType;
            this->advance();

            std::unique_ptr<IExpressionASTNode> operand = this->parseUnaryExpression();

            if(op == TokenTypeEnum::Not)
            {
                return std::make_unique<NotExpression>(std::move(operand));
            }
            return std::make_unique<UnaryExpression>(op, std::move(operand));
        }
        return this->parsePrimaryExpression();
    }

    std::unique_ptr<IExpressionASTNode> Parser::parsePrimaryExpression()
    {
        if(this->currentToken.TokenType == TokenTypeEnum::Identifier)
        {
            if(this->nextToken.TokenType == TokenTypeEnum::LParen)
            {
                return this->parseCallExpression();
            }
            std::string identifier = this->currentToken.Lexeme;
            this->advance();
            return std::make_unique<VariableExpression>(identifier);
        }
        if(this->currentToken.TokenType == TokenTypeEnum::LParen)
        {
            return this->parseParenthesizedExpression();
        }
        if(this->currentToken.TokenType == TokenTypeEnum::LBrack)
        {
            return this->parseListExpression();
        }
        return this->parseLiteral();
    }

    std::unique_ptr<IExpressionASTNode> Parser::parseLiteral()
    {
        Value result;

        switch(this->currentToken.TokenType)
        {
        case TokenTypeEnum::IntLiteral:
            result = Value(std::stoi(this->currentToken.Lexeme));
            break;
        case TokenTypeEnum::FloatLiteral:
            result = Value(std::stof(this->currentToken.Lexeme));
            break;
        case TokenTypeEnum::BoolLiteral:
            result = Value(this->currentToken.Lexeme == "true");
            break;
        case TokenTypeEnum::StringLiteral:
            result = Value(this->currentToken.Lexeme);
            break;
        case TokenTypeEnum::NullLiteral:
            result = Value::Null();
            break;
        default:
            throw std::runtime_error("Invalid value type: " + TokenTypeToString(this->currentToken.TokenType));
            break;
        }

        this->advance();
        return std::make_unique<ConstantExpression>(result);
    }

    std::unique_ptr<IExpressionASTNode> Parser::parseCallExpression()
    {
        // identifier
        std::string name = this->expect(TokenTypeEnum::Identifier).Lexeme;

        // parse argument list:
        // (
        this->expect(TokenTypeEnum::LParen);

        std::vector<std::unique_ptr<IExpressionASTNode>> args;

        if(this->currentToken.TokenType != TokenTypeEnum::RParen)
        {
            while(true)
            {
                args.push_back(this->parseExpression());
                if(this->currentToken.TokenType == TokenTypeEnum::Comma)
                {
                    this->advance();
                    continue;
                }
                break;
            }
        }
        // )

        this->expect(TokenTypeEnum::RParen);
        return std::make_unique<CallExpression>(name, std::move(args));
    }


    std::unique_ptr<FunctionSignature> Parser::parseFunctionSignature()
    {
        std::unique_ptr<FunctionSignature> result = std::make_unique<FunctionSignature>();

        // (
        this->expect(TokenTypeEnum::LParen);

        if(this->currentToken.TokenType != TokenTypeEnum::RParen)
        {
            while(true)
            {
                result->ParametersList.push_back(this->parseTypedIdentifier());
                if(this->currentToken.TokenType == TokenTypeEnum::Comma)
                {
                    this->advance();
                    continue;
                }
                break;
            }
        }
        // )
        this->expect(TokenTypeEnum::RParen);

        return result;
    }

    std::unique_ptr<IExpressionASTNode> Parser::parseParenthesizedExpression()
    {
        // (
        this->expect(TokenTypeEnum::LParen);

        std::vector<std::unique_ptr<IExpressionASTNode>> args;

        if(this->currentToken.TokenType == TokenTypeEnum::RParen)
        {
            this->advance();
            return std::make_unique<TupleExpression>(std::move(args));
        }

        std::unique_ptr<IExpressionASTNode> first = this->parseExpression();

        if(this->currentToken.TokenType == TokenTypeEnum::Comma)
        {
            args.push_back(std::move(first));

            while(true)
            {
                if(this->currentToken.TokenType == TokenTypeEnum::Comma)
                {
                    this->advance();
                }
                else
                {
                    break;
                }
                args.push_back(this->parseExpression());
            }
            // )
            this->expect(TokenTypeEnum::RParen);
            return std::make_unique<TupleExpression>(std::move(args));
        }
        this->expect(TokenTypeEnum::RParen);
        return first;
    }
    std::unique_ptr<IExpressionASTNode> Parser::parseListExpression()
    {
        // [
        this->expect(TokenTypeEnum::LBrack);

        std::vector<std::unique_ptr<IExpressionASTNode>> args;

        if(this->currentToken.TokenType != TokenTypeEnum::RBrack)
        {
            while(true)
            {
                args.push_back(this->parseExpression());
                if(this->currentToken.TokenType == TokenTypeEnum::Comma)
                {
                    this->advance();
                    continue;
                }
                break;
            }
        }
        // ]

        this->expect(TokenTypeEnum::RBrack);
        return std::make_unique<ListExpression>(std::move(args));
    }

    std::unique_ptr<TypedIdenfifier> Parser::parseTypedIdentifier()
    {
        // identifier
        std::string name = this->expect(TokenTypeEnum::Identifier).Lexeme;

        // :
        this->expect(TokenTypeEnum::Colon);

        // identifier
        std::string typeName = this->expect(TokenTypeEnum::Identifier).Lexeme;

        return std::make_unique<TypedIdenfifier>(name, typeName);
    }

    void Parser::advance()
    {
        this->currentToken = this->nextToken;
        this->nextToken = this->tokenStream.Next();
    }

    Token Parser::expect(TokenTypeEnum tokenType)
    {
        if(this->currentToken.TokenType != tokenType)
        {
            throw std::runtime_error("Unexpected token: " + TokenTypeToString(this->currentToken.TokenType) + " (expected " + TokenTypeToString(tokenType) + ")");
        }

        Token result = this->currentToken;
        this->advance();

        return result;
    }
}

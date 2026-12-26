#ifndef PLANETED_PDSL_PARSER_H
#define PLANETED_PDSL_PARSER_H

#include "PDSL.h"
#include "PDSL_Ast.h"

#include <memory>

namespace Planeted
{
    class Parser
    {
    public:
        Parser(ITokenStream &tokenStream);

        StatementBlock Parse();

    private:

        std::unique_ptr<IStatementASTNode> parseStatement();

        std::unique_ptr<IStatementASTNode> parseStatementBlock();

        std::unique_ptr<IStatementASTNode> parseFuncStatement();

        std::unique_ptr<IStatementASTNode> parseImportStatement();

        std::unique_ptr<IStatementASTNode> parseReturnStatement();

        std::unique_ptr<IStatementASTNode> parseVariableDeclarationStatement();

        std::unique_ptr<IStatementASTNode> parseAssignmentStatement();

        std::unique_ptr<IStatementASTNode> parseExpressionStatement();

        std::unique_ptr<IExpressionASTNode> parseExpression();

        std::unique_ptr<IExpressionASTNode> parseLogicalOrExpression();

        std::unique_ptr<IExpressionASTNode> parseLogicalAndExpression();

        std::unique_ptr<IExpressionASTNode> parseEqualityExpression();
        std::unique_ptr<IExpressionASTNode> parseOrderExpression();

        std::unique_ptr<IExpressionASTNode> parseSumExpression();

        std::unique_ptr<IExpressionASTNode> parseProductExpression();

        std::unique_ptr<IExpressionASTNode> parseUnaryExpression();

        std::unique_ptr<IExpressionASTNode> parsePrimaryExpression();

        std::unique_ptr<IExpressionASTNode> parseLiteral();

        std::unique_ptr<IExpressionASTNode> parseCallExpression();

        std::unique_ptr<IExpressionASTNode> parseParenthesizedExpression();

        std::unique_ptr<IExpressionASTNode> parseListExpression();

        std::unique_ptr<TypedIdenfifier> parseTypedIdentifier();
        std::unique_ptr<FunctionSignature> parseFunctionSignature();

        void advance();

        Token expect(TokenTypeEnum tokenType);

        Token currentToken;
        Token nextToken;
        ITokenStream &tokenStream;
    };
}
#endif

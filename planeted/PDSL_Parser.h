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

        PLAST Parse();

    private:

        std::unique_ptr<IStatementASTNode> parseStatement();

        std::unique_ptr<ImportStatement> parseImportStatement();

        std::unique_ptr<ReturnStatement> parseReturnStatement();

        std::unique_ptr<AssignmentStatement> parseAssignmentStatement();

        std::unique_ptr<ExpressionStatement> parseExpressionStatement();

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

        void advance();

        Token expect(TokenTypeEnum tokenType);

        Token currentToken;
        Token nextToken;
        ITokenStream &tokenStream;
    };
}
#endif

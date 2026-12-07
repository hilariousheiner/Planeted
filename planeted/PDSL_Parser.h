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

        std::unique_ptr<Statement> parseStatement();

        std::unique_ptr<ImportStatement> parseImportStatement();

        std::unique_ptr<ReturnStatement> parseReturnStatement();

        std::unique_ptr<AssignmentStatement> parseAssignmentStatement();

        std::unique_ptr<ExpressionStatement> parseExpressionStatement();

        std::unique_ptr<Expression> parseExpression();

        std::unique_ptr<Expression> parseLogicalOrExpression();

        std::unique_ptr<Expression> parseLogicalAndExpression();

        std::unique_ptr<Expression> parseEqualityExpression();
        std::unique_ptr<Expression> parseOrderExpression();

        std::unique_ptr<Expression> parseSumExpression();

        std::unique_ptr<Expression> parseProductExpression();

        std::unique_ptr<Expression> parseUnaryExpression();

        std::unique_ptr<Expression> parsePrimaryExpression();

        std::unique_ptr<ConstantExpression> parseLiteral();

        std::unique_ptr<CallExpression> parseCallExpression();

        std::unique_ptr<Expression> parseParenthesizedExpression();

        std::unique_ptr<ListExpression> parseListExpression();

        void advance();

        Token expect(TokenTypeEnum tokenType);

        Token currentToken;
        Token nextToken;
        ITokenStream &tokenStream;
    };
}
#endif

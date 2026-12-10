#ifndef PLANETED_PDSL_AST_H
#define PLANETED_PDSL_AST_H

#include "PDSL.h"

#include <memory>

namespace Planeted
{
    struct Statement;

    // Planeted Abstract Syntax Tree:
    class PLAST
    {
    public:

        void Run(PDSL_Runtime &runtime);

        std::vector<std::unique_ptr<Statement>> Statements;
    };

    // Expressions:
    struct IExpressionASTNode
    {
        virtual ~IExpressionASTNode() {}

        virtual Value eval(PDSL_Runtime &runtime) = 0;
    };

    struct ConstantExpression : IExpressionASTNode
    {
        Value value;

        ConstantExpression(Value value);

        Value eval(PDSL_Runtime &runtime) override;
    };

    struct VariableExpression : IExpressionASTNode
    {
        std::string Identifier;

        VariableExpression(std::string identifier);

        Value eval(PDSL_Runtime &runtime) override;
    };

    struct CallExpression : IExpressionASTNode
    {
        CallExpression(std::string name, std::vector<std::unique_ptr<IExpressionASTNode>> args);

        Value eval(PDSL_Runtime &runtime) override;

        std::string name;
        std::vector<std::unique_ptr<IExpressionASTNode>> args;
    };

    struct TupleExpression : IExpressionASTNode
    {
        TupleExpression(std::vector<std::unique_ptr<IExpressionASTNode>> elements);

        Value eval(PDSL_Runtime &runtime) override;

        std::vector<std::unique_ptr<IExpressionASTNode>> elements;
    };

    struct ListExpression : IExpressionASTNode
    {
        ListExpression(std::vector<std::unique_ptr<IExpressionASTNode>> elements);

        Value eval(PDSL_Runtime &runtime) override;

        std::vector<std::unique_ptr<IExpressionASTNode>> elements;
    };

    struct NotExpression : IExpressionASTNode
    {
        NotExpression(std::unique_ptr<IExpressionASTNode> operand);

        Value eval(PDSL_Runtime &runtime) override;

        std::unique_ptr<IExpressionASTNode> operand;
    };
    struct UnaryExpression : IExpressionASTNode
    {
        UnaryExpression(TokenTypeEnum op, std::unique_ptr<IExpressionASTNode> operand);

        Value eval(PDSL_Runtime &runtime) override;

        TokenTypeEnum op;
        std::unique_ptr<IExpressionASTNode> operand;
    };

    struct LogicalBinaryExpression : IExpressionASTNode
    {
        LogicalBinaryExpression(TokenTypeEnum op, std::unique_ptr<IExpressionASTNode> left, std::unique_ptr<IExpressionASTNode> right);

        Value eval(PDSL_Runtime &runtime) override;

        TokenTypeEnum op;
        std::unique_ptr<IExpressionASTNode> left;
        std::unique_ptr<IExpressionASTNode> right;
    };

    struct BinaryExpression : IExpressionASTNode
    {
        BinaryExpression(TokenTypeEnum op, std::unique_ptr<IExpressionASTNode> left, std::unique_ptr<IExpressionASTNode> right);

        Value eval(PDSL_Runtime &runtime) override;

        TokenTypeEnum op;
        std::unique_ptr<IExpressionASTNode> left;
        std::unique_ptr<IExpressionASTNode> right;
    };

    // Statements:
    struct Statement
    {
        virtual ~Statement() {}

        virtual void execute(PDSL_Runtime &runtime) = 0;
    };

    struct AssignmentStatement : Statement
    {
        AssignmentStatement(std::string name, std::unique_ptr<IExpressionASTNode> expression);

        void execute(PDSL_Runtime &runtime) override;

        std::string name;
        std::unique_ptr<IExpressionASTNode> expression;
    };

    struct ImportStatement : Statement
    {
        ImportStatement(std::string path);

        void execute(PDSL_Runtime &runtime) override;

        std::string path;
    };

    struct ReturnStatement : Statement
    {
        ReturnStatement(std::unique_ptr<IExpressionASTNode> expression);

        void execute(PDSL_Runtime &runtime) override;

        std::unique_ptr<IExpressionASTNode> expression;
    };

    struct ExpressionStatement : Statement
    {
        ExpressionStatement(std::unique_ptr<IExpressionASTNode> expression);

        void execute(PDSL_Runtime &runtime) override;

        std::unique_ptr<IExpressionASTNode> expression;
    };
}
#endif // PLANETED_PDSL_AST_H

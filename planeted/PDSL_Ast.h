#ifndef PLANETED_PDSL_AST_H
#define PLANETED_PDSL_AST_H

#include "PDSL_Token.h"
#include "PDSL_Value.h"

#include <memory>

namespace Planeted
{
    class PDSL_Runtime;

    // Planeted Abstract Syntax Tree:

    // Statements:
    class IStatementASTNode
    {
    public:
        virtual ~IStatementASTNode() {}

        virtual void Execute(PDSL_Runtime &runtime) = 0;
    };

    class StatementBlock : public IStatementASTNode
    {
    public:

        void Execute(PDSL_Runtime &runtime) override;

        std::vector<std::unique_ptr<IStatementASTNode>> Statements;
    };

    // Expressions:
    class IExpressionASTNode
    {
    public:

        virtual ~IExpressionASTNode() {}

        virtual Value Eval(PDSL_Runtime &runtime) = 0;
    };

    class ConstantExpression : public IExpressionASTNode
    {
    public:

        ConstantExpression(Value value);
        Value Eval(PDSL_Runtime &runtime) override;

    private:
        Value value;
    };

    class VariableExpression : public IExpressionASTNode
    {
    public:
        VariableExpression(std::string identifier);

        Value Eval(PDSL_Runtime &runtime) override;

    private:
        std::string identifier;
    };

    class CallExpression : public IExpressionASTNode
    {
    public:
        CallExpression(std::string name, std::vector<std::unique_ptr<IExpressionASTNode>> args);

        Value Eval(PDSL_Runtime &runtime) override;

    private:
        std::string name;
        std::vector<std::unique_ptr<IExpressionASTNode>> args;
    };

    class TupleExpression : public IExpressionASTNode
    {
    public:
        TupleExpression(std::vector<std::unique_ptr<IExpressionASTNode>> elements);

        Value Eval(PDSL_Runtime &runtime) override;

    private:
        std::vector<std::unique_ptr<IExpressionASTNode>> elements;
    };

    class ListExpression : public IExpressionASTNode
    {
    public:
        ListExpression(std::vector<std::unique_ptr<IExpressionASTNode>> elements);

        Value Eval(PDSL_Runtime &runtime) override;

    private:
        std::vector<std::unique_ptr<IExpressionASTNode>> elements;
    };

    class NotExpression : public IExpressionASTNode
    {
    public:
        NotExpression(std::unique_ptr<IExpressionASTNode> operand);

        Value Eval(PDSL_Runtime &runtime) override;

    private:
        std::unique_ptr<IExpressionASTNode> operand;
    };

    class UnaryExpression : public IExpressionASTNode
    {
    public:
        UnaryExpression(TokenTypeEnum op, std::unique_ptr<IExpressionASTNode> operand);

        Value Eval(PDSL_Runtime &runtime) override;

    private:
        TokenTypeEnum op;
        std::unique_ptr<IExpressionASTNode> operand;
    };

    class LogicalBinaryExpression : public IExpressionASTNode
    {
    public:
        LogicalBinaryExpression(TokenTypeEnum op, std::unique_ptr<IExpressionASTNode> left, std::unique_ptr<IExpressionASTNode> right);

        Value Eval(PDSL_Runtime &runtime) override;

    private:
        TokenTypeEnum op;
        std::unique_ptr<IExpressionASTNode> left;
        std::unique_ptr<IExpressionASTNode> right;
    };

    class BinaryExpression : public IExpressionASTNode
    {
    public:
        BinaryExpression(TokenTypeEnum op, std::unique_ptr<IExpressionASTNode> left, std::unique_ptr<IExpressionASTNode> right);

        Value Eval(PDSL_Runtime &runtime) override;

    private:
        TokenTypeEnum op;
        std::unique_ptr<IExpressionASTNode> left;
        std::unique_ptr<IExpressionASTNode> right;
    };

    class AssignmentStatement : public IStatementASTNode
    {
    public:
        AssignmentStatement(std::string name, std::unique_ptr<IExpressionASTNode> expression);

        void Execute(PDSL_Runtime &runtime) override;

    private:
        std::string name;
        std::unique_ptr<IExpressionASTNode> expression;
    };

    class ImportStatement : public IStatementASTNode
    {
    public:
        ImportStatement(std::string path);

        void Execute(PDSL_Runtime &runtime) override;

    private:
        std::string path;
    };

    class ReturnStatement : public IStatementASTNode
    {
    public:
        ReturnStatement(std::unique_ptr<IExpressionASTNode> expression);

        void Execute(PDSL_Runtime &runtime) override;

    private:
        std::unique_ptr<IExpressionASTNode> expression;
    };

    class ExpressionStatement : public IStatementASTNode
    {
    public:
        ExpressionStatement(std::unique_ptr<IExpressionASTNode> expression);

        void Execute(PDSL_Runtime &runtime) override;

    private:
        std::unique_ptr<IExpressionASTNode> expression;
    };

    class TypedIdenfifier
    {
    public:
        TypedIdenfifier(std::string name, std::string typeName);

        std::string Name;
        std::string TypeName;
    };

    class VariableDeclarationStatement : public IStatementASTNode
    {
    public:
        VariableDeclarationStatement(std::unique_ptr<TypedIdenfifier> typedIdentifier, std::unique_ptr<IExpressionASTNode> initializerExp);

        void Execute(PDSL_Runtime &runtime) override;
    private:
        std::unique_ptr<TypedIdenfifier> typedIdentifier;
        std::unique_ptr<IExpressionASTNode> initializerExp;
    };

    class FunctionSignature
    {
    public:
        std::vector<std::unique_ptr<TypedIdenfifier>> ParametersList;
    };

    class FuncStatement : public IStatementASTNode
    {
    public:
        FuncStatement(std::string name, std::unique_ptr<FunctionSignature> functionSignature, std::unique_ptr<IStatementASTNode> functionBody);

        void Execute(PDSL_Runtime &runtime) override;

    private:
        std::string name;
        std::unique_ptr<FunctionSignature> functionSignature;
        std::unique_ptr<IStatementASTNode> functionBody;
    };
}
#endif // PLANETED_PDSL_AST_H

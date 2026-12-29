#include "PDSL.h"
#include "PDSL_Ast.h"
#include "PDSL_Utils.h"

namespace Planeted
{
    void StatementBlock::Execute(PDSL_Runtime &runtime)
    {
        for(const std::unique_ptr<IStatementASTNode> &stmt : this->Statements)
        {
            stmt->Execute(runtime);
        }
    }

    // Expressions:

    ConstantExpression::ConstantExpression(Value value)
        : value(value)
    {}

    Value ConstantExpression::Eval(PDSL_Runtime &runtime)
    {
        return value;
    }

    VariableExpression::VariableExpression(std::string identifier)
        : identifier(identifier)
    {}

    Value VariableExpression::Eval(PDSL_Runtime &runtime)
    {
        return runtime.VariablesMod->GetVariableValue(this->identifier);
    }

    CallExpression::CallExpression(std::string name, std::vector<std::unique_ptr<IExpressionASTNode>> args)
        : name(name), args(std::move(args))
    {}

    Value CallExpression::Eval(PDSL_Runtime &runtime)
    {
        std::vector<Value> evaluatedArgs;

        for(const auto &arg : this->args)
        {
            evaluatedArgs.push_back(arg->Eval(runtime));
        }
        return runtime.FunctionsMod->CallFunction(this->name, evaluatedArgs);
    }

    TupleExpression::TupleExpression(std::vector<std::unique_ptr<IExpressionASTNode>> elements)
        : elements(std::move(elements))
    {}

    Value TupleExpression::Eval(PDSL_Runtime &runtime)
    {
        Tuple tupleValue;

        for(const auto &expr : this->elements)
        {
            tupleValue.elements.push_back(expr->Eval(runtime));
        }
        return Value(std::move(tupleValue));
    }

    ListExpression::ListExpression(std::vector<std::unique_ptr<IExpressionASTNode>> elements)
        : elements(std::move(elements))
    {}

    Value ListExpression::Eval(PDSL_Runtime &runtime)
    {
        List listValue;

        for(const auto &expr : this->elements)
        {
            listValue.elements.push_back(expr->Eval(runtime));
        }
        return Value(std::move(listValue));
    }

    NotExpression::NotExpression(std::unique_ptr<IExpressionASTNode> operand)
        : operand(std::move(operand))
    {}

    Value NotExpression::Eval(PDSL_Runtime &runtime)
    {
        Value val = this->operand->Eval(runtime);
        return Value(!runtime.BooleansMod->ToBool(val));
    }

    UnaryExpression::UnaryExpression(TokenTypeEnum op, std::unique_ptr<IExpressionASTNode> operand)
        : op(op), operand(std::move(operand))
    {}

    Value UnaryExpression::Eval(PDSL_Runtime &runtime)
    {
        Value val = this->operand->Eval(runtime);
        return runtime.OperatorsMod->UnaryOperator(op, val);
    }

    LogicalBinaryExpression::LogicalBinaryExpression(TokenTypeEnum op, std::unique_ptr<IExpressionASTNode> left, std::unique_ptr<IExpressionASTNode> right)
        : op(op), left(std::move(left)), right(std::move(right))
    {}

    Value LogicalBinaryExpression::Eval(PDSL_Runtime &runtime)
    {
        Value leftVal = this->left->Eval(runtime);
        bool leftBool = runtime.BooleansMod->ToBool(leftVal);

        if(this->op == TokenTypeEnum::And)
        {
            if(leftBool == false)
            {
                return leftVal;
            }
            return this->right->Eval(runtime);
        }
        if(this->op == TokenTypeEnum::Or)
        {
            if(leftBool == true)
            {
                return leftVal;
            }
            return this->right->Eval(runtime);
        }
        throw std::runtime_error("undefined binary logical operator: " + TokenTypeToString(this->op));
    }

    BinaryExpression::BinaryExpression(TokenTypeEnum op, std::unique_ptr<IExpressionASTNode> left, std::unique_ptr<IExpressionASTNode> right)
        : op(op), left(std::move(left)), right(std::move(right))
    {}

    Value BinaryExpression::Eval(PDSL_Runtime &runtime)
    {
        Value leftVal = this->left->Eval(runtime);
        Value rightVal = this->right->Eval(runtime);

        return runtime.OperatorsMod->BinaryOperator(op, leftVal, rightVal);
    }
    // Statements:

    AssignmentStatement::AssignmentStatement(std::string name, std::unique_ptr<IExpressionASTNode> expression)
        : name(name), expression(std::move(expression))
    {}

    void AssignmentStatement::Execute(PDSL_Runtime &runtime)
    {
        runtime.VariablesMod->SetVariableValue(this->name, this->expression->Eval(runtime));
    }

    ImportStatement::ImportStatement(std::string path)
        : path(path)
    {}

    void ImportStatement::Execute(PDSL_Runtime &runtime)
    {
        PDSL_RunFile(this->path, runtime);
    }

    ReturnStatement::ReturnStatement(std::unique_ptr<IExpressionASTNode> expression)
        : expression(std::move(expression))
    {}

    void ReturnStatement::Execute(PDSL_Runtime &runtime)
    {
        runtime.Result = this->expression->Eval(runtime);
    }

    ExpressionStatement::ExpressionStatement(std::unique_ptr<IExpressionASTNode> expression)
        : expression(std::move(expression))
    {}

    void ExpressionStatement::Execute(PDSL_Runtime &runtime)
    {
        this->expression->Eval(runtime);
    }

    TypedIdenfifier::TypedIdenfifier(std::string name, std::string typeName)
        : Name(name), TypeName(typeName)
    { }

    VariableDeclarationStatement::VariableDeclarationStatement(std::unique_ptr<TypedIdenfifier> typedIdentifier, std::unique_ptr<IExpressionASTNode> initializerExp)
        : typedIdentifier(std::move(typedIdentifier)), initializerExp(std::move(initializerExp))
    {}

    void VariableDeclarationStatement::Execute(PDSL_Runtime &runtime)
    {
        Value initializer = Value::Null();
        if(this->initializerExp != nullptr)
        {
            initializer = this->initializerExp->Eval(runtime);
        }
        runtime.VariablesMod->DeclareVariable(this->typedIdentifier->Name, this->typedIdentifier->TypeName, initializer);
    }

    FuncStatement::FuncStatement(std::string name, std::unique_ptr<FunctionSignature> functionSignature, std::unique_ptr<IStatementASTNode> functionBody)
        : name(name), functionSignature(std::move(functionSignature)), functionBody(std::move(functionBody))
    {}

    void FuncStatement::Execute(PDSL_Runtime &runtime)
    {
        runtime.FunctionsMod->DefineFunction(this->name, std::move(this->functionSignature), std::move(this->functionBody));
    }
}

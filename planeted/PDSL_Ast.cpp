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

    Value ConstantExpression::eval(PDSL_Runtime &runtime)
    {
        return value;
    }

    VariableExpression::VariableExpression(std::string identifier)
        : identifier(identifier)
    {}

    Value VariableExpression::eval(PDSL_Runtime &runtime)
    {
        return runtime.GetVariableValue(this->identifier);
    }

    CallExpression::CallExpression(std::string name, std::vector<std::unique_ptr<IExpressionASTNode>> args)
        : name(name), args(std::move(args))
    {}

    Value CallExpression::eval(PDSL_Runtime &runtime)
    {
        std::vector<Value> evaluatedArgs;

        for(const auto &arg : this->args)
        {
            evaluatedArgs.push_back(arg->eval(runtime));
        }
        return runtime.CallFunction(this->name, evaluatedArgs);
    }

    TupleExpression::TupleExpression(std::vector<std::unique_ptr<IExpressionASTNode>> elements)
        : elements(std::move(elements))
    {}

    Value TupleExpression::eval(PDSL_Runtime &runtime)
    {
        Tuple tupleValue;

        for(const auto &expr : this->elements)
        {
            tupleValue.elements.push_back(expr->eval(runtime));
        }
        return Value(std::move(tupleValue));
    }

    ListExpression::ListExpression(std::vector<std::unique_ptr<IExpressionASTNode>> elements)
        : elements(std::move(elements))
    {}

    Value ListExpression::eval(PDSL_Runtime &runtime)
    {
        List listValue;

        for(const auto &expr : this->elements)
        {
            listValue.elements.push_back(expr->eval(runtime));
        }
        return Value(std::move(listValue));
    }

    NotExpression::NotExpression(std::unique_ptr<IExpressionASTNode> operand)
        : operand(std::move(operand))
    {}

    Value NotExpression::eval(PDSL_Runtime &runtime)
    {
        Value val = this->operand->eval(runtime);
        return Value(!runtime.BooleansMod->ToBool(val));
    }

    UnaryExpression::UnaryExpression(TokenTypeEnum op, std::unique_ptr<IExpressionASTNode> operand)
        : op(op), operand(std::move(operand))
    {}

    Value UnaryExpression::eval(PDSL_Runtime &runtime)
    {
        Value val = this->operand->eval(runtime);
        return runtime.OperatorsMod->UnaryOperator(op, val);
    }

    LogicalBinaryExpression::LogicalBinaryExpression(TokenTypeEnum op, std::unique_ptr<IExpressionASTNode> left, std::unique_ptr<IExpressionASTNode> right)
        : op(op), left(std::move(left)), right(std::move(right))
    {}

    Value LogicalBinaryExpression::eval(PDSL_Runtime &runtime)
    {
        Value leftVal = this->left->eval(runtime);
        bool leftBool = runtime.BooleansMod->ToBool(leftVal);

        if(this->op == TokenTypeEnum::And)
        {
            if(leftBool == false)
            {
                return leftVal;
            }
            return this->right->eval(runtime);
        }
        if(this->op == TokenTypeEnum::Or)
        {
            if(leftBool == true)
            {
                return leftVal;
            }
            return this->right->eval(runtime);
        }
        throw std::runtime_error("undefined binary logical operator: " + TokenTypeToString(this->op));
    }

    BinaryExpression::BinaryExpression(TokenTypeEnum op, std::unique_ptr<IExpressionASTNode> left, std::unique_ptr<IExpressionASTNode> right)
        : op(op), left(std::move(left)), right(std::move(right))
    {}

    Value BinaryExpression::eval(PDSL_Runtime &runtime)
    {
        Value leftVal = this->left->eval(runtime);
        Value rightVal = this->right->eval(runtime);

        return runtime.OperatorsMod->BinaryOperator(op, leftVal, rightVal);
    }
    // Statements:

    AssignmentStatement::AssignmentStatement(std::string name, std::unique_ptr<IExpressionASTNode> expression)
        : name(name), expression(std::move(expression))
    {}

    void AssignmentStatement::Execute(PDSL_Runtime &runtime)
    {
        runtime.SetVariableValue(this->name, this->expression->eval(runtime));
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
        runtime.Result = this->expression->eval(runtime);
    }

    ExpressionStatement::ExpressionStatement(std::unique_ptr<IExpressionASTNode> expression)
        : expression(std::move(expression))
    {}

    void ExpressionStatement::Execute(PDSL_Runtime &runtime)
    {
        this->expression->eval(runtime);
    }

    FuncStatement::FuncStatement(std::string name, std::unique_ptr<IStatementASTNode> functionBody)
        : name(name), functionBody(std::move(functionBody))
    {}

    void FuncStatement::Execute(PDSL_Runtime &runtime)
    {
        runtime.DefineFunction(this->name, std::move(this->functionBody));
    }
}

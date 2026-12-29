#include "OperatorsModule.h"

#include "PDSL.h"
#include "PDSL_Utils.h"
#include "PLNames.h"
#include "PLTypeUtils.h"

namespace Planeted
{
    OperatorsModule::OperatorsModule(PDSL_Runtime &runtime)
        : APLModule(runtime)
    { }

    static std::string getUnaryOperatorName(TokenTypeEnum op)
    {
        switch(op)
        {
        case TokenTypeEnum::Minus:
            return PLNames::FunctionNeg;
            break;
        default:
            throw std::runtime_error("unknown unary operator");
            break;
        }
    }
    Value OperatorsModule::UnaryOperator(TokenTypeEnum op, const Value &operand)
    {
        std::string name = getUnaryOperatorName(op);

        std::vector<Value> args { operand };
        return this->runtime.FunctionsMod->CallFunction(name, args);
    }

    static std::string getBinaryOperatorName(TokenTypeEnum op)
    {
        switch(op)
        {
        case TokenTypeEnum::Star:
            return PLNames::FunctionMul;
        case TokenTypeEnum::Plus:
            return PLNames::FunctionAdd;
            break;
        case TokenTypeEnum::EqualEqual:
            return PLNames::FunctionEq;
            break;
        case TokenTypeEnum::BangEqual:
            return PLNames::FunctionNe;
            break;
        case TokenTypeEnum::Greater:
            return PLNames::FunctionGt;
            break;
        case TokenTypeEnum::Less:
            return PLNames::FunctionLt;
            break;
        case TokenTypeEnum::GreaterEqual:
            return PLNames::FunctionGe;
            break;
        case TokenTypeEnum::LessEqual:
            return PLNames::FunctionLe;
            break;
        default:
            throw std::runtime_error("unknown binary operator");
            break;
        }
    }
    Value OperatorsModule::BinaryOperator(TokenTypeEnum op, const Value &left, const Value &right)
    {
        Value result;
        std::string name = getBinaryOperatorName(op);
        std::vector<Value> args { left, right };

        if(this->runtime.FunctionsMod->TryCallFunction(name, args, result) == false)
        {
            // try fallbacks in case no fitting overload was found
            if(name == PLNames::FunctionNe)
            {
                result = this->fallbackNe(args);
            }
            else if(name == PLNames::FunctionGe)
            {
                result = this->fallbackGe(args);
            }
            else if(name == PLNames::FunctionLe)
            {
                result = this->fallbackLe(args);
            }
            else
            {
                throw std::runtime_error("Unknown function: " + name +
                "(" + PLTypeUtils::TypeInfoListToString(PLTypeUtils::ResolveTypes(this->runtime, args))+")");
            }
        }
        return result;
    }

    Value OperatorsModule::fallbackNe(std::vector<Value> args)
    {
        bool eq;
        if(PLUtils::TryAsBool(this->runtime.FunctionsMod->CallFunction(PLNames::FunctionEq, args), eq) == false)
        {
            throw std::runtime_error("result of == must be a bool");
        }
        return Value(!eq);
    }

    Value OperatorsModule::fallbackGe(std::vector<Value> args)
    {
        bool eq;
        if(PLUtils::TryAsBool(this->runtime.FunctionsMod->CallFunction(PLNames::FunctionEq, args), eq) == false)
        {
            throw std::runtime_error("result of == must be a bool");
        }

        bool gt;
        if(PLUtils::TryAsBool(this->runtime.FunctionsMod->CallFunction(PLNames::FunctionGt, args), gt) == false)
        {
            throw std::runtime_error("result of > must be a bool");
        }

        return Value(eq || gt);
    }

    Value OperatorsModule::fallbackLe(std::vector<Value> args)
    {
        bool eq;
        if(PLUtils::TryAsBool(this->runtime.FunctionsMod->CallFunction(PLNames::FunctionEq, args), eq) == false)
        {
            throw std::runtime_error("result of == must be a bool");
        }

        bool lt;
        if(PLUtils::TryAsBool(this->runtime.FunctionsMod->CallFunction(PLNames::FunctionLt, args), lt) == false)
        {
            throw std::runtime_error("result of < must be a bool");
        }

        return Value(eq || lt);
    }
}


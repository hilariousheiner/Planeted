#include "OperatorsModule.h"

#include "PDSL.h"
#include "PDSL_Utils.h"
#include "PLNames.h"
#include "PLTypeUtils.h"

namespace Planeted
{
    OperatorsModule::OperatorsModule(PDSL_Runtime &runtime)
        : runtime(runtime)
    { }

    static std::string getUnaryOperatorName(TokenTypeEnum op)
    {
        switch(op)
        {
        case TokenTypeEnum::Minus:
            return PLNames::NEGATE;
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
        return this->runtime.CallFunction(name, args);
    }

    static std::string getBinaryOperatorName(TokenTypeEnum op)
    {
        switch(op)
        {
        case TokenTypeEnum::Star:
            return PLNames::MULTIPLY;
        case TokenTypeEnum::Plus:
            return PLNames::ADD;
            break;
        case TokenTypeEnum::EqualEqual:
            return PLNames::EQUAL;
            break;
        case TokenTypeEnum::BangEqual:
            return PLNames::NOTEQUAL;
            break;
        case TokenTypeEnum::Greater:
            return PLNames::GREATER;
            break;
        case TokenTypeEnum::Less:
            return PLNames::LESS;
            break;
        case TokenTypeEnum::GreaterEqual:
            return PLNames::GREATEROREQUAL;
            break;
        case TokenTypeEnum::LessEqual:
            return PLNames::LESSOREQUAL;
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

        if(this->runtime.TryCallFunction(name, args, result) == false)
        {
            // try fallbacks in case no fitting overload was found
            if(name == PLNames::NOTEQUAL)
            {
                result = this->fallbackNe(args);
            }
            else if(name == PLNames::GREATEROREQUAL)
            {
                result = this->fallbackGe(args);
            }
            else if(name == PLNames::LESSOREQUAL)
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
        if(TryAsBool(this->runtime.CallFunction(PLNames::EQUAL, args), eq) == false)
        {
            throw std::runtime_error("result of == must be a bool");
        }
        return Value(!eq);
    }

    Value OperatorsModule::fallbackGe(std::vector<Value> args)
    {
        bool eq;
        if(TryAsBool(this->runtime.CallFunction(PLNames::EQUAL, args), eq) == false)
        {
            throw std::runtime_error("result of == must be a bool");
        }

        bool gt;
        if(TryAsBool(this->runtime.CallFunction(PLNames::GREATER, args), gt) == false)
        {
            throw std::runtime_error("result of > must be a bool");
        }

        return Value(eq || gt);
    }

    Value OperatorsModule::fallbackLe(std::vector<Value> args)
    {
        bool eq;
        if(TryAsBool(this->runtime.CallFunction(PLNames::EQUAL, args), eq) == false)
        {
            throw std::runtime_error("result of == must be a bool");
        }

        bool lt;
        if(TryAsBool(this->runtime.CallFunction(PLNames::LESS, args), lt) == false)
        {
            throw std::runtime_error("result of < must be a bool");
        }

        return Value(eq || lt);
    }
}


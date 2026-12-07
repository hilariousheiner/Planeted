#include "OperatorsModule.h"

#include "PDSL.h"
#include "PDSL_Utils.h"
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
            return OperatorsModule::NEGATE;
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
            return OperatorsModule::MULTIPLY;
        case TokenTypeEnum::Plus:
            return OperatorsModule::ADD;
            break;
        case TokenTypeEnum::EqualEqual:
            return OperatorsModule::EQUAL;
            break;
        case TokenTypeEnum::BangEqual:
            return OperatorsModule::NOTEQUAL;
            break;
        case TokenTypeEnum::Greater:
            return OperatorsModule::GREATER;
            break;
        case TokenTypeEnum::Less:
            return OperatorsModule::LESS;
            break;
        case TokenTypeEnum::GreaterEqual:
            return OperatorsModule::GREATEROREQUAL;
            break;
        case TokenTypeEnum::LessEqual:
            return OperatorsModule::LESSOREQUAL;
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
            if(name == OperatorsModule::NOTEQUAL)
            {
                result = this->fallbackNe(args);
            }
            else if(name == OperatorsModule::GREATEROREQUAL)
            {
                result = this->fallbackGe(args);
            }
            else if(name == OperatorsModule::LESSOREQUAL)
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
        if(TryAsBool(this->runtime.CallFunction(OperatorsModule::EQUAL, args), eq) == false)
        {
            throw std::runtime_error("result of == must be a bool");
        }
        return Value(!eq);
    }

    Value OperatorsModule::fallbackGe(std::vector<Value> args)
    {
        bool eq;
        if(TryAsBool(this->runtime.CallFunction(OperatorsModule::EQUAL, args), eq) == false)
        {
            throw std::runtime_error("result of == must be a bool");
        }

        bool gt;
        if(TryAsBool(this->runtime.CallFunction(OperatorsModule::GREATER, args), gt) == false)
        {
            throw std::runtime_error("result of > must be a bool");
        }

        return Value(eq || gt);
    }

    Value OperatorsModule::fallbackLe(std::vector<Value> args)
    {
        bool eq;
        if(TryAsBool(this->runtime.CallFunction(OperatorsModule::EQUAL, args), eq) == false)
        {
            throw std::runtime_error("result of == must be a bool");
        }

        bool lt;
        if(TryAsBool(this->runtime.CallFunction(OperatorsModule::LESS, args), lt) == false)
        {
            throw std::runtime_error("result of < must be a bool");
        }

        return Value(eq || lt);
    }
}


#include "BooleansModule.h"

#include "PDSL.h"
#include "PDSL_Utils.h"
#include "PLNames.h"

namespace Planeted
{
    static Value builtin_toBool(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        return Value(GetBoolArg(args, 0, PLNames::ConstructorBool));
    }

    static Value builtin_eqBools(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        int lhs = GetBoolArg(args, 0, PLNames::FunctionEq);
        int rhs = GetBoolArg(args, 1, PLNames::FunctionEq);

        return Value(lhs == rhs);
    }

    BooleansModule::BooleansModule(PDSL_Runtime &runtime)
        : runtime(runtime)
    {
        this->booleanTypeInfo = runtime.DefineType("Boolean", ValueTypeEnum::Bool, nullptr);

        runtime.DefineFunction(PLNames::ConstructorBool, {this->booleanTypeInfo}, builtin_toBool);
        runtime.DefineFunction(PLNames::FunctionEq, {this->booleanTypeInfo, this->booleanTypeInfo}, builtin_eqBools);
    }

    PLTypeInfo *BooleansModule::GetBooleanTypeInfo() const
    {
        return this->booleanTypeInfo;
    }

    bool BooleansModule::ToBool(const Value &operand)
    {
        bool result;
        if(TryAsBool(operand, result))
        {
            return result;
        }

        Value boolVal = this->runtime.CallFunction(PLNames::ConstructorBool, {operand});

        if(!TryAsBool(boolVal, result))
        {
            throw std::runtime_error(std::string(PLNames::ConstructorBool) + " must return a bool.");
        }
        return result;
    }
}

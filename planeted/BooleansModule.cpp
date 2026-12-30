#include "BooleansModule.h"

#include "PDSL.h"
#include "PDSL_Utils.h"
#include "PLNames.h"

namespace Planeted
{
    static Value builtin_bool(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        return Value(false);
    }
    static Value builtin_copyBool(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        return Value(PLUtils::GetBoolArg(args, 0, PLNames::ConstructorBool));
    }

    static Value builtin_eqBools(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        int lhs = PLUtils::GetBoolArg(args, 0, PLNames::FunctionEq);
        int rhs = PLUtils::GetBoolArg(args, 1, PLNames::FunctionEq);

        return Value(lhs == rhs);
    }

    BooleansModule::BooleansModule(PDSL_Runtime &runtime)
        : APLModule(runtime)
    {
        this->booleanTypeInfo = this->runtime.TypesMod->DefineType(PLNames::TypeBool, ValueTypeEnum::Bool, nullptr);

        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorBool, {}, builtin_bool);
        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorBool, {this->booleanTypeInfo}, builtin_copyBool);
        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionEq, {this->booleanTypeInfo, this->booleanTypeInfo}, builtin_eqBools);
    }

    PLTypeInfo *BooleansModule::GetBooleanTypeInfo() const
    {
        return this->booleanTypeInfo;
    }

    bool BooleansModule::ToBool(const Value &operand)
    {
        bool result;
        if(PLUtils::TryAsBool(operand, result))
        {
            return result;
        }

        Value boolVal = this->runtime.FunctionsMod->CallFunction(PLNames::ConstructorBool, {operand});

        if(!PLUtils::TryAsBool(boolVal, result))
        {
            throw std::runtime_error(std::string(PLNames::ConstructorBool) + " must return a bool.");
        }
        return result;
    }
}

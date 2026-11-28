#include "BooleansModule.h"

#include "PDSL.h"
#include "PDSL_Utils.h"

namespace Planeted
{
    static Value builtin_toBool(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        return Value(GetBoolArg(args, 0, BooleansModule::ToBoolFunctionName));
    }

    BooleansModule::BooleansModule(PDSL_Runtime &runtime)
        : runtime(runtime)
    {
        this->booleanTypeInfo = runtime.DefineType("Boolean", ValueTypeEnum::Bool, nullptr);

        runtime.DefineFunction(BooleansModule::ToBoolFunctionName, {this->booleanTypeInfo}, builtin_toBool);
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

        Value boolVal = this->runtime.CallFunction(BooleansModule::ToBoolFunctionName, {operand});

        if(!TryAsBool(boolVal, result))
        {
            throw std::runtime_error(BooleansModule::ToBoolFunctionName + " must return a bool.");
        }
        return result;
    }
}

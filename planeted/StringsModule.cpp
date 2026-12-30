#include "StringsModule.h"

#include "PDSL.h"
#include "PDSL_Utils.h"
#include "PLNames.h"

namespace Planeted
{
    static Value builtin_addStrings(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        std::string leftOp = PLUtils::GetStringArg(args, 0, PLNames::FunctionAdd);
        std::string rightOp = PLUtils::GetStringArg(args, 1, PLNames::FunctionAdd);

        return Value(leftOp + rightOp);
    }

    static Value intrinsic_toString(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        if(args.size() == 0)
        {
            return Value(std::string());
        }
        PLUtils::ExpectArgsCount(args, 1, PLNames::ConstructorString);
        return Value(args[0].ToString());
    }

    static Value builtin_stringToBool(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        std::string op = PLUtils::GetStringArg(args, 0, PLNames::ConstructorBool);

        return Value(op.length() != 0);
    }

    StringsModule::StringsModule(PDSL_Runtime &runtime)
        : APLModule(runtime)
    {
        this->stringTypeInfo = this->runtime.TypesMod->DefineType(PLNames::TypeString, ValueTypeEnum::String, nullptr);

        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionAdd, {this->stringTypeInfo, this->stringTypeInfo}, builtin_addStrings);
        this->runtime.FunctionsMod->DefineIntrinsicFunction(PLNames::ConstructorString, intrinsic_toString);

        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorBool, {this->stringTypeInfo}, builtin_stringToBool);
    }

    PLTypeInfo *StringsModule::GetStringTypeInfo() const
    {
        return this->stringTypeInfo;
    }
}

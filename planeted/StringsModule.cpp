#include "StringsModule.h"

#include "PDSL.h"
#include "PDSL_Utils.h"

namespace Planeted
{
    static Value builtin_addStrings(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        std::string leftOp = GetStringArg(args, 0, OperatorsModule::ADD);
        std::string rightOp = GetStringArg(args, 1, OperatorsModule::ADD);

        return Value(leftOp + rightOp);
    }

    static Value intrinsic_toString(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        ExpectArgsCount(args, 1, "toString");
        return Value(args[0].ToString());
    }

    StringsModule::StringsModule(PDSL_Runtime &runtime)
    {
        this->stringTypeInfo = runtime.DefineType("String", ValueTypeEnum::String, nullptr);

        runtime.DefineFunction(OperatorsModule::ADD, {this->stringTypeInfo, this->stringTypeInfo}, builtin_addStrings);
        runtime.DefineIntrinsicFunction("str", intrinsic_toString);
    }

    PLTypeInfo *StringsModule::GetStringTypeInfo() const
    {
        return this->stringTypeInfo;
    }
}

#include "IntsModule.h"

#include "PDSL.h"
#include "PDSL_Utils.h"

namespace Planeted
{
    static Value builtin_negateInt(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        int operand = GetIntArg(args, 0, OperatorsModule::NEGATE);

        return Value(-operand);
    }
    static Value builtin_addInts(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        int leftOp = GetIntArg(args, 0, OperatorsModule::ADD);
        int rightOp = GetIntArg(args, 1, OperatorsModule::ADD);

        return Value(leftOp + rightOp);
    }
    static Value builtin_mulInts(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        int leftOp = GetIntArg(args, 0, OperatorsModule::MULTIPLY);
        int rightOp = GetIntArg(args, 1, OperatorsModule::MULTIPLY);

        return Value(leftOp * rightOp);
    }

    IntsModule::IntsModule(PDSL_Runtime &runtime)
    {
        this->integerTypeInfo = runtime.DefineType("Integer", ValueTypeEnum::Int, nullptr);

        runtime.DefineFunction(OperatorsModule::NEGATE, {this->integerTypeInfo}, builtin_negateInt);
        runtime.DefineFunction(OperatorsModule::ADD, {this->integerTypeInfo, this->integerTypeInfo}, builtin_addInts);
        runtime.DefineFunction(OperatorsModule::MULTIPLY, {this->integerTypeInfo, this->integerTypeInfo}, builtin_mulInts);
    }

    PLTypeInfo *IntsModule::GetIntegerTypeInfo() const
    {
        return this->integerTypeInfo;
    }
}

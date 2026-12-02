#include "FloatsModule.h"

#include "PDSL.h"
#include "PDSL_Utils.h"

namespace Planeted
{
    static Value builtin_negateFloat(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        float operand = GetFloatArg(args, 0, OperatorsModule::NEGATE);

        return Value(-operand);
    }
    static Value builtin_addFloats(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        float leftOp = GetFloatArg(args, 0, OperatorsModule::ADD);
        float rightOp = GetFloatArg(args, 1, OperatorsModule::ADD);

        return Value(leftOp + rightOp);
    }
    static Value builtin_mulFloats(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        float leftOp = GetFloatArg(args, 0, OperatorsModule::MULTIPLY);
        float rightOp = GetFloatArg(args, 1, OperatorsModule::MULTIPLY);

        return Value(leftOp * rightOp);
    }

    static Value builtin_floatToBool(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        float op = GetFloatArg(args, 0, BooleansModule::ToBoolFunctionName);

        return Value(op != 0.0);
    }

    FloatsModule::FloatsModule(PDSL_Runtime &runtime)
    {
        this->floatTypeInfo = runtime.DefineType("float", ValueTypeEnum::Bool, nullptr);

        runtime.DefineFunction(OperatorsModule::NEGATE, {this->floatTypeInfo}, builtin_negateFloat);
        runtime.DefineFunction(OperatorsModule::ADD, {this->floatTypeInfo, this->floatTypeInfo}, builtin_addFloats);
        runtime.DefineFunction(OperatorsModule::MULTIPLY, {this->floatTypeInfo, this->floatTypeInfo}, builtin_mulFloats);

        runtime.DefineFunction(BooleansModule::ToBoolFunctionName, {this->floatTypeInfo}, builtin_floatToBool);
    }

    PLTypeInfo *FloatsModule::GetFloatTypeInfo() const
    {
        return this->floatTypeInfo;
    }
}

#include "FloatsModule.h"

#include "PDSL.h"
#include "PDSL_Utils.h"
#include "PLNames.h"

namespace Planeted
{
    static Value builtin_negateFloat(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        float operand = GetFloatArg(args, 0, PLNames::NEGATE);

        return Value(-operand);
    }
    static Value builtin_addFloats(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        float leftOp = GetFloatArg(args, 0, PLNames::ADD);
        float rightOp = GetFloatArg(args, 1, PLNames::ADD);

        return Value(leftOp + rightOp);
    }
    static Value builtin_mulFloats(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        float leftOp = GetFloatArg(args, 0, PLNames::MULTIPLY);
        float rightOp = GetFloatArg(args, 1, PLNames::MULTIPLY);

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

        runtime.DefineFunction(PLNames::NEGATE, {this->floatTypeInfo}, builtin_negateFloat);
        runtime.DefineFunction(PLNames::ADD, {this->floatTypeInfo, this->floatTypeInfo}, builtin_addFloats);
        runtime.DefineFunction(PLNames::MULTIPLY, {this->floatTypeInfo, this->floatTypeInfo}, builtin_mulFloats);

        runtime.DefineFunction(BooleansModule::ToBoolFunctionName, {this->floatTypeInfo}, builtin_floatToBool);
    }

    PLTypeInfo *FloatsModule::GetFloatTypeInfo() const
    {
        return this->floatTypeInfo;
    }
}

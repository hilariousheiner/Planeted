#include "FloatsModule.h"

#include "PDSL.h"
#include "PDSL_Utils.h"
#include "PLNames.h"

namespace Planeted
{
    static Value builtin_float(PDSL_Runtime& runtime, const std::vector<Value>& args)
    {
        return Value(0.0f);
    }
    static Value builtin_negFloat(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        float operand = PLUtils::GetFloatArg(args, 0, PLNames::FunctionNeg);

        return Value(-operand);
    }
    static Value builtin_addFloats(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        float leftOp = PLUtils::GetFloatArg(args, 0, PLNames::FunctionAdd);
        float rightOp = PLUtils::GetFloatArg(args, 1, PLNames::FunctionAdd);

        return Value(leftOp + rightOp);
    }
    static Value builtin_mulFloats(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        float leftOp = PLUtils::GetFloatArg(args, 0, PLNames::FunctionMul);
        float rightOp = PLUtils::GetFloatArg(args, 1, PLNames::FunctionMul);

        return Value(leftOp * rightOp);
    }

    static Value builtin_boolFromFloat(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        float op = PLUtils::GetFloatArg(args, 0, PLNames::ConstructorBool);

        return Value(op != 0.0);
    }

    FloatsModule::FloatsModule(PDSL_Runtime &runtime)
        : APLModule(runtime)
    {
        this->floatTypeInfo = this->runtime.TypesMod->DefineType(PLNames::TypeFloat, ValueTypeEnum::Bool, nullptr);

        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorFloat, {}, builtin_float);

        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionNeg, {this->floatTypeInfo}, builtin_negFloat);
        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionAdd, {this->floatTypeInfo, this->floatTypeInfo}, builtin_addFloats);
        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionMul, {this->floatTypeInfo, this->floatTypeInfo}, builtin_mulFloats);

        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorBool, {this->floatTypeInfo}, builtin_boolFromFloat);
    }

    PLTypeInfo *FloatsModule::GetFloatTypeInfo() const
    {
        return this->floatTypeInfo;
    }
}

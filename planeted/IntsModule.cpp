#include "IntsModule.h"

#include "PDSL.h"
#include "PDSL_Utils.h"
#include "PLNames.h"

namespace Planeted
{
    static Value builtin_int(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        return Value(0);
    }
    static Value builtin_negInt(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        int operand = PLUtils::GetIntArg(args, 0, PLNames::FunctionNeg);

        return Value(-operand);
    }
    static Value builtin_addInts(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        int leftOp = PLUtils::GetIntArg(args, 0, PLNames::FunctionAdd);
        int rightOp = PLUtils::GetIntArg(args, 1, PLNames::FunctionAdd);

        return Value(leftOp + rightOp);
    }
    static Value builtin_mulInts(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        int leftOp = PLUtils::GetIntArg(args, 0, PLNames::FunctionMul);
        int rightOp = PLUtils::GetIntArg(args, 1, PLNames::FunctionMul);

        return Value(leftOp * rightOp);
    }

    static Value builtin_boolFromInt(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        int op = PLUtils::GetIntArg(args, 0, PLNames::ConstructorBool);

        return Value(op != 0);
    }

    static Value builtin_eqInts(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        int lhs = PLUtils::GetIntArg(args, 0, PLNames::FunctionEq);
        int rhs = PLUtils::GetIntArg(args, 1, PLNames::FunctionEq);

        return Value(lhs == rhs);
    }

    static Value builtin_gtInts(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        int lhs = PLUtils::GetIntArg(args, 0, PLNames::FunctionGt);
        int rhs = PLUtils::GetIntArg(args, 1, PLNames::FunctionGt);

        return Value(lhs > rhs);
    }
    static Value builtin_ltInts(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        int lhs = PLUtils::GetIntArg(args, 0, PLNames::FunctionLt);
        int rhs = PLUtils::GetIntArg(args, 1, PLNames::FunctionLt);

        return Value(lhs < rhs);
    }

    IntsModule::IntsModule(PDSL_Runtime &runtime)
        : APLModule(runtime)
    {
        this->integerTypeInfo = this->runtime.TypesMod->DefineType(PLNames::TypeInt, ValueTypeEnum::Int, nullptr);

        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorInt, {}, builtin_int);

        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionNeg, {this->integerTypeInfo}, builtin_negInt);
        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionAdd, {this->integerTypeInfo, this->integerTypeInfo}, builtin_addInts);
        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionMul, {this->integerTypeInfo, this->integerTypeInfo}, builtin_mulInts);

        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionEq, {this->integerTypeInfo, this->integerTypeInfo}, builtin_eqInts);
        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionGt, {this->integerTypeInfo, this->integerTypeInfo}, builtin_gtInts);
        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionLt, {this->integerTypeInfo, this->integerTypeInfo}, builtin_ltInts);

        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorBool, {this->integerTypeInfo}, builtin_boolFromInt);
    }

    PLTypeInfo *IntsModule::GetIntegerTypeInfo() const
    {
        return this->integerTypeInfo;
    }
}

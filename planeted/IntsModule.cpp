#include "IntsModule.h"

#include "PDSL.h"
#include "PDSL_Utils.h"
#include "PLNames.h"

namespace Planeted
{
    static Value builtin_negateInt(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        int operand = GetIntArg(args, 0, PLNames::NEGATE);

        return Value(-operand);
    }
    static Value builtin_addInts(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        int leftOp = GetIntArg(args, 0, PLNames::ADD);
        int rightOp = GetIntArg(args, 1, PLNames::ADD);

        return Value(leftOp + rightOp);
    }
    static Value builtin_mulInts(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        int leftOp = GetIntArg(args, 0, PLNames::MULTIPLY);
        int rightOp = GetIntArg(args, 1, PLNames::MULTIPLY);

        return Value(leftOp * rightOp);
    }

    static Value builtin_intToBool(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        int op = GetIntArg(args, 0, BooleansModule::ToBoolFunctionName);

        return Value(op != 0);
    }

    static Value builtin_eqInts(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        int lhs = GetIntArg(args, 0, PLNames::EQUAL);
        int rhs = GetIntArg(args, 1, PLNames::EQUAL);

        return Value(lhs == rhs);
    }

    static Value builtin_gtInts(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        int lhs = GetIntArg(args, 0, PLNames::GREATER);
        int rhs = GetIntArg(args, 1, PLNames::GREATER);

        return Value(lhs > rhs);
    }
    static Value builtin_ltInts(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        int lhs = GetIntArg(args, 0, PLNames::LESS);
        int rhs = GetIntArg(args, 1, PLNames::LESS);

        return Value(lhs < rhs);
    }

    IntsModule::IntsModule(PDSL_Runtime &runtime)
    {
        this->integerTypeInfo = runtime.DefineType("Integer", ValueTypeEnum::Int, nullptr);

        runtime.DefineFunction(PLNames::NEGATE, {this->integerTypeInfo}, builtin_negateInt);
        runtime.DefineFunction(PLNames::ADD, {this->integerTypeInfo, this->integerTypeInfo}, builtin_addInts);
        runtime.DefineFunction(PLNames::MULTIPLY, {this->integerTypeInfo, this->integerTypeInfo}, builtin_mulInts);

        runtime.DefineFunction(PLNames::EQUAL, {this->integerTypeInfo, this->integerTypeInfo}, builtin_eqInts);
        runtime.DefineFunction(PLNames::GREATER, {this->integerTypeInfo, this->integerTypeInfo}, builtin_gtInts);
        runtime.DefineFunction(PLNames::LESS, {this->integerTypeInfo, this->integerTypeInfo}, builtin_ltInts);

        runtime.DefineFunction(BooleansModule::ToBoolFunctionName, {this->integerTypeInfo}, builtin_intToBool);
    }

    PLTypeInfo *IntsModule::GetIntegerTypeInfo() const
    {
        return this->integerTypeInfo;
    }
}

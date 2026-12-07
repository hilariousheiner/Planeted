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

    static Value builtin_intToBool(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        int op = GetIntArg(args, 0, BooleansModule::ToBoolFunctionName);

        return Value(op != 0);
    }

    static Value builtin_eqInts(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        int lhs = GetIntArg(args, 0, OperatorsModule::EQUAL);
        int rhs = GetIntArg(args, 1, OperatorsModule::EQUAL);

        return Value(lhs == rhs);
    }

    static Value builtin_neInts(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        int lhs = GetIntArg(args, 0, OperatorsModule::NOTEQUAL);
        int rhs = GetIntArg(args, 1, OperatorsModule::NOTEQUAL);

        return Value(lhs != rhs);
    }

    static Value builtin_gtInts(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        int lhs = GetIntArg(args, 0, OperatorsModule::GREATER);
        int rhs = GetIntArg(args, 1, OperatorsModule::GREATER);

        return Value(lhs > rhs);
    }
    static Value builtin_ltInts(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        int lhs = GetIntArg(args, 0, OperatorsModule::LESS);
        int rhs = GetIntArg(args, 1, OperatorsModule::LESS);

        return Value(lhs < rhs);
    }

    static Value builtin_geInts(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        int lhs = GetIntArg(args, 0, OperatorsModule::GREATEROREQUAL);
        int rhs = GetIntArg(args, 1, OperatorsModule::GREATEROREQUAL);

        return Value(lhs >= rhs);
    }

    static Value builtin_leInts(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        int lhs = GetIntArg(args, 0, OperatorsModule::LESSOREQUAL);
        int rhs = GetIntArg(args, 1, OperatorsModule::LESSOREQUAL);

        return Value(lhs <= rhs);
    }

    IntsModule::IntsModule(PDSL_Runtime &runtime)
    {
        this->integerTypeInfo = runtime.DefineType("Integer", ValueTypeEnum::Int, nullptr);

        runtime.DefineFunction(OperatorsModule::NEGATE, {this->integerTypeInfo}, builtin_negateInt);
        runtime.DefineFunction(OperatorsModule::ADD, {this->integerTypeInfo, this->integerTypeInfo}, builtin_addInts);
        runtime.DefineFunction(OperatorsModule::MULTIPLY, {this->integerTypeInfo, this->integerTypeInfo}, builtin_mulInts);

        runtime.DefineFunction(OperatorsModule::EQUAL, {this->integerTypeInfo, this->integerTypeInfo}, builtin_eqInts);
        runtime.DefineFunction(OperatorsModule::NOTEQUAL, {this->integerTypeInfo, this->integerTypeInfo}, builtin_neInts);
        runtime.DefineFunction(OperatorsModule::GREATER, {this->integerTypeInfo, this->integerTypeInfo}, builtin_gtInts);
        runtime.DefineFunction(OperatorsModule::LESS, {this->integerTypeInfo, this->integerTypeInfo}, builtin_ltInts);
        runtime.DefineFunction(OperatorsModule::GREATEROREQUAL, {this->integerTypeInfo, this->integerTypeInfo}, builtin_geInts);
        runtime.DefineFunction(OperatorsModule::LESSOREQUAL, {this->integerTypeInfo, this->integerTypeInfo}, builtin_leInts);

        runtime.DefineFunction(BooleansModule::ToBoolFunctionName, {this->integerTypeInfo}, builtin_intToBool);
    }

    PLTypeInfo *IntsModule::GetIntegerTypeInfo() const
    {
        return this->integerTypeInfo;
    }
}

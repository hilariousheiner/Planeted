#ifndef PLANETED_OPERATORSMODULE_H
#define PLANETED_OPERATORSMODULE_H

#include "PDSL_Token.h"
#include "PDSL_Value.h"

namespace Planeted
{
    struct PDSL_Runtime;

    class OperatorsModule
    {
    public:
        OperatorsModule(PDSL_Runtime &runtime);

        Value UnaryOperator(TokenTypeEnum op, const Value &operand);
        Value BinaryOperator(TokenTypeEnum op, const Value &left, const Value &right);

        inline static const std::string ADD = "add";
        inline static const std::string SUBTRACT = "sub";
        inline static const std::string MULTIPLY = "mul";
        inline static const std::string DIVIDE = "div";
        inline static const std::string NEGATE = "neg";

        inline static const std::string EQUAL = "eq";
        inline static const std::string NOTEQUAL = "ne";
        inline static const std::string GREATER = "gt";
        inline static const std::string LESS = "lt";
        inline static const std::string GREATEROREQUAL = "ge";
        inline static const std::string LESSOREQUAL = "le";

    private:
        Value fallbackNe(std::vector<Value> args);
        Value fallbackGe(std::vector<Value> args);
        Value fallbackLe(std::vector<Value> args);

        PDSL_Runtime &runtime;
    };
}
#endif // PLANETED_OPERATORSMODULE_H

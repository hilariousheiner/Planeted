#ifndef PLANETED_OPERATORSMODULE_H
#define PLANETED_OPERATORSMODULE_H

#include "APLModule.h"
#include "PDSL_Token.h"
#include "PDSL_Value.h"

namespace Planeted
{
    class PDSL_Runtime;

    class OperatorsModule : public APLModule
    {
    public:
        OperatorsModule(PDSL_Runtime &runtime);

        Value UnaryOperator(TokenTypeEnum op, const Value &operand);
        Value BinaryOperator(TokenTypeEnum op, const Value &left, const Value &right);

    private:
        Value fallbackNe(std::vector<Value> args);
        Value fallbackGe(std::vector<Value> args);
        Value fallbackLe(std::vector<Value> args);
    };
}
#endif // PLANETED_OPERATORSMODULE_H

#ifndef PLANETED_BOOLEANSMODULE_H
#define PLANETED_BOOLEANSMODULE_H

#include "PLTypeInfo.h"
#include "PDSL_Value.h"

namespace Planeted
{
    struct PDSL_Runtime;

    class BooleansModule
    {
    public:
        BooleansModule(PDSL_Runtime &runtime);

        PLTypeInfo *GetBooleanTypeInfo() const;

        bool ToBool(const Value &operand);

        inline static const std::string ToBoolFunctionName = "toBool";

    private:
        PDSL_Runtime &runtime;

        PLTypeInfo *booleanTypeInfo;
    };
}
#endif // PLANETED_BOOLEANSMODULE_H

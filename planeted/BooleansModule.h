#ifndef PLANETED_BOOLEANSMODULE_H
#define PLANETED_BOOLEANSMODULE_H

#include "APLModule.h"
#include "PLTypeInfo.h"
#include "PDSL_Value.h"

namespace Planeted
{
    class PDSL_Runtime;

    class BooleansModule : public APLModule
    {
    public:
        BooleansModule(PDSL_Runtime &runtime);

        PLTypeInfo *GetBooleanTypeInfo() const;

        bool ToBool(const Value &operand);

    private:
        //PDSL_Runtime &runtime;

        PLTypeInfo *booleanTypeInfo;
    };
}
#endif // PLANETED_BOOLEANSMODULE_H

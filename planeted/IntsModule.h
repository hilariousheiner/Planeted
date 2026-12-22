#ifndef PLANETED_INTSMODULE_H
#define PLANETED_INTSMODULE_H

#include "APLModule.h"
#include "PLTypeInfo.h"
#include "PDSL_Value.h"

namespace Planeted
{
    class PDSL_Runtime;

    class IntsModule : APLModule
    {
    public:
        IntsModule(PDSL_Runtime &runtime);

        PLTypeInfo *GetIntegerTypeInfo() const;

    private:
        PLTypeInfo *integerTypeInfo;
    };
}

#endif // PLANETED_INTS_H

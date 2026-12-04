#ifndef PLANETED_INTSMODULE_H
#define PLANETED_INTSMODULE_H

#include "PLTypeInfo.h"
#include "PDSL_Value.h"

namespace Planeted
{
    struct PDSL_Runtime;

    class IntsModule
    {
    public:
        IntsModule(PDSL_Runtime &runtime);

        PLTypeInfo *GetIntegerTypeInfo() const;

    private:
        PLTypeInfo *integerTypeInfo;
    };
}

#endif // PLANETED_INTS_H

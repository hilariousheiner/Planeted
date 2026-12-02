#ifndef PLANETED_FLOATSMODULE_H
#define PLANETED_FLOATSMODULE_H

#include "PLTypeInfo.h"
#include "PDSL_Value.h"

namespace Planeted
{
    struct PDSL_Runtime;

    class FloatsModule
    {
    public:
        FloatsModule(PDSL_Runtime &runtime);

        PLTypeInfo *GetFloatTypeInfo() const;

    private:

        PLTypeInfo *floatTypeInfo;
    };
}

#endif // PLANETED_FLOATSMODULEH

#ifndef PLANETED_STRINGSMODULE_H
#define PLANETED_STRINGSMODULE_H

#include "PLTypeInfo.h"
#include "PDSL_Value.h"

namespace Planeted
{
    struct PDSL_Runtime;

    class StringsModule
    {
    public:
        StringsModule(PDSL_Runtime &runtime);

        PLTypeInfo *GetStringTypeInfo() const;

    private:
        PLTypeInfo *stringTypeInfo;
    };
}
#endif

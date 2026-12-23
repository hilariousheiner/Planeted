#ifndef PLANETED_STRINGSMODULE_H
#define PLANETED_STRINGSMODULE_H

#include "APLModule.h"
#include "PLTypeInfo.h"
#include "PDSL_Value.h"

namespace Planeted
{
    class PDSL_Runtime;

    class StringsModule : public APLModule
    {
    public:
        StringsModule(PDSL_Runtime &runtime);

        PLTypeInfo *GetStringTypeInfo() const;

    private:
        PLTypeInfo *stringTypeInfo;
    };
}
#endif

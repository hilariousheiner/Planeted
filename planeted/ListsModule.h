#ifndef PLANETED_LISTSMODULE_H
#define PLANETED_LISTSMODULE_H

#include "APLModule.h"
#include "PLTypeInfo.h"

namespace Planeted
{
    class PDSL_Runtime;

    class ListsModule : public APLModule
    {
    public:
        ListsModule(PDSL_Runtime &runtime);

        PLTypeInfo *GetListTypeInfo() const;

    private:
        PLTypeInfo *listTypeInfo;
    };
}

#endif // PLANETED_LISTSMODULE_H

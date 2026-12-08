#ifndef PLANETED_LISTSMODULE_H
#define PLANETED_LISTSMODULE_H

#include "PLTypeInfo.h"

namespace Planeted
{
    struct PDSL_Runtime;

    class ListsModule
    {
    public:
        ListsModule(PDSL_Runtime &runtime);

        PLTypeInfo *GetListTypeInfo() const;

    private:
        PLTypeInfo *listTypeInfo;
    };
}

#endif // PLANETED_LISTSMODULE_H

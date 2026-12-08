#include "ListsModule.h"

#include "PDSL.h"

namespace Planeted
{
    ListsModule::ListsModule(PDSL_Runtime &runtime)
    {
        this->listTypeInfo = runtime.DefineType("List", ValueTypeEnum::List, nullptr);
    }

    PLTypeInfo *ListsModule::GetListTypeInfo() const
    {
        return this->listTypeInfo;
    }
}

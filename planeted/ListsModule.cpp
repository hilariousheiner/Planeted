#include "ListsModule.h"

#include "PDSL.h"
#include "PLNames.h"

namespace Planeted
{
    ListsModule::ListsModule(PDSL_Runtime &runtime)
    {
        this->listTypeInfo = runtime.DefineType(PLNames::TypeList, ValueTypeEnum::List, nullptr);
    }

    PLTypeInfo *ListsModule::GetListTypeInfo() const
    {
        return this->listTypeInfo;
    }
}

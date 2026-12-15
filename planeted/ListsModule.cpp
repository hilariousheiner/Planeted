#include "ListsModule.h"

#include "PDSL.h"
#include "PLNames.h"

namespace Planeted
{
    static Value builtin_list(PDSL_Runtime& runtime, const std::vector<Value>& args)
    {
        return Value(List());
    }

    ListsModule::ListsModule(PDSL_Runtime &runtime)
    {
        this->listTypeInfo = runtime.DefineType(PLNames::TypeList, ValueTypeEnum::List, nullptr);

        runtime.DefineFunction(PLNames::ConstructorList, {}, builtin_list);
    }

    PLTypeInfo *ListsModule::GetListTypeInfo() const
    {
        return this->listTypeInfo;
    }
}

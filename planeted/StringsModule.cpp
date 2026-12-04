#include "StringsModule.h"

#include "PDSL.h"

namespace Planeted
{
    StringsModule::StringsModule(PDSL_Runtime &runtime)
    {
        this->stringTypeInfo = runtime.DefineType("String", ValueTypeEnum::String, nullptr);
    }

    PLTypeInfo *StringsModule::GetStringTypeInfo() const
    {
        return this->stringTypeInfo;
    }
}

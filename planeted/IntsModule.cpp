#include "IntsModule.h"
#include "PDSL.h"

namespace Planeted
{
    IntsModule::IntsModule(PDSL_Runtime &runtime)
    {
        this->integerTypeInfo = runtime.DefineType("Integer", ValueTypeEnum::Int, nullptr);
    }

    PLTypeInfo *IntsModule::GetIntegerTypeInfo() const
    {
        return this->integerTypeInfo;
    }
}

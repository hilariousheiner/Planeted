#include "FloatsModule.h"

#include "PDSL.h"

namespace Planeted
{
    FloatsModule::FloatsModule(PDSL_Runtime &runtime)
    {
        this->floatTypeInfo = runtime.DefineType("float", ValueTypeEnum::Bool, nullptr);

        //runtime.DefineFunction(BooleansModule::ToBoolFunctionName, {this->booleanTypeInfo}, builtin_toBool);
    }

    PLTypeInfo *FloatsModule::GetFloatTypeInfo() const
    {
        return this->floatTypeInfo;
    }
}

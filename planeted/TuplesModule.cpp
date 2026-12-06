#include "TuplesModule.h"

#include "PDSL.h"

namespace Planeted
{
    TuplesModule::TuplesModule(PDSL_Runtime &runtime)
    {
        this->tupleTypeInfo = runtime.DefineType("Tuple", ValueTypeEnum::Tuple, nullptr);
    }

    PLTypeInfo *TuplesModule::GetTupleTypeInfo() const
    {
        return this->tupleTypeInfo;
    }
}

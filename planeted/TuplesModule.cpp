#include "TuplesModule.h"

#include "PDSL.h"
#include "PLNames.h"

namespace Planeted
{
    TuplesModule::TuplesModule(PDSL_Runtime &runtime)
    {
        this->tupleTypeInfo = runtime.DefineType(PLNames::TypeTuple, ValueTypeEnum::Tuple, nullptr);
    }

    PLTypeInfo *TuplesModule::GetTupleTypeInfo() const
    {
        return this->tupleTypeInfo;
    }
}

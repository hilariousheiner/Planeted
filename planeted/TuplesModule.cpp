#include "TuplesModule.h"

#include "PDSL.h"
#include "PLNames.h"

namespace Planeted
{
    static Value builtin_tuple(PDSL_Runtime& runtime, const std::vector<Value>& args)
    {
        return Value(Tuple());
    }

    TuplesModule::TuplesModule(PDSL_Runtime &runtime)
    {
        this->tupleTypeInfo = runtime.DefineType(PLNames::TypeTuple, ValueTypeEnum::Tuple, nullptr);

        runtime.DefineFunction(PLNames::ConstructorTuple, {}, builtin_tuple);
    }

    PLTypeInfo *TuplesModule::GetTupleTypeInfo() const
    {
        return this->tupleTypeInfo;
    }
}

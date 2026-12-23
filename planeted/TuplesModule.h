#ifndef PLANETED_TUPLESMODULE_H
#define PLANETED_TUPLESMODULE_H

#include "APLModule.h"
#include "PLTypeInfo.h"

namespace Planeted
{
    class PDSL_Runtime;

    class TuplesModule : public APLModule
    {
    public:
        TuplesModule(PDSL_Runtime &runtime);

        PLTypeInfo *GetTupleTypeInfo() const;

    private:
        PLTypeInfo *tupleTypeInfo;
    };
}

#endif // PLANETED_TUPLESMODULE_H

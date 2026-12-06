#ifndef PLANETED_TUPLESMODULE_H
#define PLANETED_TUPLESMODULE_H

#include "PLTypeInfo.h"

namespace Planeted
{
    struct PDSL_Runtime;

    class TuplesModule
    {
    public:
        TuplesModule(PDSL_Runtime &runtime);

        PLTypeInfo *GetTupleTypeInfo() const;

    private:
        PLTypeInfo *tupleTypeInfo;
    };
}

#endif // PLANETED_TUPLESMODULE_H

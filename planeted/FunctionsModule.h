#ifndef PLANETED_FUNCTIONSMODULE_H
#define PLANETED_FUNCTIONSMODULE_H

#include "APLModule.h"

namespace Planeted
{
    class PDSL_Runtime;

    class FunctionsModule : public APLModule
    {
    public:
        FunctionsModule(PDSL_Runtime& runtime);
    };
}

#endif // PLANETED_FUNCTIONSMODULE_H

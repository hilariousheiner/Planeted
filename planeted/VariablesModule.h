#ifndef PLANETED_VARIABLESMODULE_H
#define PLANETED_VARIABLESMODULE_H

#include "APLModule.h"

namespace Planeted
{
    class PDSL_Runtime;

    class VariablesModule : public APLModule
    {
    public:
        VariablesModule(PDSL_Runtime &runtime);
    };
}

#endif // PLANETED_VARIABLESMODULE_H

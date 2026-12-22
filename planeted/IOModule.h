#ifndef PLANETED_IOMODULE_H
#define PLANETED_IOMODULE_H

#include "APLModule.h"
#include "PLTypeInfo.h"

namespace Planeted
{
    class PDSL_Runtime;

    class IOModule : public APLModule
    {
    public:
        IOModule(PDSL_Runtime &runtime);
    };
}

#endif

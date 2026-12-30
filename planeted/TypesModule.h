#ifndef PLANETED_TYPESMODULE_H
#define PLANETED_TYPESMODULE_H

#include "APLModule.h"

namespace Planeted
{
    class PDSL_Runtime;

    class TypesModule : public APLModule
    {
    public:
        TypesModule(PDSL_Runtime& runtime);
    };
}
#endif

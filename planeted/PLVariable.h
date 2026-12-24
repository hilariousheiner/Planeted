#ifndef PLANETED_PLVARIABLE_H
#define PLANETED_PLVARIABLE_H

#include <string>

#include "PDSL_Value.h"
#include "PLTypeInfo.h"

namespace Planeted
{
    class PLVariable
    {
    public:
        std::string Name;
        Value value;
        PLTypeInfo* Type;
    };
}

#endif // PLANETED_PLVARIABLE_H

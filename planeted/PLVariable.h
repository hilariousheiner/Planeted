#ifndef PLANETED_PLVARIABLE_H
#endif // PLANETED_PLVARIABLE_H

#include <string>

#include "PLTypeInfo.h"

namespace Planeted
{
    class PLVariable
    {
    public:
        std::string Name;
        PLTypeInfo* Type;
    };
}

#endif // PLANETED_PLVARIABLE_H

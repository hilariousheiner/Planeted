#ifndef PLANETED_ITOKENSTREAM_H
#define PLANETED_ITOKENSTREAM_H

#include "PDSL_Token.h"

namespace Planeted
{
    class ITokenStream
    {
    public:
        ~ITokenStream() = default;

        virtual Token Next() = 0;
    };
}
#endif // PLANETED_ITOKENSTREAM_H

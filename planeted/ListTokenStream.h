#ifndef PLANETED_LISTTOKENSTREAM_H
#define PLANETED_LISTTOKENSTREAM_H

#include <vector>

#include "PDSL_Token.h"
#include "ITokenStream.h"

namespace Planeted
{
    class ListTokenStream : public ITokenStream
    {
    public:
        ListTokenStream(std::vector<Token> &tokens);

        Token Next() override;

    private:
        std::vector<Token> &tokens;
        size_t pos;
    };
}
#endif // PLANETED_LISTTOKENSTREAM_H

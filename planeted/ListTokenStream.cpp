#include "ListTokenStream.h"

namespace Planeted
{
    ListTokenStream::ListTokenStream(std::vector<Token> &tokens)
        : tokens(tokens), pos(0)
    { }

    Token ListTokenStream::Next()
    {
        pos = pos + 1;
        if(pos >= this->tokens.size())
        {
            pos = this->tokens.size();
        }
        return this->tokens[pos];
    }
}

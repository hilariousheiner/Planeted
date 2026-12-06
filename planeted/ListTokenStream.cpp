#include "ListTokenStream.h"

namespace Planeted
{
    ListTokenStream::ListTokenStream(const std::vector<Token> &tokens)
        : tokens(tokens), pos(0)
    { }

    Token ListTokenStream::Next()
    {
        Token result = this->tokens[this->pos];

        this->pos = this->pos + 1;
        if(this->pos >= this->tokens.size())
        {
            this->pos = this->tokens.size() - 1;
        }

        return result;
    }
}

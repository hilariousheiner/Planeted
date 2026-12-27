#ifndef PLANETED_USERFUNCTION_H
#define PLANETED_USERFUNCTION_H

#include "AFunction.h"

namespace Planeted
{
    class IStatementASTNode;

    class UserFunction : public AFunction
    {
    public:
        UserFunction(const std::string &name, const std::vector<std::string> &argumentNames, const std::vector<PLTypeInfo*> &argumentTypes, std::unique_ptr<IStatementASTNode> functionBody);

        Value Call(PDSL_Runtime &runtime, const std::vector<Value>& arguments) const override;

    private:
        std::vector<std::string> argumentNames;
        std::unique_ptr<IStatementASTNode> functionBody;
    };
}

#endif // PLANETED_USERFUNCTION_H

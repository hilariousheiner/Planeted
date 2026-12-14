#include "UserFunction.h"

#include "PDSL_Ast.h"

namespace Planeted
{
    UserFunction::UserFunction(const std::string &name, const std::vector<PLTypeInfo*> &argumentTypes, std::unique_ptr<IStatementASTNode> functionBody)
        : AFunction(name, argumentTypes), functionBody(std::move(functionBody))
    {}

    Value UserFunction::Call(PDSL_Runtime &runtime, const std::vector<Value>& arguments) const
    {
        this->functionBody->Execute(runtime);
        return Value::Null();
    }
}

#include "UserFunction.h"

#include "PDSL_Ast.h"
#include "PDSL.h"

namespace Planeted
{
    UserFunction::UserFunction(const std::string &name, const std::vector<std::string> &argumentNames, const std::vector<PLTypeInfo*> &argumentTypes, std::unique_ptr<IStatementASTNode> functionBody)
        : AFunction(name, argumentTypes), argumentNames(argumentNames), functionBody(std::move(functionBody))
    {}

    Value UserFunction::Call(PDSL_Runtime &runtime, const std::vector<Value>& arguments) const
    {
        runtime.PushScope();

        for(size_t i = 0; i < this->argumentNames.size(); i++)
        {
            runtime.VariablesMod->DeclareVariable(this->argumentNames[i], this->argumentTypes[i], arguments[i]);
        }

        this->functionBody->Execute(runtime);

        runtime.PopScope();

        return Value::Null();
    }
}

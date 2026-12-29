#ifndef PLANETED_FUNCTIONSMODULE_H
#define PLANETED_FUNCTIONSMODULE_H

#include "APLModule.h"

#include "PDSL_Ast.h"
#include "BuiltinFunction.h"

namespace Planeted
{
    class PDSL_Runtime;

    class FunctionsModule : public APLModule
    {
    public:
        FunctionsModule(PDSL_Runtime& runtime);

        void DefineIntrinsicFunction(std::string name, BuiltinFunction::BuiltinFunctionPtr fn);
        void DefineFunction(std::string name, const std::vector<PLTypeInfo*> &argumentTypes, BuiltinFunction::BuiltinFunctionPtr fn);
        void DefineFunction(std::string name, std::unique_ptr<FunctionSignature> functionSignature, std::unique_ptr<IStatementASTNode> functionBody);

        Value CallFunction(std::string name, const std::vector<Value> &args);
        bool TryCallFunction(std::string name, const std::vector<Value> &args, Value &result);

    private:
        AFunction *findMatchingFunction(const std::string name, const std::vector<Value> &arguments);

        std::unordered_map<std::string, BuiltinFunction::BuiltinFunctionPtr> intrinsicFunctionsTable;
        std::unordered_map<std::string, std::vector<std::unique_ptr<AFunction>>> functionsTable;
    };
}

#endif // PLANETED_FUNCTIONSMODULE_H

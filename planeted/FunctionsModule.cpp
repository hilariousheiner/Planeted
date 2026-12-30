#include "FunctionsModule.h"

#include "PDSL.h"

#include "UserFunction.h"
#include "PLTypeUtils.h"

namespace Planeted
{
    FunctionsModule::FunctionsModule(PDSL_Runtime &runtime)
        : APLModule(runtime)
    { }


    void FunctionsModule::DefineIntrinsicFunction(std::string name, BuiltinFunction::BuiltinFunctionPtr fn)
    {
        this->intrinsicFunctionsTable[name] = fn;
    }

    void FunctionsModule::DefineFunction(std::string name, const std::vector<PLTypeInfo*> &argumentTypes, BuiltinFunction::BuiltinFunctionPtr fn)
    {
        this->functionsTable[name].push_back(std::make_unique<BuiltinFunction>(name, argumentTypes, fn));
    }
    void FunctionsModule::DefineFunction(std::string name, std::unique_ptr<FunctionSignature> functionSignature, std::unique_ptr<IStatementASTNode> functionBody)
    {
        std::vector<PLTypeInfo*> argumentTypes;
        std::vector<std::string> argumentNames;

        for(size_t i = 0; i < functionSignature->ParametersList.size(); i++)
        {
            argumentTypes.push_back(this->runtime.TypesMod->FindType(functionSignature->ParametersList[i]->TypeName));
            argumentNames.push_back(functionSignature->ParametersList[i]->Name);
        }

        this->functionsTable[name].push_back(std::make_unique<UserFunction>(name, argumentNames, argumentTypes, std::move(functionBody)));
    }

    bool FunctionsModule::TryCallFunction(std::string name, const std::vector<Value> &args, Value &result)
    {
        // try intrinsics first:
        auto it = this->intrinsicFunctionsTable.find(name);
        if(it != this->intrinsicFunctionsTable.end())
        {
            result = it->second(this->runtime, args);
            return true;
        }

        // try other functions:
        AFunction *fn = this->findMatchingFunction(name, args);
        if(fn != nullptr)
        {
            result = fn->Call(this->runtime, args);
            return true;
        }
        return false;
    }

    Value FunctionsModule::CallFunction(std::string name, const std::vector<Value> &args)
    {
        // try intrinsics first:
        auto it = this->intrinsicFunctionsTable.find(name);
        if(it != this->intrinsicFunctionsTable.end())
        {
            return it->second(this->runtime, args);
        }

        // try other functions:
        AFunction *fn = this->findMatchingFunction(name, args);

        if(fn == nullptr)
        {
            throw std::runtime_error("Unknown function: " + name +
                                     "(" + PLTypeUtils::TypeInfoListToString(PLTypeUtils::ResolveTypes(this->runtime, args))+")");
        }
        return fn->Call(this->runtime, args);
    }

    AFunction *FunctionsModule::findMatchingFunction(const std::string name, const std::vector<Value> &arguments)
    {
        auto it = this->functionsTable.find(name);

        if (it == this->functionsTable.end())
        {
            return nullptr;
        }

        for (auto &fn : it->second)
        {
            if (fn->Matches(this->runtime, arguments))
            {
                return fn.get();
            }
        }
        return nullptr;
    }
}

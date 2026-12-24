#include "VariablesModule.h"

#include "PDSL.h"

namespace Planeted
{
    VariablesModule::VariablesModule(PDSL_Runtime &runtime)
        : APLModule(runtime)
    {

    }

    void VariablesModule::DeclareVariable(std::string name, std::string typeName, Value initializer)
    {
        std::unordered_map<std::string, PLVariable>::const_iterator it = this->environment.find(name);
        if(it != this->environment.end())
        {
            throw std::runtime_error("Redeclaration error: Variable " + name + " was already declared.");
        }

        PLTypeInfo *typeInfo = this->runtime.FindType(typeName);
        if(typeInfo == nullptr)
        {
            throw std::runtime_error("Error: " + typeName + " does not denote a type.");
        }

        if(initializer.IsNull())
        {
            initializer = this->runtime.CallFunction(typeName, {});
        }
        this->environment.insert({name, {name, initializer, typeInfo}});
    }

    Value VariablesModule::GetVariableValue(const std::string &name) const
    {
        std::unordered_map<std::string, PLVariable>::const_iterator it = this->environment.find(name);
        if(it == this->environment.end())
        {
            throw std::runtime_error("Error: Use of undeclared variable: " + name + ".");
        }
        return it->second.value;
    }
    void VariablesModule::SetVariableValue(std::string name, Value value)
    {
        std::unordered_map<std::string, PLVariable>::const_iterator it = this->environment.find(name);
        if(it == this->environment.end())
        {
            throw std::runtime_error("Cannot assign to undeclared variable " + name + ".");
        }
        else
        {
            this->environment[name].value = value;
        }
    }

    void VariablesModule::DumpEnvironment()
    {
        std::cout << "environment: \n";
        for(auto &v : this->environment)
        {
            std::cout << v.first << "\n";
        }
    }
}

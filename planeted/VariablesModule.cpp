#include "VariablesModule.h"

#include "PDSL.h"

namespace Planeted
{
    VariablesModule::VariablesModule(PDSL_Runtime &runtime)
        : APLModule(runtime)
    {
        this->environmentStack.push_back(VariablesModule::Environment{});
    }

    void VariablesModule::DeclareVariable(std::string name, std::string typeName, Value initializer)
    {
        VariablesModule::Environment& current = this->environmentStack.back();

        VariablesModule::Environment::const_iterator it = current.find(name);
        if(it != current.end())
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
        current.insert({name, {name, initializer, typeInfo}});
    }

    Value VariablesModule::GetVariableValue(const std::string &name) const
    {
        const VariablesModule::Environment& current = this->environmentStack.back();

        VariablesModule::Environment::const_iterator it = current.find(name);
        if(it == current.end())
        {
            throw std::runtime_error("Error: Use of undeclared variable: " + name + ".");
        }
        return it->second.value;
    }
    void VariablesModule::SetVariableValue(std::string name, Value value)
    {
        VariablesModule::Environment& current = this->environmentStack.back();

        VariablesModule::Environment::const_iterator it = current.find(name);
        if(it == current.end())
        {
            throw std::runtime_error("Cannot assign to undeclared variable " + name + ".");
        }
        else
        {
            PLTypeInfo* variableType = current[name].Type;
            PLTypeInfo* valueType = this->runtime.GetTypeInfo(value);
            if(variableType == valueType)
            {
                current[name].value = value;
            }
            else
            {
                throw std::runtime_error("Type mismatch error: cannot assign value of type " + valueType->ToString() + " to variable of type " +  variableType->ToString() + ".");
            }
        }
    }

    void VariablesModule::DumpEnvironment()
    {
        VariablesModule::Environment& current = this->environmentStack.back();

        std::cout << "environment: \n";
        for(auto &v : current)
        {
            std::cout << v.first << "\n";
        }
    }
}

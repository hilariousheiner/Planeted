#include "VariablesModule.h"

#include "PDSL.h"

namespace Planeted
{
    VariablesModule::VariablesModule(PDSL_Runtime &runtime)
        : APLModule(runtime)
    {
        this->PushScope();
    }

    void VariablesModule::PushScope()
    {
        this->environmentStack.push_back(VariablesModule::Environment{});
    }
    void VariablesModule::PopScope()
    {
        this->environmentStack.pop_back();
    }

    void VariablesModule::DeclareVariable(std::string name, PLTypeInfo *typeInfo, Value initializer)
    {
        VariablesModule::Environment& current = this->environmentStack.back();

        VariablesModule::Environment::const_iterator it = current.find(name);
        if(it != current.end())
        {
            throw std::runtime_error("Redeclaration error: Variable " + name + " was already declared.");
        }

        if(initializer.IsNull())
        {
            initializer = this->runtime.FunctionsMod->CallFunction(typeInfo->GetName(), {});
        }
        current.insert({name, {name, initializer, typeInfo}});
    }

    void VariablesModule::DeclareVariable(std::string name, std::string typeName, Value initializer)
    {
        PLTypeInfo *typeInfo = this->runtime.TypesMod->FindType(typeName);
        if(typeInfo == nullptr)
        {
            throw std::runtime_error("Error: " + typeName + " does not denote a type.");
        }
        this->DeclareVariable(name, typeInfo, initializer);
    }

    Value VariablesModule::GetVariableValue(const std::string &name) const
    {
        for(auto env = this->environmentStack.rbegin(); env != this->environmentStack.rend(); env++)
        {
            const VariablesModule::Environment::const_iterator it = env->find(name);
            if (it != env->end())
            {
                return it->second.value;
            }
        }
        throw std::runtime_error("Error: Use of undeclared variable: " + name + ".");
    }
    void VariablesModule::SetVariableValue(std::string name, Value value)
    {
        bool found = false;
        for(auto env = this->environmentStack.rbegin(); env != this->environmentStack.rend(); env++)
        {
            const VariablesModule::Environment::iterator it = env->find(name);
            if (it != env->end())
            {
                PLTypeInfo* variableType = it->second.Type;
                PLTypeInfo* valueType = this->runtime.TypesMod->GetTypeInfo(value);
                if(variableType == valueType)
                {
                    it->second.value = value;
                }
                else
                {
                    throw std::runtime_error("Type mismatch error: cannot assign value of type " + valueType->ToString() + " to variable of type " +  variableType->ToString() + ".");
                }
                found = true;
                break;
            }
        }

        if(found == false)
        {
            throw std::runtime_error("Cannot assign to undeclared variable " + name + ".");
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

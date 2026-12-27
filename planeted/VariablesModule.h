#ifndef PLANETED_VARIABLESMODULE_H
#define PLANETED_VARIABLESMODULE_H

#include <string>

#include "APLModule.h"
#include "PDSL_Value.h"
#include "PLVariable.h"

namespace Planeted
{
    class PDSL_Runtime;

    class VariablesModule : public APLModule
    {
    public:
        VariablesModule(PDSL_Runtime &runtime);

        void PushScope() override;
        void PopScope() override;

        void DeclareVariable(std::string name, PLTypeInfo *type, Value initializer);
        void DeclareVariable(std::string name, std::string typeName, Value initializer);
        Value GetVariableValue(const std::string &name) const;
        void SetVariableValue(std::string name, Value value);

        void DumpEnvironment();

    private:
        using Environment = std::unordered_map<std::string, PLVariable>;
        std::vector<Environment> environmentStack;
    };
}

#endif // PLANETED_VARIABLESMODULE_H

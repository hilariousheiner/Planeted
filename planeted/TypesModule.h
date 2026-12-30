#ifndef PLANETED_TYPESMODULE_H
#define PLANETED_TYPESMODULE_H

#include "APLModule.h"
#include "PLTypeInfo.h"
#include "PDSL_Value.h"

namespace Planeted
{
    class PDSL_Runtime;

    class TypesModule : public APLModule
    {
    public:
        TypesModule(PDSL_Runtime& runtime);

        PLTypeInfo *DefineType(std::string name, ValueTypeEnum valueType, PLTypeInfo *baseType);
        PLTypeInfo *FindType(std::string name) const;
        PLTypeInfo *GetTypeInfo(const Value &value) const;

    private:
        std::unordered_map<std::string, PLTypeInfo*> typeInfoTable;
    };
}
#endif

#ifndef PLANETED_FIELDSMODULE_H
#define PLANETED_FIELDSMODULE_H

#include "APLModule.h"
#include "PLTypeInfo.h"

namespace Planeted
{
    class PDSL_Runtime;

    class FieldsModule : public APLModule
    {
    public:
        FieldsModule(PDSL_Runtime &runtime);

        PLTypeInfo *GetFBMParametersTypeInfo() const;

        PLTypeInfo *GetFieldTypeInfo() const;
        PLTypeInfo *GetField1TypeInfo() const;
        PLTypeInfo *GetField2TypeInfo() const;
        PLTypeInfo *GetField3TypeInfo() const;

        PLTypeInfo *GetWhiteNoise1TypeInfo() const;
        PLTypeInfo *GetWhiteNoise2TypeInfo() const;
        PLTypeInfo *GetWhiteNoise3TypeInfo() const;

    private:
        PLTypeInfo *fbmParametersTypeInfo;

        PLTypeInfo *fieldTypeInfo;
        PLTypeInfo *field1TypeInfo;
        PLTypeInfo *field2TypeInfo;
        PLTypeInfo *field3TypeInfo;

        PLTypeInfo *whiteNoise1TypeInfo;
        PLTypeInfo *whiteNoise2TypeInfo;
        PLTypeInfo *whiteNoise3TypeInfo;
    };
}
#endif // PLANETED_FIELDSMODULE_H

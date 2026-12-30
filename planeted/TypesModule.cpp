#include "TypesModule.h"

#include "PDSL.h"
#include "PDSL_Utils.h"
#include "PLNames.h"

namespace Planeted
{
    static Value intrinsic_typeof(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        PLUtils::ExpectArgsCount(args, 1, PLNames::FunctionTypeof);
        if(args[0].IsNull())
        {
            throw std::runtime_error("argument of typeof cannot be null!");
        }

        PLTypeInfo *typeInfo = runtime.TypesMod->GetTypeInfo(args[0]);
        if(typeInfo == nullptr)
        {
            throw std::runtime_error("couldn't determine type of value: " + args[0].ToString());
        }
        return Value(typeInfo->ToString());
    }

    TypesModule::TypesModule(PDSL_Runtime& runtime)
        : APLModule(runtime)
    {
        this->runtime.FunctionsMod->DefineIntrinsicFunction(PLNames::FunctionTypeof, intrinsic_typeof);
    }

    PLTypeInfo *TypesModule::DefineType(std::string name, ValueTypeEnum valueType, PLTypeInfo *baseType)
    {
        PLTypeInfo *result = new PLTypeInfo(name, valueType, baseType);

        this->typeInfoTable[name] = result;

        return result;
    }

    PLTypeInfo *TypesModule::FindType(std::string name) const
    {
        PLTypeInfo *result = nullptr;

        std::unordered_map<std::string, PLTypeInfo*>::const_iterator it = this->typeInfoTable.find(name);
        if(it != this->typeInfoTable.end())
        {
            result = it->second;
        }
        return result;
    }

    PLTypeInfo *TypesModule::GetTypeInfo(const Value &value) const
    {
        PLTypeInfo *result = nullptr;

        switch(value.GetValueType())
        {
        case ValueTypeEnum::Bool:
            return this->runtime.BooleansMod->GetBooleanTypeInfo();
            break;
        case ValueTypeEnum::FBMParameters:
            return this->runtime.FieldsMod->GetFBMParametersTypeInfo();
            break;
        case ValueTypeEnum::Field:
            {
                FieldValue fieldValue;
                if(PLUtils::TryAsField(value, fieldValue))
                {
                    result = fieldValue.GetTypeInfo(this->runtime);
                }
            }
            break;
        case ValueTypeEnum::Float:
            return this->runtime.FloatsMod->GetFloatTypeInfo();
            break;
        case ValueTypeEnum::Int:
            return this->runtime.IntsMod->GetIntegerTypeInfo();
            break;
        case ValueTypeEnum::List:
            return this->runtime.ListsMod->GetListTypeInfo();
            break;
        case ValueTypeEnum::Mesh:
            return this->runtime.MeshMod->GetMeshTypeInfo();
            break;
        case ValueTypeEnum::String:
            result = this->runtime.StringsMod->GetStringTypeInfo();
            break;
        case ValueTypeEnum::Tuple:
            result = this->runtime.TuplesMod->GetTupleTypeInfo();
            break;
        default:
            break;
        }
        return result;
    }
}

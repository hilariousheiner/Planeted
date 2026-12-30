#include "MeshModule.h"
#include "PDSL.h"
#include "PDSL_Utils.h"
#include "PLNames.h"

namespace Planeted
{
    static Value builtin_mesh(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        return Value(Mesh());
    }
    static Value builtin_subdivide(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        Mesh m = PLUtils::GetMeshArg(args, 0, PLNames::FunctionSubdivide);
        int d = PLUtils::GetIntArg(args, 1, PLNames::FunctionSubdivide);

        m.Subdivide(d);

        return Value(m);
    }
    static Value builtin_subdivideTuple(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        Mesh m;
        if(PLUtils::TupleToMesh(args[0].GetTupleValue(), m) == false)
        {
            throw std::runtime_error("subdivide: argument 1 must be a mesh.");
        }

        int d = PLUtils::GetIntArg(args, 1, PLNames::FunctionSubdivide);

        m.Subdivide(d);

        return Value(m);
    }
    static Value builtin_tessellate(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        Mesh m = PLUtils::GetMeshArg(args, 0, PLNames::FunctionTessellate);
        int n = args[1].GetIntValue();

        m.Tessellate(n);

        return Value(m);
    }
    static Value builtin_projectToUnitSphere(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        Mesh m = PLUtils::GetMeshArg(args, 0, PLNames::FunctionProjectToUnitSphere);
        m.ProjectToUnitSphere();

        return Value(m);
    }
    static Value builtin_calculateNormals(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        Mesh m = PLUtils::GetMeshArg(args, 0, PLNames::FunctionCalculateNormals);
        m.CalculateNormals();

        return Value(m);
    }

    static DisplacementFunction fieldDisplaceFun(const AField3 &field3)
    {
        return [&field3](const Vector3 &v)
        {
            return field3.Eval(v);
        };
    }
    static Value builtin_displaceNormal(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        Mesh m = PLUtils::GetMeshArg(args, 0, PLNames::FunctionDisplace);
        FieldValue fieldValue = PLUtils::GetFieldArg(args, 1, PLNames::FunctionDisplace);
        float a = PLUtils::GetFloatArg(args, 2, PLNames::FunctionDisplace);

        AField3 &field3 = dynamic_cast<AField3&>(fieldValue.Get());

        m.Displace(fieldDisplaceFun(field3), a, DisplacementTypeEnum::Normal);
        return Value(m);
    }

    MeshModule::MeshModule(PDSL_Runtime &runtime)
        : APLModule(runtime)
    {
        this->meshTypeInfo = this->runtime.TypesMod->DefineType(PLNames::TypeMesh, ValueTypeEnum::Mesh, nullptr);

        PLTypeInfo *intTypeInfo = this->runtime.IntsMod->GetIntegerTypeInfo();
        PLTypeInfo *tupleTypeInfo = this->runtime.TuplesMod->GetTupleTypeInfo();
        PLTypeInfo *floatTypeInfo = this->runtime.FloatsMod->GetFloatTypeInfo();
        PLTypeInfo *field3TypeInfo = this->runtime.FieldsMod->GetField3TypeInfo();

        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorMesh, {}, builtin_mesh);

        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionDisplace, {this->meshTypeInfo, field3TypeInfo, floatTypeInfo}, builtin_displaceNormal);

        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionSubdivide, {this->meshTypeInfo, intTypeInfo}, builtin_subdivide);
        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionSubdivide, {tupleTypeInfo, intTypeInfo}, builtin_subdivideTuple);

        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionTessellate, {this->meshTypeInfo, intTypeInfo}, builtin_tessellate);
        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionProjectToUnitSphere, {this->meshTypeInfo}, builtin_projectToUnitSphere);
        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionCalculateNormals, {this->meshTypeInfo}, builtin_calculateNormals);
    }

    PLTypeInfo *MeshModule::GetMeshTypeInfo() const
    {
        return this->meshTypeInfo;
    }
}

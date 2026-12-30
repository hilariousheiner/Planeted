#include "FieldArithmetic.h"
#include "FieldsModule.h"
#include "Math.h"
#include "PDSL.h"
#include "PDSL_Utils.h"
#include "PerlinNoise.h"
#include "PGM.h"
#include "PixelMap.h"
#include "PLNames.h"
#include "ValueNoise.h"
#include "WhiteNoise.h"

namespace Planeted
{
    static Value builtin_setSeedFromInteger(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue = PLUtils::GetFieldArg(args, 0, PLNames::FunctionSetSeed); // note: this performs checks that are now redundant; replace by something else.
        int seed = PLUtils::GetIntArg(args, 1, PLNames::FunctionSetSeed); // note: this performs checks that are now redundant; replace by something else.

        fieldValue.Get().SetSeed(seed);

        return Value(fieldValue);
    }
    static Value builtin_setSeedFromString(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue = PLUtils::GetFieldArg(args, 0, PLNames::FunctionSetSeed); // note: this performs checks that are now redundant; replace by something else.
        std::string seed = PLUtils::GetStringArg(args, 1, PLNames::FunctionSetSeed); // note: this performs checks that are now redundant; replace by something else.

        fieldValue.Get().SetSeed(seed);

        return Value(fieldValue);
    }

    static Value builtin_perlinNoise1(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue(std::make_unique<PerlinNoise1>());

        return Value(fieldValue);
    }
    static Value builtin_perlinNoise1FromString(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue(std::make_unique<PerlinNoise1>());

        std::string seed = PLUtils::GetStringArg(args, 0, PLNames::ConstructorPerlinNoise1); // note: this performs checks that are now redundant; replace by something else.

        fieldValue.Get().SetSeed(seed);

        return Value(fieldValue);
    }
    static Value builtin_perlinNoise1FromInteger(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue(std::make_unique<PerlinNoise1>());

        int seed = PLUtils::GetIntArg(args, 0, PLNames::ConstructorPerlinNoise1); // note: this performs checks that are now redundant; replace by something else.

        fieldValue.Get().SetSeed(seed);

        return Value(fieldValue);
    }

    //------------------------------------------

    static Value builtin_perlinNoise2(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue(std::make_unique<PerlinNoise2>());

        return Value(fieldValue);
    }
    static Value builtin_perlinNoise2FromString(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue(std::make_unique<PerlinNoise2>());

        std::string seed = PLUtils::GetStringArg(args, 0, PLNames::ConstructorPerlinNoise2); // note: this performs checks that are now redundant; replace by something else.

        fieldValue.Get().SetSeed(seed);

        return Value(fieldValue);
    }
    static Value builtin_perlinNoise2FromInteger(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue(std::make_unique<PerlinNoise1>());

        int seed = PLUtils::GetIntArg(args, 0, PLNames::ConstructorPerlinNoise2); // note: this performs checks that are now redundant; replace by something else.

        fieldValue.Get().SetSeed(seed);

        return Value(fieldValue);
    }

    //------------------------------------------

    static Value builtin_perlinNoise3(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue(std::make_unique<PerlinNoise3>());

        return Value(fieldValue);
    }
    static Value builtin_perlinNoise3FromString(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue(std::make_unique<PerlinNoise3>());

        std::string seed = PLUtils::GetStringArg(args, 0, PLNames::ConstructorPerlinNoise3); // note: this performs checks that are now redundant; replace by something else.

        fieldValue.Get().SetSeed(seed);

        return Value(fieldValue);
    }
    static Value builtin_perlinNoise3FromInteger(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue(std::make_unique<PerlinNoise3>());

        int seed = PLUtils::GetIntArg(args, 0, PLNames::ConstructorPerlinNoise3); // note: this performs checks that are now redundant; replace by something else.

        fieldValue.Get().SetSeed(seed);

        return Value(fieldValue);
    }

    //------------------------------------------

    static Value builtin_whiteNoise1(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue(std::make_unique<WhiteNoise1>());

        return Value(fieldValue);
    }
    static Value builtin_whiteNoise1FromString(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue(std::make_unique<WhiteNoise1>());

        std::string seed = PLUtils::GetStringArg(args, 0, PLNames::ConstructorWhiteNoise1); // note: this performs checks that are now redundant; replace by something else.

        fieldValue.Get().SetSeed(seed);

        return Value(fieldValue);
    }
    static Value builtin_whiteNoise1FromInteger(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue(std::make_unique<WhiteNoise1>());

        int seed = PLUtils::GetIntArg(args, 0, PLNames::ConstructorWhiteNoise1); // note: this performs checks that are now redundant; replace by something else.

        fieldValue.Get().SetSeed(seed);

        return Value(fieldValue);
    }

    static Value builtin_setWhiteNoise1Scale(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue = PLUtils::GetFieldArg(args, 0, PLNames::FunctionSetWhiteNoiseScale);

        WhiteNoise1 &wNoise1 = dynamic_cast<WhiteNoise1&>(fieldValue.Get());
        wNoise1.SetWhiteNoiseScale(PLUtils::GetFloatArg(args, 1, PLNames::FunctionSetWhiteNoiseScale));

        return Value(FieldValue(wNoise1.Clone()));
    }

    //-----------------------------------------

    static Value builtin_whiteNoise2(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue(std::make_unique<WhiteNoise2>());

        return Value(fieldValue);
    }
    static Value builtin_whiteNoise2FromString(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue(std::make_unique<WhiteNoise2>());

        std::string seed = PLUtils::GetStringArg(args, 0, PLNames::ConstructorWhiteNoise2); // note: this performs checks that are now redundant; replace by something else.

        fieldValue.Get().SetSeed(seed);

        return Value(fieldValue);
    }
    static Value builtin_whiteNoise2FromInteger(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue(std::make_unique<WhiteNoise2>());

        int seed = PLUtils::GetIntArg(args, 0, PLNames::ConstructorWhiteNoise2); // note: this performs checks that are now redundant; replace by something else.

        fieldValue.Get().SetSeed(seed);

        return Value(fieldValue);
    }

    static Value builtin_setWhiteNoise2Scale(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue = PLUtils::GetFieldArg(args, 0, PLNames::FunctionSetWhiteNoiseScale);

        WhiteNoise2 &wNoise2 = dynamic_cast<WhiteNoise2&>(fieldValue.Get());
        wNoise2.SetWhiteNoiseScale(PLUtils::GetFloatArg(args, 1, PLNames::FunctionSetWhiteNoiseScale));

        return Value(FieldValue(wNoise2.Clone()));
    }

    //-----------------------------------------

    static Value builtin_whiteNoise3(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue(std::make_unique<WhiteNoise3>());

        return Value(fieldValue);
    }
    static Value builtin_whiteNoise3FromString(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue(std::make_unique<WhiteNoise3>());

        std::string seed = PLUtils::GetStringArg(args, 0, PLNames::ConstructorWhiteNoise3); // note: this performs checks that are now redundant; replace by something else.

        fieldValue.Get().SetSeed(seed);

        return Value(fieldValue);
    }
    static Value builtin_whiteNoise3FromInteger(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue(std::make_unique<WhiteNoise3>());

        int seed = PLUtils::GetIntArg(args, 0, PLNames::ConstructorWhiteNoise3); // note: this performs checks that are now redundant; replace by something else.

        fieldValue.Get().SetSeed(seed);

        return Value(fieldValue);
    }

    static Value builtin_setWhiteNoise3Scale(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue = PLUtils::GetFieldArg(args, 0, PLNames::FunctionSetWhiteNoiseScale);

        WhiteNoise3 &wNoise3 = dynamic_cast<WhiteNoise3&>(fieldValue.Get());
        wNoise3.SetWhiteNoiseScale(PLUtils::GetFloatArg(args, 1, PLNames::FunctionSetWhiteNoiseScale));

        return Value(FieldValue(wNoise3.Clone()));
    }

    //-----------------------------------------

    static Value builtin_valueNoise1(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue(std::make_unique<ValueNoise1>());

        return Value(fieldValue);
    }
    static Value builtin_valueNoise1FromString(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue(std::make_unique<ValueNoise1>());

        std::string seed = PLUtils::GetStringArg(args, 0, PLNames::ConstructorValueNoise1); // note: this performs checks that are now redundant; replace by something else.

        fieldValue.Get().SetSeed(seed);

        return Value(fieldValue);
    }
    static Value builtin_valueNoise1FromInteger(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue(std::make_unique<ValueNoise1>());

        int seed = PLUtils::GetIntArg(args, 0, PLNames::ConstructorValueNoise1); // note: this performs checks that are now redundant; replace by something else.

        fieldValue.Get().SetSeed(seed);

        return Value(fieldValue);
    }

    static Value builtin_valueNoise2(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue(std::make_unique<ValueNoise2>());

        return Value(fieldValue);
    }
    static Value builtin_valueNoise2FromString(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue(std::make_unique<ValueNoise2>());

        std::string seed = PLUtils::GetStringArg(args, 0, PLNames::ConstructorValueNoise2); // note: this performs checks that are now redundant; replace by something else.

        fieldValue.Get().SetSeed(seed);

        return Value(fieldValue);
    }
    static Value builtin_valueNoise2FromInteger(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue(std::make_unique<ValueNoise2>());

        int seed = PLUtils::GetIntArg(args, 0, PLNames::ConstructorValueNoise2); // note: this performs checks that are now redundant; replace by something else.

        fieldValue.Get().SetSeed(seed);

        return Value(fieldValue);
    }

    static Value builtin_valueNoise3(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue(std::make_unique<ValueNoise3>());

        return Value(fieldValue);
    }
    static Value builtin_valueNoise3FromString(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue(std::make_unique<ValueNoise3>());

        std::string seed = PLUtils::GetStringArg(args, 0, PLNames::ConstructorValueNoise3); // note: this performs checks that are now redundant; replace by something else.

        fieldValue.Get().SetSeed(seed);

        return Value(fieldValue);
    }
    static Value builtin_valueNoise3FromInteger(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue(std::make_unique<ValueNoise3>());

        int seed = PLUtils::GetIntArg(args, 0, PLNames::ConstructorValueNoise3); // note: this performs checks that are now redundant; replace by something else.

        fieldValue.Get().SetSeed(seed);

        return Value(fieldValue);
    }

    //--------------------------------------------
    static Value builtin_field1(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue(std::make_unique<ConstantField1>(0));

        return Value(fieldValue);
    }

    static Value builtin_field1FromFloat(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        float constant = PLUtils::GetFloatArg(args, 0, PLNames::ConstructorField1);

        FieldValue fieldValue(std::make_unique<ConstantField1>(constant));

        return Value(fieldValue);
    }

    static Value builtin_field2(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue(std::make_unique<ConstantField2>(0));

        return Value(fieldValue);
    }
    static Value builtin_field3(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue(std::make_unique<ConstantField3>(0));

        return Value(fieldValue);
    }

    //------------------------------------------------

    static Value builtin_fbmParameters(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FBMParameters parametersValue;

        return Value(parametersValue);
    }
    static Value builtin_setNumberOfOctaves(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FBMParameters parametersValue = PLUtils::GetFBMParametersArg(args, 0, PLNames::FunctionSetNumberOfOctaves);
        parametersValue.NumberOfOctaves = PLUtils::GetIntArg(args, 1, PLNames::FunctionSetNumberOfOctaves);

        return Value(parametersValue);
    }
    static Value builtin_setLacunarity(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FBMParameters parametersValue = PLUtils::GetFBMParametersArg(args, 0, PLNames::FunctionSetLacunarity);
        parametersValue.Lacunarity = PLUtils::GetFloatArg(args, 1, PLNames::FunctionSetLacunarity);

        return Value(parametersValue);
    }
    static Value builtin_setPersistence(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FBMParameters parametersValue = PLUtils::GetFBMParametersArg(args, 0, PLNames::FunctionSetPersistence);
        parametersValue.Persistence = PLUtils::GetFloatArg(args, 1, PLNames::FunctionSetPersistence);

        return Value(parametersValue);
    }
    static Value builtin_setStartFrequency(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FBMParameters parametersValue = PLUtils::GetFBMParametersArg(args, 0, PLNames::FunctionSetStartFrequency);
        parametersValue.StartFrequency = PLUtils::GetFloatArg(args, 1, PLNames::FunctionSetStartFrequency);

        return Value(parametersValue);
    }
    static Value builtin_setNormalizeFBM(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FBMParameters parametersValue = PLUtils::GetFBMParametersArg(args, 0, PLNames::FunctionSetNormalizeFBM);
        parametersValue.Normalize = PLUtils::GetBoolArg(args, 1, PLNames::FunctionSetNormalizeFBM);

        return Value(parametersValue);
    }

    //--------------------------------------------------

    static Value builtin_fbmField1(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue = PLUtils::GetFieldArg(args, 0, PLNames::FunctionFBM);
        AField1 &field1 = dynamic_cast<AField1&>(fieldValue.Get());

        FBMParameters parametersValue = PLUtils::GetFBMParametersArg(args, 1, PLNames::FunctionFBM);

        FieldValue fbmFieldValue(FBMFieldModifier1(field1.Clone1(), parametersValue).Clone());
        return Value(fbmFieldValue);
    }
    static Value builtin_fbmField2(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue = PLUtils::GetFieldArg(args, 0, PLNames::FunctionFBM);
        AField2 &field2 = dynamic_cast<AField2&>(fieldValue.Get());

        FBMParameters parametersValue = PLUtils::GetFBMParametersArg(args, 1, PLNames::FunctionFBM);

        FieldValue fbmFieldValue(FBMFieldModifier2(field2.Clone2(), parametersValue).Clone());
        return Value(fbmFieldValue);
    }
    static Value builtin_fbmField3(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue = PLUtils::GetFieldArg(args, 0, PLNames::FunctionFBM);
        AField3 &field3 = dynamic_cast<AField3&>(fieldValue.Get());

        FBMParameters parametersValue = PLUtils::GetFBMParametersArg(args, 1, PLNames::FunctionFBM);

        FieldValue fbmFieldValue(FBMFieldModifier3(field3.Clone3(), parametersValue).Clone());
        return Value(fbmFieldValue);
    }

    static Value builtin_ridgeField1(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue = PLUtils::GetFieldArg(args, 0, PLNames::FunctionRidge);
        AField1 &field1 = dynamic_cast<AField1&>(fieldValue.Get());

        FieldValue ridgeFieldValue(RidgeFieldModifier1(field1.Clone1()).Clone());
        return Value(ridgeFieldValue);
    }
    static Value builtin_ridgeField2(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue = PLUtils::GetFieldArg(args, 0, PLNames::FunctionRidge);
        AField2 &field2 = dynamic_cast<AField2&>(fieldValue.Get());

        FieldValue ridgeFieldValue(RidgeFieldModifier2(field2.Clone2()).Clone());
        return Value(ridgeFieldValue);
    }
    static Value builtin_ridgeField3(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue = PLUtils::GetFieldArg(args, 0, PLNames::FunctionRidge);
        AField3 &field3 = dynamic_cast<AField3&>(fieldValue.Get());

        FieldValue ridgeFieldValue(RidgeFieldModifier3(field3.Clone3()).Clone());
        return Value(ridgeFieldValue);
    }

    static Value builtin_absField1(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue = PLUtils::GetFieldArg(args, 0, PLNames::FunctionAbs);
        AField1 &field1 = dynamic_cast<AField1&>(fieldValue.Get());

        FieldValue absFieldValue(AbsFieldModifier1(field1.Clone1()).Clone());
        return Value(absFieldValue);
    }
    static Value builtin_absField2(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue = PLUtils::GetFieldArg(args, 0, PLNames::FunctionAbs);
        AField2 &field2 = dynamic_cast<AField2&>(fieldValue.Get());

        FieldValue absFieldValue(AbsFieldModifier2(field2.Clone2()).Clone());
        return Value(absFieldValue);
    }
    static Value builtin_absField3(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue = PLUtils::GetFieldArg(args, 0, PLNames::FunctionAbs);
        AField3 &field3 = dynamic_cast<AField3&>(fieldValue.Get());

        FieldValue absFieldValue(AbsFieldModifier3(field3.Clone3()).Clone());
        return Value(absFieldValue);
    }

    static Value builtin_powField1(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue = PLUtils::GetFieldArg(args, 0, PLNames::FunctionPow);
        AField1 &field1 = dynamic_cast<AField1&>(fieldValue.Get());

        float exponent = PLUtils::GetFloatArg(args, 1, PLNames::FunctionPow);

        FieldValue powFieldValue(PowFieldModifier1(field1.Clone1(), exponent).Clone());
        return Value(powFieldValue);
    }
    static Value builtin_powField2(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue = PLUtils::GetFieldArg(args, 0, PLNames::FunctionPow);
        AField2 &field2 = dynamic_cast<AField2&>(fieldValue.Get());

        float exponent = PLUtils::GetFloatArg(args, 1, PLNames::FunctionPow);

        FieldValue powFieldValue(PowFieldModifier2(field2.Clone2(), exponent).Clone());
        return Value(powFieldValue);
    }
    static Value builtin_powField3(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldValue = PLUtils::GetFieldArg(args, 0, PLNames::FunctionPow);
        AField3 &field3 = dynamic_cast<AField3&>(fieldValue.Get());

        float exponent = PLUtils::GetFloatArg(args, 1, PLNames::FunctionPow);

        FieldValue powFieldValue(PowFieldModifier3(field3.Clone3(), exponent).Clone());
        return Value(powFieldValue);
    }

    //---------
    static Value builtin_addFields1(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldAValue = PLUtils::GetFieldArg(args, 0, PLNames::FunctionAdd);
        AField1 &fieldA = dynamic_cast<AField1&>(fieldAValue.Get());

        FieldValue fieldBValue = PLUtils::GetFieldArg(args, 1, PLNames::FunctionAdd);
        AField1 &fieldB = dynamic_cast<AField1&>(fieldBValue.Get());

        FieldValue sumFieldValue(FieldSum1(fieldA.Clone1(), fieldB.Clone1()).Clone());
        return Value(sumFieldValue);
    }
    static Value builtin_addFields2(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldAValue = PLUtils::GetFieldArg(args, 0, PLNames::FunctionAdd);
        AField2 &fieldA = dynamic_cast<AField2&>(fieldAValue.Get());

        FieldValue fieldBValue = PLUtils::GetFieldArg(args, 1, PLNames::FunctionAdd);
        AField2 &fieldB = dynamic_cast<AField2&>(fieldBValue.Get());

        FieldValue sumFieldValue(FieldSum2(fieldA.Clone2(), fieldB.Clone2()).Clone());
        return Value(sumFieldValue);
    }
    static Value builtin_addFields3(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldAValue = PLUtils::GetFieldArg(args, 0, PLNames::FunctionAdd);
        AField3 &fieldA = dynamic_cast<AField3&>(fieldAValue.Get());

        FieldValue fieldBValue = PLUtils::GetFieldArg(args, 1, PLNames::FunctionAdd);
        AField3 &fieldB = dynamic_cast<AField3&>(fieldBValue.Get());

        FieldValue sumFieldValue(FieldSum3(fieldA.Clone3(), fieldB.Clone3()).Clone());
        return Value(sumFieldValue);
    }

    //----------------
    static Value builtin_mulFields1(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldAValue = PLUtils::GetFieldArg(args, 0, PLNames::FunctionMul);
        AField1 &fieldA = dynamic_cast<AField1&>(fieldAValue.Get());

        FieldValue fieldBValue = PLUtils::GetFieldArg(args, 1, PLNames::FunctionMul);
        AField1 &fieldB = dynamic_cast<AField1&>(fieldBValue.Get());

        FieldValue productFieldValue(FieldProduct1(fieldA.Clone1(), fieldB.Clone1()).Clone());
        return Value(productFieldValue);
    }
    static Value builtin_mulFields2(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldAValue = PLUtils::GetFieldArg(args, 0, PLNames::FunctionMul);
        AField2 &fieldA = dynamic_cast<AField2&>(fieldAValue.Get());

        FieldValue fieldBValue = PLUtils::GetFieldArg(args, 1, PLNames::FunctionMul);
        AField2 &fieldB = dynamic_cast<AField2&>(fieldBValue.Get());

        FieldValue productFieldValue(FieldProduct2(fieldA.Clone2(), fieldB.Clone2()).Clone());
        return Value(productFieldValue);
    }
    static Value builtin_mulFields3(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        FieldValue fieldAValue = PLUtils::GetFieldArg(args, 0, PLNames::FunctionMul);
        AField3 &fieldA = dynamic_cast<AField3&>(fieldAValue.Get());

        FieldValue fieldBValue = PLUtils::GetFieldArg(args, 1, PLNames::FunctionMul);
        AField3 &fieldB = dynamic_cast<AField3&>(fieldBValue.Get());

        FieldValue productFieldValue(FieldProduct3(fieldA.Clone3(), fieldB.Clone3()).Clone());
        return Value(productFieldValue);
    }

	FieldsModule::FieldsModule(PDSL_Runtime &runtime)
        : APLModule(runtime)
    {
        this->fbmParametersTypeInfo = this->runtime.TypesMod->DefineType(PLNames::TypeFBMParameters, ValueTypeEnum::FBMParameters, nullptr);

        this->fieldTypeInfo = this->runtime.TypesMod->DefineType(PLNames::TypeField, ValueTypeEnum::Field, nullptr);
        this->field1TypeInfo = this->runtime.TypesMod->DefineType(PLNames::TypeField1, ValueTypeEnum::Field, this->fieldTypeInfo);
        this->field2TypeInfo = this->runtime.TypesMod->DefineType(PLNames::TypeField2, ValueTypeEnum::Field, this->fieldTypeInfo);
        this->field3TypeInfo = this->runtime.TypesMod->DefineType(PLNames::TypeField3, ValueTypeEnum::Field, this->fieldTypeInfo);

        this->whiteNoise1TypeInfo = this->runtime.TypesMod->DefineType(PLNames::TypeWhiteNoise1, ValueTypeEnum::Field, this->field1TypeInfo);
        this->whiteNoise2TypeInfo = this->runtime.TypesMod->DefineType(PLNames::TypeWhiteNoise2, ValueTypeEnum::Field, this->field2TypeInfo);
        this->whiteNoise3TypeInfo = this->runtime.TypesMod->DefineType(PLNames::TypeWhiteNoise3, ValueTypeEnum::Field, this->field3TypeInfo);

        PLTypeInfo *integerTypeInfo = this->runtime.IntsMod->GetIntegerTypeInfo();
        PLTypeInfo *stringTypeInfo = this->runtime.StringsMod->GetStringTypeInfo();
        PLTypeInfo *floatTypeInfo = this->runtime.FloatsMod->GetFloatTypeInfo();
        PLTypeInfo *boolTypeInfo = this->runtime.BooleansMod->GetBooleanTypeInfo();

        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionSetSeed, {this->fieldTypeInfo, integerTypeInfo}, builtin_setSeedFromInteger);
        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionSetSeed, {this->fieldTypeInfo, stringTypeInfo}, builtin_setSeedFromString);

        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorFBMParameters, {}, builtin_fbmParameters);
        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionSetNumberOfOctaves, {this->fbmParametersTypeInfo, integerTypeInfo}, builtin_setNumberOfOctaves);
        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionSetLacunarity,{this->fbmParametersTypeInfo, floatTypeInfo}, builtin_setLacunarity);
        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionSetPersistence, {this->fbmParametersTypeInfo, floatTypeInfo}, builtin_setPersistence);
        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionSetStartFrequency, {this->fbmParametersTypeInfo, floatTypeInfo}, builtin_setStartFrequency);
        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionSetNormalizeFBM, {this->fbmParametersTypeInfo, boolTypeInfo}, builtin_setNormalizeFBM);

        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorField1, {}, builtin_field1);
        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorField2, {}, builtin_field2);
        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorField3, {}, builtin_field3);

        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorField1, {floatTypeInfo}, builtin_field1FromFloat);

        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorPerlinNoise1, {}, builtin_perlinNoise1);
        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorPerlinNoise1, {integerTypeInfo}, builtin_perlinNoise1FromInteger);
        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorPerlinNoise1, {stringTypeInfo}, builtin_perlinNoise1FromString);

        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorPerlinNoise2, {}, builtin_perlinNoise2);
        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorPerlinNoise2, {integerTypeInfo}, builtin_perlinNoise2FromInteger);
        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorPerlinNoise2, {stringTypeInfo}, builtin_perlinNoise2FromString);

        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorPerlinNoise3, {}, builtin_perlinNoise3);
        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorPerlinNoise3, {integerTypeInfo}, builtin_perlinNoise3FromInteger);
        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorPerlinNoise3, {stringTypeInfo}, builtin_perlinNoise3FromString);

        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorValueNoise1, {}, builtin_valueNoise1);
        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorValueNoise1, {integerTypeInfo}, builtin_valueNoise1FromInteger);
        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorValueNoise1, {stringTypeInfo}, builtin_valueNoise1FromString);

        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorValueNoise2, {}, builtin_valueNoise2);
        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorValueNoise2, {integerTypeInfo}, builtin_valueNoise2FromInteger);
        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorValueNoise2, {stringTypeInfo}, builtin_valueNoise2FromString);

        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorValueNoise3, {}, builtin_valueNoise3);
        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorValueNoise3, {integerTypeInfo}, builtin_valueNoise3FromInteger);
        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorValueNoise3, {stringTypeInfo}, builtin_valueNoise3FromString);

        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorWhiteNoise1, {}, builtin_whiteNoise1);
        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorWhiteNoise1, {integerTypeInfo}, builtin_whiteNoise1FromInteger);
        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorWhiteNoise1, {stringTypeInfo}, builtin_whiteNoise1FromString);

        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorWhiteNoise2, {}, builtin_whiteNoise2);
        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorWhiteNoise2, {integerTypeInfo}, builtin_whiteNoise2FromInteger);
        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorWhiteNoise2, {stringTypeInfo}, builtin_whiteNoise2FromString);

        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorWhiteNoise3, {}, builtin_whiteNoise3);
        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorWhiteNoise3, {integerTypeInfo}, builtin_whiteNoise3FromInteger);
        this->runtime.FunctionsMod->DefineFunction(PLNames::ConstructorWhiteNoise3, {stringTypeInfo}, builtin_whiteNoise3FromString);

        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionSetWhiteNoiseScale, {this->whiteNoise1TypeInfo, floatTypeInfo}, builtin_setWhiteNoise1Scale);
        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionSetWhiteNoiseScale, {this->whiteNoise2TypeInfo, floatTypeInfo}, builtin_setWhiteNoise2Scale);
        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionSetWhiteNoiseScale, {this->whiteNoise3TypeInfo, floatTypeInfo}, builtin_setWhiteNoise3Scale);

        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionFBM, {this->field1TypeInfo, this->fbmParametersTypeInfo}, builtin_fbmField1);
        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionFBM, {this->field2TypeInfo, this->fbmParametersTypeInfo}, builtin_fbmField2);
        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionFBM, {this->field3TypeInfo, this->fbmParametersTypeInfo}, builtin_fbmField3);

        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionRidge, {this->field1TypeInfo}, builtin_ridgeField1);
        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionRidge, {this->field2TypeInfo}, builtin_ridgeField2);
        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionRidge, {this->field3TypeInfo}, builtin_ridgeField3);

        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionAbs, {this->field1TypeInfo}, builtin_absField1);
        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionAbs, {this->field2TypeInfo}, builtin_absField2);
        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionAbs, {this->field3TypeInfo}, builtin_absField3);

        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionPow, {this->field1TypeInfo, floatTypeInfo}, builtin_powField1);
        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionPow, {this->field2TypeInfo, floatTypeInfo}, builtin_powField2);
        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionPow, {this->field3TypeInfo, floatTypeInfo}, builtin_powField3);

        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionAdd, {this->field1TypeInfo, this->field1TypeInfo}, builtin_addFields1);
        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionAdd, {this->field2TypeInfo, this->field2TypeInfo}, builtin_addFields2);
        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionAdd, {this->field3TypeInfo, this->field3TypeInfo}, builtin_addFields3);

        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionMul, {this->field1TypeInfo, this->field1TypeInfo}, builtin_mulFields1);
        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionMul, {this->field2TypeInfo, this->field2TypeInfo}, builtin_mulFields2);
        this->runtime.FunctionsMod->DefineFunction(PLNames::FunctionMul, {this->field3TypeInfo, this->field3TypeInfo}, builtin_mulFields3);
    }

    PLTypeInfo *FieldsModule::GetFBMParametersTypeInfo() const
    {
        return this->fbmParametersTypeInfo;
    }

    PLTypeInfo *FieldsModule::GetFieldTypeInfo() const
    {
        return this->fieldTypeInfo;
    }
    PLTypeInfo *FieldsModule::GetField1TypeInfo() const
    {
        return this->field1TypeInfo;
    }
    PLTypeInfo *FieldsModule::GetField2TypeInfo() const
    {
        return this->field2TypeInfo;
    }
    PLTypeInfo *FieldsModule::GetField3TypeInfo() const
    {
        return this->field3TypeInfo;
    }

    PLTypeInfo *FieldsModule::GetWhiteNoise1TypeInfo() const
    {
        return this->whiteNoise1TypeInfo;
    }
    PLTypeInfo *FieldsModule::GetWhiteNoise2TypeInfo() const
    {
        return this->whiteNoise2TypeInfo;
    }
    PLTypeInfo *FieldsModule::GetWhiteNoise3TypeInfo() const
    {
        return this->whiteNoise3TypeInfo;
    }
}

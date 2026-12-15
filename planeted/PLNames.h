#ifndef PLANETED_PLNAMES_H
#define PLANETED_PLNAMES_H

namespace Planeted
{
    namespace PLNames
    {
        constexpr const char* KeywordTrue = "true";
        constexpr const char* KeywordFalse = "false";
        constexpr const char* KeywordOr = "or";
        constexpr const char* KeywordAnd = "and";
        constexpr const char* KeywordNot = "not";
        constexpr const char* KeywordNull = "null";
        constexpr const char* KeywordImport = "import";
        constexpr const char* KeywordReturn = "return";
        constexpr const char* KeywordFunc = "func";

        constexpr const char* FunctionAdd = "add";
        constexpr const char* FunctionSub = "sub";
        constexpr const char* FunctionMul = "mul";
        constexpr const char* FunctionDiv = "div";
        constexpr const char* FunctionNeg = "neg";

        constexpr const char* FunctionAbs = "abs";
        constexpr const char* FunctionPow = "pow";

        constexpr const char* FunctionEq = "eq";
        constexpr const char* FunctionNe = "ne";
        constexpr const char* FunctionGt = "gt";
        constexpr const char* FunctionLt = "lt";
        constexpr const char* FunctionGe = "ge";
        constexpr const char* FunctionLe = "le";

        constexpr const char* FunctionSetDebugFlag = "setDebugFlag";
        constexpr const char* FunctionLog = "log"; // rename; maybe print is better?
        constexpr const char* FunctionLoad = "load";
        constexpr const char* FunctionTypeof = "typeof";

        constexpr const char* FunctionSetSeed = "setSeed"; // rename to seed
        constexpr const char* FunctionRidge = "ridge";
        constexpr const char* FunctionFBM = "fbm";

        constexpr const char* FunctionDisplace = "displace";
        constexpr const char* FunctionSubdivide = "subdivide";
        constexpr const char* FunctionTessellate = "tessellate";
        constexpr const char* FunctionProjectToUnitSphere = "projectToUnitSphere"; // rename to normalize
        constexpr const char* FunctionCalculateNormals = "calculateNormals";

        constexpr const char* FunctionSetNumberOfOctaves = "setNumberOfOctaves";
        constexpr const char* FunctionSetLacunarity = "setLacunarity";
        constexpr const char* FunctionSetPersistence = "setPersistence";
        constexpr const char* FunctionSetStartFrequency = "setStartFrequency";
        constexpr const char* FunctionSetNormalizeFBM = "setNormalizeFBM";

        constexpr const char* FunctionSetWhiteNoiseScale = "setWhiteNoiseScale";

        constexpr const char* TypeBool = "bool";
        constexpr const char* TypeFBMParameters = "fbmParameters";
        constexpr const char* TypeField = "field";
        constexpr const char* TypeField1 = "field1";
        constexpr const char* TypeField2 = "field2";
        constexpr const char* TypeField3 = "field3";
        constexpr const char* TypeFloat = "float";
        constexpr const char* TypeInt = "int";
        constexpr const char* TypeMesh = "mesh";
        constexpr const char* TypeList = "list";
        constexpr const char* TypeString = "string";
        constexpr const char* TypeTuple = "tuple";
        constexpr const char* TypeWhiteNoise1 = "whiteNoise1";
        constexpr const char* TypeWhiteNoise2 = "whiteNoise2";
        constexpr const char* TypeWhiteNoise3 = "whiteNoise3";

        constexpr const char* ConstructorBool = "bool";
        constexpr const char* ConstructorFBMParameters = "fbmParameters";
        constexpr const char* ConstructorField1 = "field1";
        constexpr const char* ConstructorField2 = "field2";
        constexpr const char* ConstructorField3 = "field3";
        constexpr const char* ConstructorFloat = "float";
        constexpr const char* ConstructorInt = "int";
        constexpr const char* ConstructorMesh = "mesh";
        constexpr const char* ConstructorList = "list";
        constexpr const char* ConstructorString = "string";
        constexpr const char* ConstructorTuple = "tuple";

        constexpr const char* ConstructorPerlinNoise1 = "perlinNoise1";
        constexpr const char* ConstructorPerlinNoise2 = "perlinNoise2";
        constexpr const char* ConstructorPerlinNoise3 = "perlinNoise3";

        constexpr const char* ConstructorValueNoise1 = "valueNoise1";
        constexpr const char* ConstructorValueNoise2 = "valueNoise2";
        constexpr const char* ConstructorValueNoise3 = "valueNoise3";

        constexpr const char* ConstructorWhiteNoise1 = "whiteNoise1";
        constexpr const char* ConstructorWhiteNoise2 = "whiteNoise2";
        constexpr const char* ConstructorWhiteNoise3 = "whiteNoise3";
    }
}

#endif // PLNAMES_H

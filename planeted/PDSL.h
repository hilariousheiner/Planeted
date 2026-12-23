#ifndef PLANETED_PDSL_H
#define PLANETED_PDSL_H

#include <functional>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

#include "BooleansModule.h"
#include "BuiltinFunction.h"
#include "FieldsModule.h"
#include "FloatsModule.h"
#include "IntsModule.h"
#include "IOModule.h"
#include "ListsModule.h"
#include "MeshModule.h"
#include "OperatorsModule.h"
#include "PDSL_Ast.h"
#include "StringsModule.h"
#include "TuplesModule.h"
#include "Utils.h"
#include "VariablesModule.h"

#include "PDSL_Lexer.h"
#include "PDSL_Token.h"
#include "PDSL_Value.h"

/*
 * PDSL = planeted scripting language
 */

namespace Planeted
{
    class PDSL_Runtime;

    void PDSL_Run(const std::string &code, PDSL_Runtime &runtime);
    void PDSL_RunFile(const std::string &filename, PDSL_Runtime &runtime);

    Value PDSL_Load(const std::string &filename, PDSL_Runtime &runtime);

    class PDSL_Runtime
    {
    public:
        PDSL_Runtime();

        PLTypeInfo *DefineType(std::string name, ValueTypeEnum valueType, PLTypeInfo *baseType);
        PLTypeInfo *FindType(std::string name) const;
        PLTypeInfo *GetTypeInfo(const Value &value) const;

        void DeclareVariable(std::string name, std::string typeName, Value initializer);
        Value GetVariableValue(const std::string &name) const;
        void SetVariableValue(std::string name, Value value);

        void DefineIntrinsicFunction(std::string name, BuiltinFunction::BuiltinFunctionPtr fn);
        void DefineFunction(std::string name, const std::vector<PLTypeInfo*> &argumentTypes, BuiltinFunction::BuiltinFunctionPtr fn);
        void DefineFunction(std::string name, std::unique_ptr<IStatementASTNode> functionBody);

        Value CallFunction(std::string name, const std::vector<Value> &args);
        bool TryCallFunction(std::string name, const std::vector<Value> &args, Value &result);

        void DumpEnvironment();

        std::string ResolvePath(const std::string &filename) const;

        std::vector<std::string> FileStack;

        std::string OutPath;

        Value Result;
        bool DebugFlag = false;
        bool PrintTokensFlag = false;

        std::unique_ptr<VariablesModule> VariablesMod;

        std::unique_ptr<BooleansModule> BooleansMod;
        std::unique_ptr<FieldsModule> FieldsMod;
        std::unique_ptr<FloatsModule> FloatsMod;
        std::unique_ptr<IntsModule> IntsMod;
        std::unique_ptr<ListsModule> ListsMod;
        std::unique_ptr<MeshModule> MeshMod;
        std::unique_ptr<IOModule> IOMod;
        std::unique_ptr<OperatorsModule> OperatorsMod;
        std::unique_ptr<StringsModule> StringsMod;
        std::unique_ptr<TuplesModule> TuplesMod;

    private:
        std::unordered_map<std::string, PLTypeInfo*> typeInfoTable;

        std::unordered_map<std::string, Value> environment;

        std::unordered_map<std::string, BuiltinFunction::BuiltinFunctionPtr> intrinsicFunctionsTable;
        std::unordered_map<std::string, std::vector<std::unique_ptr<AFunction>>> functionsTable;
        AFunction *findMatchingFunction(const std::string name, const std::vector<Value> &arguments);
    };
}
#endif

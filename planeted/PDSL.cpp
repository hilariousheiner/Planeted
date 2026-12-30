#include "PDSL.h"

#include <memory>

#include "PDSL_Utils.h"
#include "PDSL_Parser.h"
#include "PLNames.h"
#include "PLTypeUtils.h"
#include "ListTokenStream.h"
#include "UserFunction.h"

namespace Planeted
{
    static Value intrinsic_setDebugFlag(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        PLUtils::ExpectArgsCount(args, 1, PLNames::FunctionSetDebugFlag);
        runtime.DebugFlag = args[0].GetBoolValue();
        return Value::Null();
    }
    static Value intrinsic_log(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        PLUtils::ExpectArgsCount(args, 1, PLNames::FunctionLog);
        std::cout << args[0].ToString() << "\n";
        return Value::Null();
    }
    static Value intrinsic_load(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        PLUtils::ExpectArgsCount(args, 1, PLNames::FunctionLoad);
        return PDSL_Load(args[0].ToString(), runtime);
    }

    PDSL_Runtime::PDSL_Runtime()
    {
        this->VariablesMod = std::make_unique<VariablesModule>(*this);
        this->FunctionsMod = std::make_unique<FunctionsModule>(*this);
        this->TypesMod = std::make_unique<TypesModule>(*this);
        this->OperatorsMod = std::make_unique<OperatorsModule>(*this);

        this->BooleansMod = std::make_unique<BooleansModule>(*this);
        this->FloatsMod = std::make_unique<FloatsModule>(*this);
        this->IntsMod = std::make_unique<IntsModule>(*this);
        this->StringsMod = std::make_unique<StringsModule>(*this);
        this->TuplesMod = std::make_unique<TuplesModule>(*this);
        this->ListsMod = std::make_unique<ListsModule>(*this);

        this->FunctionsMod->DefineIntrinsicFunction(PLNames::FunctionSetDebugFlag, intrinsic_setDebugFlag);
        this->FunctionsMod->DefineIntrinsicFunction(PLNames::FunctionLog, intrinsic_log);
        this->FunctionsMod->DefineIntrinsicFunction(PLNames::FunctionLoad, intrinsic_load);

        this->FieldsMod = std::make_unique<FieldsModule>(*this);
        this->MeshMod = std::make_unique<MeshModule>(*this);
        this->IOMod = std::make_unique<IOModule>(*this);
    }

    void PDSL_Runtime::PushScope()
    {
        this->VariablesMod->PushScope();
    }
    void PDSL_Runtime::PopScope()
    {
        this->VariablesMod->PopScope();
    }


    std::string PDSL_Runtime::ResolvePath(const std::string &filename) const
    {
        std::string current;

        if (!this->FileStack.empty())
        {
            current = FileStack.back();
        }

        // If no current file, treat as working directory case
        if (current.empty())
        {
            return filename;
        }

        // strip file name keep directory
        size_t pos = current.find_last_of("/\\");
        std::string dir = (pos == std::string::npos) ? "" : current.substr(0, pos + 1);

        return NormalizePath(dir + filename);
    }

    void PDSL_Run(const std::string &code, PDSL_Runtime &runtime)
    {
        Lexer lexer(code);
        std::vector<Token> tokens = lexer.Tokenize();

        if(runtime.PrintTokensFlag)
        {
            PrintTokens(tokens);
        }

        ListTokenStream tokenStream(tokens);
        Parser parser(tokenStream);
        StatementBlock ast = parser.Parse();
        ast.Execute(runtime);
    }

    void PDSL_RunFile(const std::string &filename, PDSL_Runtime &runtime)
    {
        std::string resolved = runtime.ResolvePath(filename);
        std::cout << "running file: " << resolved << "\n";

        runtime.FileStack.push_back(resolved);

        PDSL_Run(ReadFile(resolved), runtime);

        if(runtime.DebugFlag)
        {
            runtime.VariablesMod->DumpEnvironment();
        }

        runtime.FileStack.pop_back();
    }

    Value PDSL_Load(const std::string &filename, PDSL_Runtime &runtime)
    {
        PDSL_Runtime new_runtime;

        new_runtime.OutPath = runtime.OutPath;
        new_runtime.PrintTokensFlag = runtime.PrintTokensFlag;

        PDSL_RunFile(runtime.ResolvePath(filename), new_runtime);

        return new_runtime.Result;
    }
}

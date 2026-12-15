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

    static Value intrinsic_typeof(PDSL_Runtime &runtime, const std::vector<Value> &args)
    {
        PLUtils::ExpectArgsCount(args, 1, PLNames::FunctionTypeof);
        if(args[0].IsNull())
        {
            throw std::runtime_error("argument of typeof cannot be null!");
        }

        PLTypeInfo *typeInfo = runtime.GetTypeInfo(args[0]);
        if(typeInfo == nullptr)
        {
            throw std::runtime_error("couldn't determine type of value: " + args[0].ToString());
        }
        return Value(typeInfo->ToString());
    }

    PDSL_Runtime::PDSL_Runtime()
    {
        this->OperatorsMod = std::make_unique<OperatorsModule>(*this);

        this->BooleansMod = std::make_unique<BooleansModule>(*this);
        this->FloatsMod = std::make_unique<FloatsModule>(*this);
        this->IntsMod = std::make_unique<IntsModule>(*this);
        this->StringsMod = std::make_unique<StringsModule>(*this);
        this->TuplesMod = std::make_unique<TuplesModule>(*this);
        this->ListsMod = std::make_unique<ListsModule>(*this);

        this->DefineIntrinsicFunction(PLNames::FunctionSetDebugFlag, intrinsic_setDebugFlag);
        this->DefineIntrinsicFunction(PLNames::FunctionLog, intrinsic_log);
        this->DefineIntrinsicFunction(PLNames::FunctionLoad, intrinsic_load);
        this->DefineIntrinsicFunction(PLNames::FunctionTypeof, intrinsic_typeof);

        this->FieldsMod = std::make_unique<FieldsModule>(*this);
        this->MeshMod = std::make_unique<MeshModule>(*this);
        this->IOMod = std::make_unique<IOModule>(*this);
    }

    PLTypeInfo *PDSL_Runtime::DefineType(std::string name, ValueTypeEnum valueType, PLTypeInfo *baseType)
    {
        PLTypeInfo *result = new PLTypeInfo(name, valueType, baseType);

        this->typeInfoTable[name] = result;

        return result;
    }

    PLTypeInfo *PDSL_Runtime::FindType(std::string name) const
    {
        PLTypeInfo *result = nullptr;

        std::unordered_map<std::string, PLTypeInfo*>::const_iterator it = this->typeInfoTable.find(name);
        if(it != this->typeInfoTable.end())
        {
            result = it->second;
        }
        return result;
    }

    PLTypeInfo *PDSL_Runtime::GetTypeInfo(const Value &value) const
    {
        PLTypeInfo *result = nullptr;

        switch(value.GetValueType())
        {
        case ValueTypeEnum::Bool:
            return this->BooleansMod->GetBooleanTypeInfo();
            break;
        case ValueTypeEnum::FBMParameters:
            return this->FieldsMod->GetFBMParametersTypeInfo();
            break;
        case ValueTypeEnum::Field:
            {
                FieldValue fieldValue;
                if(PLUtils::TryAsField(value, fieldValue))
                {
                    result = fieldValue.GetTypeInfo(*this);
                }
            }
            break;
        case ValueTypeEnum::Float:
            return this->FloatsMod->GetFloatTypeInfo();
            break;
        case ValueTypeEnum::Int:
            return this->IntsMod->GetIntegerTypeInfo();
            break;
        case ValueTypeEnum::List:
            return this->ListsMod->GetListTypeInfo();
            break;
        case ValueTypeEnum::Mesh:
            return this->MeshMod->GetMeshTypeInfo();
            break;
        case ValueTypeEnum::String:
            result = this->StringsMod->GetStringTypeInfo();
            break;
        case ValueTypeEnum::Tuple:
            result = this->TuplesMod->GetTupleTypeInfo();
            break;
        default:
            break;
        }
        return result;
    }

    void PDSL_Runtime::DeclareVariable(std::string name, std::string typeName, Value initializer)
    {
        std::unordered_map<std::string, Value>::const_iterator it = this->environment.find(name);
        if(it != this->environment.end())
        {
            throw std::runtime_error("Redeclaration error: Variable " + name + " was already declared.");
        }

        PLTypeInfo *typeInfo = this->FindType(typeName);
        if(typeInfo == nullptr)
        {
            throw std::runtime_error("Error: " + typeName + " does not denote a type.");
        }

        if(initializer.IsNull())
        {
            initializer = this->CallFunction(typeName, {});
        }
        this->environment.insert({name, initializer});
    }

    void PDSL_Runtime::DeclareVariable(std::string name, Value initializer)
    {
        std::unordered_map<std::string, Value>::const_iterator it = this->environment.find(name);
        if(it != this->environment.end())
        {
            throw std::runtime_error("Redeclaration error: Variable " + name + " was already declared.");
        }
        this->environment.insert({name, initializer});
    }

    Value PDSL_Runtime::GetVariableValue(const std::string &name) const
    {
        std::unordered_map<std::string, Value>::const_iterator it = this->environment.find(name);
        if(it == this->environment.end())
        {
            throw std::runtime_error("Error: Use of undeclared variable: " + name + ".");
        }
        return it->second;
    }
    void PDSL_Runtime::SetVariableValue(std::string name, Value value)
    {
        std::unordered_map<std::string, Value>::const_iterator it = this->environment.find(name);
        if(it == this->environment.end())
        {
            this->DeclareVariable(name, value);
            //throw std::runtime_error("Cannot assign to undeclared variable " + name + ".");
        }
        else
        {
            this->environment[name] = value;
        }
    }

    void PDSL_Runtime::DefineIntrinsicFunction(std::string name, BuiltinFunction::BuiltinFunctionPtr fn)
    {
        this->intrinsicFunctionsTable[name] = fn;
    }

    void PDSL_Runtime::DefineFunction(std::string name, const std::vector<PLTypeInfo*> &argumentTypes, BuiltinFunction::BuiltinFunctionPtr fn)
    {
        this->functionsTable[name].push_back(std::make_unique<BuiltinFunction>(name, argumentTypes, fn));
    }
    void PDSL_Runtime::DefineFunction(std::string name, std::unique_ptr<IStatementASTNode> functionBody)
    {
        this->functionsTable[name].push_back(std::make_unique<UserFunction>(name, std::vector<PLTypeInfo*>{}, std::move(functionBody)));
    }

    bool PDSL_Runtime::TryCallFunction(std::string name, const std::vector<Value> &args, Value &result)
    {
        // try intrinsics first:
        auto it = this->intrinsicFunctionsTable.find(name);
        if(it != this->intrinsicFunctionsTable.end())
        {
            result = it->second(*this, args);
            return true;
        }

        // try other functions:
        AFunction *fn = this->findMatchingFunction(name, args);
        if(fn != nullptr)
        {
            result = fn->Call(*this, args);
            return true;
        }
        return false;
    }

    Value PDSL_Runtime::CallFunction(std::string name, const std::vector<Value> &args)
    {
        // try intrinsics first:
        auto it = this->intrinsicFunctionsTable.find(name);
        if(it != this->intrinsicFunctionsTable.end())
        {
            return it->second(*this, args);
        }

        // try other functions:
        AFunction *fn = this->findMatchingFunction(name, args);

        if(fn == nullptr)
        {
            throw std::runtime_error("Unknown function: " + name +
                                     "(" + PLTypeUtils::TypeInfoListToString(PLTypeUtils::ResolveTypes(*this, args))+")");
        }
        return fn->Call(*this, args);
    }

    AFunction *PDSL_Runtime::findMatchingFunction(const std::string name, const std::vector<Value> &arguments)
    {
        auto it = this->functionsTable.find(name);

        if (it == this->functionsTable.end())
        {
            return nullptr;
        }

        for (auto &fn : it->second)
        {
            if (fn->Matches(*this, arguments))
            {
                return fn.get();
            }
        }
        return nullptr;
    }

    void PDSL_Runtime::DumpEnvironment()
    {
        std::cout << "environment: \n";
        for(auto &v : this->environment)
        {
            std::cout << v.first << "\n";
        }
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
            runtime.DumpEnvironment();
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

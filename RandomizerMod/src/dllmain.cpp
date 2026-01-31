#include <Mod/CppUserModBase.hpp>
#include <DynamicOutput/DynamicOutput.hpp>
#include <Unreal/UObjectGlobals.hpp>
#include <Unreal/UObject.hpp>
#include <Unreal/Hooks.hpp>
#include <Unreal/FWorldContext.hpp>
#include <Unreal/CoreUObject/UObject/UnrealType.hpp>
#include <Unreal/Property/FEnumProperty.hpp>
#include <Unreal/World.hpp>
#include <Unreal/UEngine.hpp>

using namespace RC;
using namespace RC::Unreal;

static bool NewGame;
static UObject* Viewport;

class RandomizerMod : public RC::CppUserModBase
{
public:
    bool inited = false;
    UFunction* OpenLevel = nullptr;
    UFunction* AddToRazInventory = nullptr;
    UObject* BlueprintLibrary = nullptr;

    //static UObject* UpgradeManager;

    RandomizerMod() : CppUserModBase()
    {
        ModName = STR("RandomizerMod");
        ModVersion = STR("1.0");
        ModDescription = STR("Psychonauts 2 Randomizer Mod");
        ModAuthors = STR("Adam Roller");
        // Do not change this unless you want to target a UE4SS version
        // other than the one you're currently building with somehow.
        //ModIntendedSDKVersion = STR("2.6");
        
        Output::send<LogLevel::Verbose>(STR("RandomizerMod says hello\n"));
        //UpgradeManager = nullptr;
        NewGame = false;
        Viewport = nullptr;
    }

    ~RandomizerMod() override
    {
    }

    static void EngineTickPreCallback(UEngine* Engine, float DeltaSeconds)
    {
        if (Viewport == nullptr)
        {
            auto ViewportProperty = Engine->GetValuePtrByPropertyNameInChain<UObject*>(STR("GameViewport"));
            if (ViewportProperty == nullptr)
            {
                Output::send<LogLevel::Verbose>(STR("Couldn't get Engine's Viewport property\n"));
                return;
            }
            if (*ViewportProperty == nullptr)
            {
                Output::send<LogLevel::Verbose>(STR("Couldn't get Engine's Viewport property deref\n"));
                return;
            }
            Viewport = (*ViewportProperty);
            UWorld* ViewportWorld = Viewport->GetWorld();
            if (ViewportWorld == nullptr)
            {
                Output::send<LogLevel::Verbose>(STR("Viewport's World is null\n"));
                return;
            }
            Output::send<LogLevel::Verbose>(STR("Viewport's World exists!\n"));
            Output::send<LogLevel::Verbose>(STR("World name: {}\n"), ViewportWorld->GetFullName());
            return;
        }
        return;
    }

    static void OpenLevelHookPre(UnrealScriptFunctionCallableContext& Context, void* CustomData)
    {
        // Check LoadingLevel Parameter for NewGame value indicating start of a new game load
        void* LoadingLevelPropertyVoid = Context.TheStack.Node()->GetPropertyByNameInChain(STR("LoadingLevel"));
        auto* TypedLoadingLevelProperty = static_cast<FEnumProperty*>(LoadingLevelPropertyVoid);
        auto* LoadingLevelValue = TypedLoadingLevelProperty->ContainerPtrToValuePtr<int8>(Context.TheStack.Locals());
        Output::send<LogLevel::Verbose>(STR("Enum as int: {:016X}\n"), reinterpret_cast<UPTRINT>(ToRawPtr(TypedLoadingLevelProperty->GetEnum())));
        Output::send<LogLevel::Verbose>(STR("LoadingLevelValue deref [{}]\n"), *LoadingLevelValue);
        Output::send<LogLevel::Verbose>(STR("Attempt to find enum name: {}\n"), TypedLoadingLevelProperty->GetEnum()->GetNameByValue(*LoadingLevelValue).ToString());

        FName NewGameEnumName = FName(STR("FLoadingLevel::NewGame"), FNAME_Add);
        if (TypedLoadingLevelProperty->GetEnum()->GetNameByValue(*LoadingLevelValue).ToString().compare(NewGameEnumName.ToString()))
        {
            Output::send<LogLevel::Verbose>(STR("New Game Load detected!\n"));
            NewGame = true;
        }
        
        // Get Level OutParam - need to replace this with our destination level
        auto LevelProperty = Context.TheStack.Node()->GetPropertyByNameInChain(STR("Level"));
        auto LevelValuePtr = FindOutParamValueAddress(Context.TheStack, LevelProperty);
        FSoftObjectPtr* LevelValue = static_cast<FSoftObjectPtr*>(LevelValuePtr);
        Output::send<LogLevel::Verbose>(STR("Level AssetPathName: {}\n"), LevelValue->ObjectID.AssetPathName.ToString());
        Output::send<LogLevel::Verbose>(STR("Level SubPathString: {}\n"), LevelValue->ObjectID.SubPathString.GetCharArray());
        // Replace the Level Value
        FName HQINAssetPathName = FName(STR("/Game/Maps/HQIN/HQIN.HQIN"));
        LevelValue->ObjectID.AssetPathName = HQINAssetPathName;

        return;
    }

    static void OpenLevelHookPost(UnrealScriptFunctionCallableContext& Context, void* CustomData)
    {
        return;
    }

    auto on_update() -> void override
    {
        // Wait for init
        if (!inited)
        {
            return;
        }

        // Wait for function references to be valid
        if (OpenLevel == nullptr)
        {
            OpenLevel = UObjectGlobals::StaticFindObject<UFunction*>(nullptr, nullptr, STR("/Script/Psychonauts2.P2BlueprintLibrary:P2OpenLevel"));
            if (OpenLevel != nullptr)
            {
                Output::send<LogLevel::Verbose>(STR("Found OpenLevel\n"));
                std::pair<int, int> CompleteQuestNewHookIDs = UObjectGlobals::RegisterHook(OpenLevel, OpenLevelHookPre, OpenLevelHookPost, nullptr);
            }
        }

        if (BlueprintLibrary == nullptr)
        {
            BlueprintLibrary = UObjectGlobals::StaticFindObject<UObject*>(nullptr, nullptr, STR("/Script/Psychonauts2.Default__P2BlueprintLibrary"));
            if (BlueprintLibrary != nullptr)
            {
                Output::send<LogLevel::Verbose>(STR("Found BlueprintLibrary\n"));
                Output::send<LogLevel::Verbose>(STR("BlueprintLibrary: {}\n"), BlueprintLibrary->GetFullName());
            }
        }

        if (BlueprintLibrary != nullptr)
        {
            if (AddToRazInventory == nullptr)
            {
                auto AddToRazInventoryName = FName(STR("AddToRazInventory"), FNAME_Add);
                AddToRazInventory = BlueprintLibrary->GetFunctionByName(AddToRazInventoryName);
            }
        }

        if (NewGame)
        {
        }

        return;
    }

    auto on_unreal_init() -> void override
    {
        inited = true;
        // You are allowed to use the 'Unreal' namespace in this function and anywhere else after this function has fired.
        auto Object = UObjectGlobals::StaticFindObject<UObject*>(nullptr, nullptr, STR("/Script/CoreUObject.Object"));
        Output::send<LogLevel::Verbose>(STR("Object Name: {}\n"), Object->GetFullName());
        Hook::RegisterEngineTickPreCallback(EngineTickPreCallback);
    }   
    
};

#define RANDOMIZER_MOD_API __declspec(dllexport)
extern "C"
{
    RANDOMIZER_MOD_API RC::CppUserModBase* start_mod()
    {
        return new RandomizerMod();
    }

    RANDOMIZER_MOD_API void uninstall_mod(RC::CppUserModBase* mod)
    {
        delete mod;
    }
}





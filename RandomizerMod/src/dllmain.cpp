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
#include <UE4SSProgram.hpp>

#include <quests.hpp>
#include <blueprintlibrary.hpp>

using namespace RC;
using namespace RC::Unreal;

static bool new_game_;
static bool ready_for_quests_;
static UObject* viewport_;

class RandomizerMod : public RC::CppUserModBase
{
public:
    P2MOD::Quests* quests_ = nullptr;
    P2MOD::BlueprintLibrary* blueprint_lib_ = nullptr;

    bool inited = false;
    UFunction* f_open_level = nullptr;
    std::pair<int, int> open_level_hook_ids_;

    RandomizerMod() : CppUserModBase()
    {
        ModName = STR("RandomizerMod");
        ModVersion = STR("1.0");
        ModDescription = STR("Psychonauts 2 Randomizer Mod");
        ModAuthors = STR("Adam Roller");
        // Do not change this unless you want to target a UE4SS version
        // other than the one you're currently building with somehow.
        //ModIntendedSDKVersion = STR("2.6");

        register_tab(STR("RandomizerTab"), TabRenderFunction);
        
        Output::send<LogLevel::Verbose>(STR("RandomizerMod says hello\n"));
        new_game_ = false;
        ready_for_quests_ = false;
        viewport_ = nullptr;
    }

    ~RandomizerMod() override
    {
    }

    /*****************************************************
    *   Hook Functions
    ******************************************************/

    static void EngineTickPreCallback(UEngine* Engine, float DeltaSeconds)
    {
        if (viewport_ == nullptr)
        {
            auto viewport_property = Engine->GetValuePtrByPropertyNameInChain<UObject*>(STR("GameViewport"));
            if (viewport_property == nullptr)
            {
                Output::send<LogLevel::Verbose>(STR("Couldn't get Engine's Viewport property\n"));
                return;
            }
            if (*viewport_property == nullptr)
            {
                Output::send<LogLevel::Verbose>(STR("Couldn't get Engine's Viewport property deref\n"));
                return;
            }
            viewport_ = (*viewport_property);
            return;
        }
        return;
    }

    static void BeginPlayPostCallback(AActor* Context)
    {
        if (!new_game_) {
            return;
        }
        //Output::send<LogLevel::Verbose>(STR("[BeginPlayPostCallback]: {}\n"), Context->GetFullName());
        //Output::send<LogLevel::Verbose>(STR("[BeginPlayPostCallback]: {}\n"), Context->GetFName().ToString());
        //Output::send<LogLevel::Verbose>(STR("[BeginPlayPostCallback]: {}\n"), Context->GetClassPrivate()->GetName());
        if (Context->GetClassPrivate()->GetName() == STR("HQIN_WRLD_ACT1_C")) {
            Output::send<LogLevel::Verbose>(STR("[BeginPlayPostCallback]: {}\n"), Context->GetClassPrivate()->GetName());
            ready_for_quests_ = true;
        }
        if (Context->GetClassPrivate()->GetName() == STR("RazCharacter_C")) {
            Output::send<LogLevel::Verbose>(STR("[BeginPlayPostCallback]: {}\n"), Context->GetClassPrivate()->GetName());
        }
        return;
    }

    static void EndPlayPreCallback(AActor* Context, EEndPlayReason reason)
    {
        //Output::send<LogLevel::Verbose>(STR("[EndPlayPreCallback]: {}\n"), Context->GetFullName());
        //Output::send<LogLevel::Verbose>(STR("[EndPlayPreCallback]: {}\n"), Context->GetFName().ToString());
        //Output::send<LogLevel::Verbose>(STR("[EndPlayPreCallback]: {}\n"), Context->GetClassPrivate()->GetName());
        if (Context->GetPathName() == STR("/Game/Maps/Loading/Loading_NewGame.Loading_NewGame:PersistentLevel.P2WorldSettings")) {
            ready_for_quests_ = true;
        }
        return;
    }

    static void OpenLevelHookPre(UnrealScriptFunctionCallableContext& Context, void* CustomData)
    {
        /*
        // Check LoadingLevel Parameter for NewGame value indicating start of a new game load
        void* LoadingLevelPropertyVoid = Context.TheStack.Node()->GetPropertyByNameInChain(STR("LoadingLevel"));
        auto* TypedLoadingLevelProperty = static_cast<FEnumProperty*>(LoadingLevelPropertyVoid);
        auto* LoadingLevelValue = TypedLoadingLevelProperty->ContainerPtrToValuePtr<int8>(Context.TheStack.Locals());

        FName NewGameEnumName = FName(STR("FLoadingLevel::NewGame"), FNAME_Add);
        if (TypedLoadingLevelProperty->GetEnum()->GetNameByValue(*LoadingLevelValue).ToString().compare(NewGameEnumName.ToString()))
        {
            Output::send<LogLevel::Verbose>(STR("New Game Load detected!\n"));
            new_game_ = true;
            // Get Level OutParam - need to replace this with our destination level
            auto LevelProperty = Context.TheStack.Node()->GetPropertyByNameInChain(STR("Level"));
            auto LevelValuePtr = FindOutParamValueAddress(Context.TheStack, LevelProperty);
            FSoftObjectPtr* LevelValue = static_cast<FSoftObjectPtr*>(LevelValuePtr);
            Output::send<LogLevel::Verbose>(STR("Level AssetPathName: {}\n"), LevelValue->ObjectID.AssetPathName.ToString());
            Output::send<LogLevel::Verbose>(STR("Level SubPathString: {}\n"), LevelValue->ObjectID.SubPathString.GetCharArray());
            // Replace the Level Value
            //FName HQINAssetPathName = FName(STR("/Game/Maps/HQIN/HQIN.HQIN"));
            //LevelValue->ObjectID.AssetPathName = HQINAssetPathName;
            //FName QUARAssetPathName = FName(STR("/Game/Maps/QUAR/QUAR.QUAR"));
            //LevelValue->ObjectID.AssetPathName = QUARAssetPathName;
        }
        */

        Output::send<LogLevel::Verbose>(STR("\n\nOpenLevelHookPre\n"));
        LogOpenLevelParameters(Context);

        return;
    }

    static void OpenLevelHookPost(UnrealScriptFunctionCallableContext& Context, void* CustomData)
    {
        Output::send<LogLevel::Verbose>(STR("\n\nOpenLevelHookPost\n"));
        LogOpenLevelParameters(Context);
        return;
    }

    /*****************************************************
    *   Core UE4SS Functions
    ******************************************************/

    auto on_unreal_init() -> void override
    {
        inited = true;
        Hook::RegisterEngineTickPreCallback(EngineTickPreCallback);
        //Hook::RegisterBeginPlayPostCallback(BeginPlayPostCallback);
        //Hook::RegisterEndPlayPreCallback(EndPlayPreCallback);
        quests_ = new P2MOD::Quests();
        blueprint_lib_ = new P2MOD::BlueprintLibrary();
    }

    auto on_update() -> void override
    {
        // Wait for init
        if (!inited) {
            return;
        }

        // Wait for function references to be valid
        if (f_open_level == nullptr && !ready_for_quests_)
        {
            f_open_level = UObjectGlobals::StaticFindObject<UFunction*>(nullptr, nullptr, STR("/Script/Psychonauts2.P2BlueprintLibrary:P2OpenLevel"));
            if (f_open_level != nullptr)
            {
                Output::send<LogLevel::Verbose>(STR("Found OpenLevel\n"));
                open_level_hook_ids_ = UObjectGlobals::RegisterHook(f_open_level, OpenLevelHookPre, OpenLevelHookPost, nullptr);
            }
        }

        if (!quests_->AreQuestsFound()) {
            quests_->FindAllQuests();
        }

        if (blueprint_lib_->IsLibraryFound()) {
            if (!blueprint_lib_->AreFunctionsFound()) {
                blueprint_lib_->FindFunctions();
            }
        } else {
            blueprint_lib_->FindLibrary();
        }

        if (new_game_ && ready_for_quests_) {
            UObject* persistent_level = GetCurrentPersistentLevel();
            // Get the LevelScriptActor from the persistent level
            if (persistent_level == nullptr) {
                return;
            }
            auto level_script_actor = persistent_level->GetValuePtrByPropertyNameInChain<UObject*>(STR("LevelScriptActor"));
            
            if (persistent_level->GetPathName() != STR("/Game/Maps/HQIN/HQIN.HQIN:PersistentLevel")) {
                //Output::send<LogLevel::Verbose>(STR("Waiting For PersistenLevel!\n"));
                return;
            }
          
            if (blueprint_lib_->AreFunctionsFound() && quests_->AreQuestsFound() && level_script_actor != nullptr) {
                if (blueprint_lib_->GetQuestStatus(persistent_level, quests_->GetQuestByShortName(L"TailLoboto")) == 2) {
                    // Complete Quests
                    /*
                    Output::send<LogLevel::Verbose>(STR("\n\nPrinting All Quest Statuses\n"));
                    quests_->PrintAllQuestStatuses(persistent_level, blueprint_lib_);
                    Output::send<LogLevel::Verbose>(STR("Completing Quests\n"));
                    quests_->CompleteAllLoboQuests(*level_script_actor, blueprint_lib_);
                    blueprint_lib_->CompleteQuest(*level_script_actor, quests_->GetQuestByShortName(L"CheckinFrontDesk"));
                    //quests_->CompleteEarlyHQINQuests(*level_script_actor, blueprint_lib_);
                    Output::send<LogLevel::Verbose>(STR("\n\nPrinting All Quest Statuses\n"));
                    quests_->PrintAllQuestStatuses(persistent_level, blueprint_lib_);
                    // Enable TK
                    Output::send<LogLevel::Verbose>(STR("Enabling TK\n"));
                    blueprint_lib_->UnlockRazAbility(*level_script_actor, 0);
                    // Enable radial Menu
                    Output::send<LogLevel::Verbose>(STR("Giving Radial Menu\n"));
                    UObject* radial_menu_item = UObjectGlobals::StaticFindObject(nullptr, nullptr, STR("/Game/Characters/Raz/Abilities/INV_AbilityRadialMenu.INV_AbilityRadialMenu"));
                    if (radial_menu_item == nullptr) {
                        Output::send<LogLevel::Warning>(STR("Couldn't find objects for granting radial menu\n"));
                    }
                    else {
                        blueprint_lib_->AddToRazInventory(*level_script_actor, radial_menu_item, 1);
                    }
                    */
                    new_game_ = false;
                    UObjectGlobals::UnregisterHook(STR("/Script/Psychonauts2.P2BlueprintLibrary:P2OpenLevel"), open_level_hook_ids_);
                    Output::send<LogLevel::Verbose>(STR("Done with Newgame\n"));
                }
            } else {
                if (!blueprint_lib_->AreFunctionsFound()) {
                    Output::send<LogLevel::Verbose>(STR("Blueprint functions not found\n"));
                }
                if (!quests_->AreQuestsFound()) {
                    Output::send<LogLevel::Verbose>(STR("Quests not found\n"));
                }
                if (persistent_level == nullptr) {
                    Output::send<LogLevel::Verbose>(STR("LevelScriptActor is null\n"));
                }
            }
        }

        return;
    }

    /*****************************************************
    *   Helper Functions
    ******************************************************/
    
    UObject* GetCurrentPersistentLevel()
    {
        // Viewport has to be set before this function
        if (viewport_ == nullptr)
        {
            Output::send<LogLevel::Warning>(STR("[GetCurrentPersistentLevel]: Viewport null!"));
            return nullptr;
        }
        // Get the World
        auto world = viewport_->GetWorld();
        if (world == nullptr)
        {
            Output::send<LogLevel::Verbose>(STR("[GetCurrentPersistentLevel]: Viewport's World is null"));
            return nullptr;
        }
        // Get the PersistentLevel from the World
        auto PersistentLevelPtr = world->GetValuePtrByPropertyNameInChain<UObject*>(STR("PersistentLevel"));
        if (PersistentLevelPtr == nullptr)
        {
            Output::send<LogLevel::Verbose>(STR("[GetCurrentPersistentLevel]: Property Value Ptr World's PersistentLevel is null"));
            return nullptr;
        }

        return *PersistentLevelPtr;
    }

    void LogQuestConditionals() {
        // Get list of all P2Condition_QuestStatus
        std::vector<UObject*> quest_status_list;
        UObjectGlobals::FindAllOf(STR("P2Condition_QuestStatus"), quest_status_list);
        for (auto it : quest_status_list) {
            if (it == nullptr) {
                Output::send<LogLevel::Verbose>(STR("[LogQuestConditionals]: Null quest condition\n"));
                continue;
            }
            auto m_quest_void = it->GetValuePtrByPropertyNameInChain(STR("m_rQuest"));
            FSoftObjectPtr* m_quest_soft = static_cast<FSoftObjectPtr*>(m_quest_void);
            auto quest_status_enum_property = static_cast<FEnumProperty*>(it->GetPropertyByNameInChain(STR("m_eQuestStatus")));
            auto quest_status_value = quest_status_enum_property->ContainerPtrToValuePtr<int8>(it);
            Output::send<LogLevel::Verbose>(STR("[LogQuestConditionals]:Conditional FullName: {}\n"), it->GetFullName());
            Output::send<LogLevel::Verbose>(STR("[LogQuestConditionals]:\tQuest AssetPath: {}\n"), m_quest_soft->ObjectID.AssetPathName.ToString());
            Output::send<LogLevel::Verbose>(STR("[LogQuestConditionals]:\tQuest AssetSubPath: {}\n"), m_quest_soft->ObjectID.SubPathString.GetCharArray());
            Output::send<LogLevel::Verbose>(STR("[LogQuestConditionals]:\t\tQuest Status: {}\n"), quest_status_enum_property->GetEnum()->GetNameByValue(*quest_status_value).ToString());
        }
    }

    static void LogOpenLevelParameters(UnrealScriptFunctionCallableContext& Context) {
        Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:Start\n"));
        // WorldContext
        /*
        auto world_context_value = Context.TheStack.Node()->GetValuePtrByPropertyNameInChain<UObject*>(STR("WorldContext"));
        if (world_context_value != nullptr) {
            if (*world_context_value != nullptr) {
                Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:WorldContext: {}\n"), (*world_context_value)->GetFullName());
            }
            else {
                Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:WorldContext deref is null\n"));
            }
        }
        else {
            Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:WorldContext pointer is null\n"));
        }
        */
        // Level
        auto level_property = Context.TheStack.Node()->GetPropertyByNameInChain(STR("Level"));
        auto level_value_void = FindOutParamValueAddress(Context.TheStack, level_property);
        FSoftObjectPtr* level_property_soft = static_cast<FSoftObjectPtr*>(level_value_void);
        if (level_property_soft != nullptr) {
            Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:Level.ObjectID.AssetPathName: {}\n"), level_property_soft->ObjectID.AssetPathName.ToString());
            Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:Level.ObjectID.SubPathString: {}\n"), level_property_soft->ObjectID.SubPathString.GetCharArray());
            Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:Level.TagAtLastTest: {}\n"), level_property_soft->TagAtLastTest);
            if (level_property_soft->WeakPtr.Get() != nullptr) {
                if (level_property_soft->WeakPtr.Get()->GetClassPrivate() != nullptr) {
                    Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:Level UWorld Object Class: {}\n"), level_property_soft->WeakPtr.Get()->GetClassPrivate()->GetFullName());
                }
                else {
                    Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:Level UWorld Object Class is null\n"));
                }
            }
            else {
                Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:Level.WeakPtr.Get() is null\n"));
            }
        }
        else {
            Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:Level Pointer to SofObjectPtr is null\n"));
        }

        // CutscenesToPreload
        auto cutscenes_to_preload_property = static_cast<FStructProperty*>(Context.TheStack.Node()->GetPropertyByNameInChain(STR("CutscenesToPreload")));
        UStruct* cutscenes_to_preload_struct = cutscenes_to_preload_property->GetStruct();
        auto cutscenes_to_preload_value = FindOutParamValueAddress(Context.TheStack, cutscenes_to_preload_property);
        if (cutscenes_to_preload_value != nullptr) {
            FArrayProperty* m_cutscenes_property = static_cast<FArrayProperty*>(cutscenes_to_preload_struct->GetPropertyByNameInChain(STR("m_Cutscenes")));
            auto m_cutscenes_void = m_cutscenes_property->ContainerPtrToValuePtr<void*>(cutscenes_to_preload_value);
            if (m_cutscenes_void != nullptr) {
                if (*m_cutscenes_void != nullptr) {
                    Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:CutscenesToPreload.m_Cutscenes array is not null\n"));
                }
                else {
                    Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:CutscenesToPreload.m_Cutscenes is null\n"));
                }
            }
            else {
                Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:CutscenesToPreload.m_Cutscenes ptr is null\n"));
            }
        }
        else {
            Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:CutscenesToPreload ptr is null\n"));
        }

        // DestinationPlayerStart
        auto destination_property = Context.TheStack.Node()->GetPropertyByNameInChain(STR("DestinationPlayerStart"));
        auto destination_value_void = FindOutParamValueAddress(Context.TheStack, destination_property);
        FSoftObjectPtr* destination_property_soft = static_cast<FSoftObjectPtr*>(destination_value_void);
        if (destination_property_soft != nullptr) {
            Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:DestinationPlayerStart.ObjectID.AssetPathName: {}\n"), destination_property_soft->ObjectID.AssetPathName.ToString());
            Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:DestinationPlayerStart.ObjectID.SubPathString: {}\n"), destination_property_soft->ObjectID.SubPathString.GetCharArray());
            Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:DestinationPlayerStart.TagAtLastTest: {}\n"), destination_property_soft->TagAtLastTest);
            if (destination_property_soft->WeakPtr.Get() != nullptr) {
                if (destination_property_soft->WeakPtr.Get()->GetClassPrivate() != nullptr) {
                    Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:DestinationPlayerStart inner Object Class: {}\n"), destination_property_soft->WeakPtr.Get()->GetClassPrivate()->GetFullName());
                }
                else {
                    Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:DestinationPlayerStart inner Object Class is null\n"));
                }
            }
            else {
                Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:DestinationPlayerStart.WeakPtr.Get() is null\n"));
            }
        }
        else {
            Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:DestinationPlayerStart Pointer to SofObjectPtr is null\n"));
        }

        // FadeParams
        auto fade_params_property = Context.TheStack.Node()->GetPropertyByNameInChain(STR("FadeParams"));
        auto fade_params_value_void = FindOutParamValueAddress(Context.TheStack, fade_params_property);
        FSoftObjectPtr* fade_params_property_soft = static_cast<FSoftObjectPtr*>(fade_params_value_void);
        if (fade_params_property_soft != nullptr) {
            Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:FadeParams.ObjectID.AssetPathName: {}\n"), fade_params_property_soft->ObjectID.AssetPathName.ToString());
            Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:FadeParams.ObjectID.SubPathString: {}\n"), fade_params_property_soft->ObjectID.SubPathString.GetCharArray());
            Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:FadeParams.TagAtLastTest: {}\n"), fade_params_property_soft->TagAtLastTest);
            if (fade_params_property_soft->WeakPtr.Get() != nullptr) {
                if (fade_params_property_soft->WeakPtr.Get()->GetClassPrivate() != nullptr) {
                    Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:FadeParams inner Object Class: {}\n"), fade_params_property_soft->WeakPtr.Get()->GetClassPrivate()->GetFullName());
                }
                else {
                    Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:FadeParams inner Object Class is null\n"));
                }
            }
            else {
                Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:FadeParams.WeakPtr.Get() is null\n"));
            }
        }
        else {
            Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:DestinationPlayerStart Pointer to SofObjectPtr is null\n"));
        }

        // bOverrideLoadingLevel
        auto override_loading_level = static_cast<bool*>(Context.TheStack.Node()->GetValuePtrByPropertyNameInChain(STR("bOverrideLoadingLevel")));
        if (override_loading_level != nullptr) {
            Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:bOverrideLoadingLevel is {}\n"), *override_loading_level);
        }
        else {
            Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:bOverrideLoadingLevel pointer is null\n"));
        }

        // LoadingLevel
        auto loading_level_property = Context.TheStack.Node()->GetPropertyByNameInChain(STR("LoadingLevel"));
        auto loading_level_enum_property = static_cast<FEnumProperty*>(loading_level_property);
        auto loading_level_value = loading_level_enum_property->ContainerPtrToValuePtr<int8>(Context.TheStack.Locals());
        if (loading_level_value != nullptr) {
            Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:LoadingLevel is {}\n"), loading_level_enum_property->GetEnum()->GetNameByValue(*loading_level_value).ToString());
        }
        else {
            Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:LoadingLevel pointer is null\n"));
        }

        // bSaveGame
        auto save_game = static_cast<bool*>(Context.TheStack.Node()->GetValuePtrByPropertyNameInChain(STR("bSaveGame")));
        if (save_game != nullptr) {
            Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:bSaveGame is {}\n"), *save_game);
        }
        else {
            Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:bSaveGame pointer is null\n"));
        }

        // SaveAutoBackupName
        auto save_name = static_cast<FString*>(Context.TheStack.Node()->GetValuePtrByPropertyNameInChain(STR("bSaveAutoBackupName")));
        if (save_name != nullptr) {
            Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:bSaveAutoBackupName is {}\n"), save_name->GetCharArray());
        }
        else {
            Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:bSaveAutoBackupName pointer is null\n"));
        }

        // bRestoreRazToFullHealth
        auto restore_raz = static_cast<bool*>(Context.TheStack.Node()->GetValuePtrByPropertyNameInChain(STR("bRestoreRazToFullHealth")));
        if (restore_raz != nullptr) {
            Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:bRestoreRazToFullHealth is {}\n"), *restore_raz);
        }
        else {
            Output::send<LogLevel::Verbose>(STR("[LogOpenLevelParameters]:bRestoreRazToFullHealth pointer is null\n"));
        }
    }


    /*****************************************************
    *   IMGUI Tab Functions
    ******************************************************/
    auto on_ui_init() -> void override {
        UE4SS_ENABLE_IMGUI()
    }

    static std::string WstrToUtf8(const std::wstring& str) {
        std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
        return converter.to_bytes(str);
    }

    static void TabRenderFunction(CppUserModBase* instance) {
        auto mod = dynamic_cast<RandomizerMod*>(instance);
        auto level_script_actor = mod->GetCurrentPersistentLevel()->GetValuePtrByPropertyNameInChain<UObject*>(STR("LevelScriptActor"));
        std::vector<std::wstring> q_name_list = mod->quests_->GetQuestNames();
        // Target Quest Combo
        static int selected_target_idx = 0;
        std::wstring target_preview = q_name_list.at(selected_target_idx);
        if (ImGui::BeginCombo("Target Quest", WstrToUtf8(target_preview.c_str()).c_str())) {
            for (int i = 0; i < q_name_list.size(); i++) {
                const bool is_selected = (selected_target_idx == i);
                if (ImGui::Selectable(WstrToUtf8(q_name_list.at(i)).c_str(), is_selected)) {
                    selected_target_idx = i;
                }

                if (is_selected) {
                    ImGui::SetItemDefaultFocus();
                }
            }
            ImGui::EndCombo();
        }
        // Complete Target Quest Button
        if (ImGui::Button("Complete Target Quest")) {
            mod->blueprint_lib_->CompleteQuest(*level_script_actor, mod->quests_->GetQuestByShortName(q_name_list.at(selected_target_idx)));
            mod->quests_->PrintAllQuestStatuses(*level_script_actor, mod->blueprint_lib_);
        }
        // Complete Lobo Button
        if (ImGui::Button("Complete Lobo Quests")) {
            mod->quests_->CompleteAllLoboQuests(*level_script_actor, mod->blueprint_lib_);
            mod->quests_->PrintAllQuestStatuses(*level_script_actor, mod->blueprint_lib_);
        }
        // Complete Checkin Button
        if (ImGui::Button("Complete Checkin Quest")) {
            mod->blueprint_lib_->CompleteQuest(*level_script_actor, mod->quests_->GetQuestByShortName(L"CheckinFrontDesk"));
            mod->quests_->PrintAllQuestStatuses(*level_script_actor, mod->blueprint_lib_);
        }
        // Load HQIN Button
        if (ImGui::Button("OpenLevel HQIN")) {
            mod->blueprint_lib_->OpenLevel(*level_script_actor, L"/Game/Maps/HQIN/HQIN.HQIN", L"/Game/Gameplay/StartPoints/HQIN/START_HQIN_Default.START_HQIN_Default");
        }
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





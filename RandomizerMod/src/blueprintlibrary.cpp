#include <blueprintlibrary.hpp>

#include <Mod/CppUserModBase.hpp>
#include <Unreal/CoreUObject/UObject/UnrealType.hpp>
#include <Unreal/Property/FEnumProperty.hpp>

using namespace P2MOD;
using namespace RC::Unreal;

BlueprintLibrary::BlueprintLibrary() {
	this->blueprint_library_ = nullptr;
	this->complete_quest_new_ = nullptr;
	this->get_quest_status_ = nullptr;
	this->debug_advance_to_quest_ = nullptr;
	this->open_level_ = nullptr;
	this->add_to_raz_inventory_ = nullptr;
}

void BlueprintLibrary::FindLibrary() {
    this->blueprint_library_ = UObjectGlobals::StaticFindObject<UObject*>(nullptr, nullptr, STR("/Script/Psychonauts2.Default__P2BlueprintLibrary"));
}

void BlueprintLibrary::FindFunctions() {
	if (this->blueprint_library_ == nullptr) {
		Output::send<LogLevel::Warning>(STR("[BlueprintLibrary::FindFunctions]: Called with null library pointer\n"));
		return;
	}
	if (this->complete_quest_new_ == nullptr) {
		this->complete_quest_new_ = this->blueprint_library_->GetFunctionByNameInChain(STR("CompleteQuestNew"));
	}
	if (this->get_quest_status_ == nullptr) {
		this->get_quest_status_ = this->blueprint_library_->GetFunctionByNameInChain(STR("GetQuestStatus"));
	}
	if (this->debug_advance_to_quest_ == nullptr) {
		this->debug_advance_to_quest_ = this->blueprint_library_->GetFunctionByNameInChain(STR("DebugAdvanceToQuest"));
	}
	if (this->open_level_ == nullptr) {
		this->open_level_ = this->blueprint_library_->GetFunctionByNameInChain(STR("P2OpenLevel"));
	}
	if (this->add_to_raz_inventory_ == nullptr) {
		this->add_to_raz_inventory_ = this->blueprint_library_->GetFunctionByNameInChain(STR("AddToRazInventory"));
	}
	if (this->unlock_raz_ability_ == nullptr) {
		this->unlock_raz_ability_ = this->blueprint_library_->GetFunctionByNameInChain(STR("UnlockRazAbility"));
	}
}

bool BlueprintLibrary::IsLibraryFound() {
	return !(this->blueprint_library_ == nullptr);
}

bool BlueprintLibrary::AreFunctionsFound() {
	bool functions_loaded = this->complete_quest_new_ != nullptr &&
		this->get_quest_status_ != nullptr &&
		this->debug_advance_to_quest_ != nullptr &&
		this->open_level_ != nullptr &&
		this->add_to_raz_inventory_ != nullptr &&
		this->unlock_raz_ability_ != nullptr;
	return functions_loaded;
}

typedef struct {
	UObject* world_context_object;
	FSoftObjectPtr r_quest;
} CompleteQuestNewParams;

void BlueprintLibrary::CompleteQuest(RC::Unreal::UObject* world_context_object, RC::Unreal::UObject* r_quest) {
	if (this->blueprint_library_ == nullptr) {
		Output::send<LogLevel::Warning>(STR("[BlueprintLibrary::CompleteQuest]: Called with null library pointer!\n"));
		return;
	}
	if (this->complete_quest_new_ == nullptr) {
		Output::send<LogLevel::Warning>(STR("[BlueprintLibrary::CompleteQuest]: Called with null function pointer!\n"));
		return;
	}
	CompleteQuestNewParams params = {};
	params.world_context_object = world_context_object;
	auto soft_quest_ptr = new FSoftObjectPtr();
	soft_quest_ptr->ObjectID.AssetPathName = FName(r_quest->GetPathName());
	params.r_quest = *soft_quest_ptr;

	this->blueprint_library_->ProcessEvent(this->complete_quest_new_, &params);
}

typedef struct {
	UObject* world_context_object;
	FSoftObjectPtr r_quest;
	int8 ret_val;
} GetQuestStatusParams;

int BlueprintLibrary::GetQuestStatus(UObject* world_context_object, UObject* r_quest) {
	if (this->blueprint_library_ == nullptr) {
		Output::send<LogLevel::Warning>(STR("[BlueprintLibrary::GetQuestStatus]: Called with null library pointer!\n"));
		return 0;
	}
	if (this->get_quest_status_ == nullptr) {
		Output::send<LogLevel::Warning>(STR("[BlueprintLibrary::GetQuestStatus]: Called with null function pointer!\n"));
		return 0;
	}
	GetQuestStatusParams params = {};
	params.world_context_object = world_context_object;
	auto soft_quest_ptr = new FSoftObjectPtr();
	soft_quest_ptr->ObjectID.AssetPathName = FName(r_quest->GetPathName());
	params.r_quest = *soft_quest_ptr;
	this->blueprint_library_->ProcessEvent(this->get_quest_status_, &params);

	return params.ret_val;
}

void BlueprintLibrary::LogQuestStatus(UObject* world_context_object, UObject* r_quest) {
	if (this->blueprint_library_ == nullptr) {
		Output::send<LogLevel::Warning>(STR("[BlueprintLibrary::LogQuestStatus]: Called with null library pointer!\n"));
		return;
	}
	if (this->get_quest_status_ == nullptr) {
		Output::send<LogLevel::Warning>(STR("[BlueprintLibrary::LogQuestStatus]: Called with null function pointer!\n"));
		return;
	}
	GetQuestStatusParams params = {};
	params.world_context_object = world_context_object;
	auto soft_quest_ptr = new FSoftObjectPtr();
	soft_quest_ptr->ObjectID.AssetPathName = FName(r_quest->GetPathName());
	params.r_quest = *soft_quest_ptr;
	this->blueprint_library_->ProcessEvent(this->get_quest_status_, &params);

	void* quest_status_property_void = this->get_quest_status_->GetReturnProperty();
	auto quest_status_property = static_cast<FEnumProperty*>(quest_status_property_void);
	Output::send<LogLevel::Verbose>(STR("[BlueprintLibrary::LogQuestStatus]: {} : {}\n"), r_quest->GetPathName(), quest_status_property->GetEnum()->GetNameByValue(params.ret_val).ToString());
}

typedef struct {
	FSoftObjectPtr r_quest;
	FSoftObjectPtr r_parent_quest;
	UObject* world_context_object;
	bool b_delete_save_game;
} DebugAdvanceToQuestParams;

void BlueprintLibrary::DebugAdvanceToQuest(RC::Unreal::UObject* world_context_object, RC::Unreal::UObject* r_quest, RC::Unreal::UObject* r_parent_quest) {
	if (this->blueprint_library_ == nullptr) {
		Output::send<LogLevel::Warning>(STR("[BlueprintLibrary::DebugAdvanceToQuest]: Called with null library pointer!\n"));
		return;
	}
	if (this->debug_advance_to_quest_ == nullptr) {
		Output::send<LogLevel::Warning>(STR("[BlueprintLibrary::DebugAdvanceToQuest]: Called with null function pointer!\n"));
		return;
	}
	DebugAdvanceToQuestParams params = {};
	params.world_context_object = world_context_object;
	auto soft_quest_ptr = new FSoftObjectPtr();
	soft_quest_ptr->ObjectID.AssetPathName = FName(r_quest->GetPathName());
	params.r_quest = *soft_quest_ptr;
	auto soft_parent_ptr = new FSoftObjectPtr();
	soft_parent_ptr->ObjectID.AssetPathName = FName(r_parent_quest->GetPathName());
	params.r_parent_quest = *soft_parent_ptr;
	params.b_delete_save_game = false;

	this->blueprint_library_->ProcessEvent(this->debug_advance_to_quest_, &params);
}

typedef struct {
	UObject* world_context_object;
	UObject* item_to_add;
	int32 amount_to_add;
} AddToRazInventoryParams;

void BlueprintLibrary::AddToRazInventory(RC::Unreal::UObject* world_context_object, RC::Unreal::UObject* item_to_add, int amount_to_add) {
	if (this->blueprint_library_ == nullptr) {
		Output::send<LogLevel::Warning>(STR("[BlueprintLibrary::AddToRazInventory]: Called with null library pointer!\n"));
		return;
	}
	if (this->add_to_raz_inventory_ == nullptr) {
		Output::send<LogLevel::Warning>(STR("[BlueprintLibrary::AddToRazInventory]: Called with null function pointer!\n"));
		return;
	}

	AddToRazInventoryParams params = {};
	params.world_context_object = world_context_object;
	params.item_to_add = item_to_add;
	params.amount_to_add = amount_to_add;

	this->blueprint_library_->ProcessEvent(this->add_to_raz_inventory_, &params);
}

typedef struct {
	UObject* world_context_object;
	int ability;
} UnlockRazAbilityParams;

void BlueprintLibrary::UnlockRazAbility(UObject* world_context_object, int ability) {
	if (this->blueprint_library_ == nullptr) {
		Output::send<LogLevel::Warning>(STR("[BlueprintLibrary::UnlockRazAbility]: Called with null library pointer!\n"));
		return;
	}
	if (this->unlock_raz_ability_ == nullptr) {
		Output::send<LogLevel::Warning>(STR("[BlueprintLibrary::UnlockRazAbility]: Called with null function pointer!\n"));
		return;
	}
	UnlockRazAbilityParams params = {};
	params.world_context_object = world_context_object;
	params.ability = ability;

	this->blueprint_library_->ProcessEvent(this->unlock_raz_ability_, &params);
}

typedef struct {
	TArray<void*> m_Cutscenes;
} FLevelTransitionCutscenesToPreloadStruct;

typedef struct {
	UObject* world_context;
	FSoftObjectPtr level;
	FLevelTransitionCutscenesToPreloadStruct cutscenes_to_preload;
	FSoftObjectPtr destination_player_start;
	FSoftObjectPtr fade_params;
	bool override_loading_level;
	int loading_level;
	bool save_game;
	bool restore_raz_to_full_health;
} OpenLevelParams;

void BlueprintLibrary::OpenLevel(RC::Unreal::UObject* world_context, std::wstring level_name, std::wstring dest_player_start) {
	if (this->blueprint_library_ == nullptr) {
		Output::send<LogLevel::Warning>(STR("[BlueprintLibrary::OpenLevel]: Called with null library pointer!\n"));
		return;
	}
	if (this->open_level_ == nullptr) {
		Output::send<LogLevel::Warning>(STR("[BlueprintLibrary::OpenLevel]: Called with null function pointer!\n"));
		return;
	}
	OpenLevelParams params = {};
	params.world_context = world_context;

	auto soft_level_ptr = new FSoftObjectPtr();
	soft_level_ptr->ObjectID.AssetPathName = FName(level_name);
	params.level = *soft_level_ptr;

	FLevelTransitionCutscenesToPreloadStruct level_tran;
	params.cutscenes_to_preload = level_tran;

	auto soft_dest_ptr = new FSoftObjectPtr();
	if (dest_player_start != L"") {
		soft_dest_ptr->ObjectID.AssetPathName = FName(dest_player_start);
	}
	params.destination_player_start = *soft_dest_ptr;

	auto soft_fade_ptr = new FSoftObjectPtr();
	params.fade_params = *soft_fade_ptr;

	params.override_loading_level = false;
	params.loading_level = 0;
	params.save_game = false;
	params.restore_raz_to_full_health = false;

	this->blueprint_library_->ProcessEvent(this->open_level_, &params);
}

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
}

bool BlueprintLibrary::IsLibraryFound() {
	return !(this->blueprint_library_ == nullptr);
}

bool BlueprintLibrary::AreFunctionsFound() {
	bool functions_loaded = this->complete_quest_new_ != nullptr &&
		this->get_quest_status_ != nullptr &&
		this->debug_advance_to_quest_ != nullptr &&
		this->open_level_ != nullptr;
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
	//auto weak_quest_ptr = new FWeakObjectPtr(r_quest);
	auto soft_quest_ptr = new FSoftObjectPtr();
	//soft_quest_ptr->WeakPtr = *weak_quest_ptr;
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

/*
typedef struct {
	TArray<void*> m_Cutscenes;
} FLevelTransitionCutscenesToPreloadStruct;

typedef struct {
	UObject* world_context;
	FSoftObjectPtr level;
	FLevelTransitionCutscenesToPreloadStruct cutscenes_to_preload;
	FSoftObjectPtr destination_player_start;
	FSoftObjectPtr fade_params;
	bool
} OpenLevelParams;

void BlueprintLibrary::OpenLevel(RC::Unreal::UObject* world_context, std::wstring level_name) {

}
*/
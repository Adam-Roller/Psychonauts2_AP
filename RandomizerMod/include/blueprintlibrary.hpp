#pragma once

#include <UObject.hpp>
#include <unordered_map>

namespace P2MOD {
	class BlueprintLibrary {
	public:
		BlueprintLibrary();

		void FindLibrary();
		bool IsLibraryFound();
		void FindFunctions();
		bool AreFunctionsFound();

		void CompleteQuest(RC::Unreal::UObject* world_context_object, RC::Unreal::UObject* r_quest);
		void DebugAdvanceToQuest(RC::Unreal::UObject* world_context_object, RC::Unreal::UObject* r_quest, RC::Unreal::UObject* r_parent_quest);
		int GetQuestStatus(RC::Unreal::UObject* world_context_object, RC::Unreal::UObject* r_quest);

		void AddToRazInventory(RC::Unreal::UObject* world_context_object, RC::Unreal::UObject* item_to_add, int amount_to_add);
		void UnlockRazAbility(RC::Unreal::UObject* world_context_object,  int ability);

		void OpenLevel(RC::Unreal::UObject* world_context, std::wstring level_name, std::wstring dest_player_start);

		void LogQuestStatus(RC::Unreal::UObject* world_context_object, RC::Unreal::UObject* r_quest);
	private:
		RC::Unreal::UObject* blueprint_library_;
		RC::Unreal::UFunction* complete_quest_new_;
		RC::Unreal::UFunction* get_quest_status_;
		RC::Unreal::UFunction* debug_advance_to_quest_;
		RC::Unreal::UFunction* add_to_raz_inventory_;
		RC::Unreal::UFunction* open_level_;
		RC::Unreal::UFunction* unlock_raz_ability_;
	};
}
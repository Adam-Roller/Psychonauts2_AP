#pragma once
#include <unordered_map>
#include <UObject.hpp>

#include <blueprintlibrary.hpp>

namespace P2MOD {
	class Quests {
	public:
		Quests();

		void FindAllQuests();
		bool AreQuestsFound();

		void PrintAllQuestStatuses(RC::Unreal::UObject* world_context_object, BlueprintLibrary* blueprint_lib);
		void CompleteAllLoboQuests(RC::Unreal::UObject* world_context_object, BlueprintLibrary* blueprint_lib);
		void CompleteEarlyHQINQuests(RC::Unreal::UObject* world_context_object, BlueprintLibrary* blueprint_lib);

		RC::Unreal::UObject* GetQuestByShortName(std::wstring quest_name);
		std::vector<std::wstring> GetQuestNames();
		
	private:
		std::unordered_map<std::wstring, RC::Unreal::UObject*> all_quests_;

		static std::map<std::wstring, std::wstring> name_mapping_;
		static std::vector<std::wstring> loboto_quests_;
		static std::vector<std::wstring> pre_colu_quests;
	};
}
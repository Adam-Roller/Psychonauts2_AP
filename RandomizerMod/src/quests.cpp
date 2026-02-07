#include <quests.hpp>

#include <Mod/CppUserModBase.hpp>

using namespace P2MOD;
using namespace RC::Unreal;

std::vector<std::wstring> Quests::loboto_quests_ = {
	L"TailLoboto",
	L"FileRoom",
	L"KeepTailing",
	L"BreakRoom",
	L"FindLoboto",
	L"DodgeTutorial",
	L"FreeCoach",
	L"FindAWayOut",
	L"ZipperDoor",
	L"DefeatCensors",
	L"FindLoboto2",
	L"ShootUvula",
	L"GetToSasha",
	L"DefendAgainstChatteryTeeth",
	L"FindAWayOut2",
	L"DefeatDoubts",
	L"SearchForLoboto",
	L"BurnFirstPainting",
	L"GetBackLobotoTrail",
	L"BurnLobotoPainting",
	L"DefeatRegrets",
	L"FindAWayOut3",
	L"FollowMilla",
	L"RollDownDrain",
	L"LeavePlayground",
	L"ReturnLobotoLab",
	L"HubBridge",
};

std::unordered_map<std::wstring, std::wstring> Quests::name_mapping_ = {
	{L"TailLoboto", L"/Game/Gameplay/Quests/LOBO/QUEST_LOBO_100_TailLoboto.QUEST_LOBO_100_TailLoboto"},
	{L"FileRoom", L"/Game/Gameplay/Quests/LOBO/QUEST_LOBO_120_FileRoom.QUEST_LOBO_120_FileRoom"},
	{L"KeepTailing", L"/Game/Gameplay/Quests/LOBO/QUEST_LOBO_140_KeepTailing.QUEST_LOBO_140_KeepTailing"},
	{L"BreakRoom", L"/Game/Gameplay/Quests/LOBO/QUEST_LOBO_160_BreakRoom.QUEST_LOBO_160_BreakRoom"},
	{L"FindLoboto", L"/Game/Gameplay/Quests/LOBO/QUEST_LOBO_200_FindLoboto.QUEST_LOBO_200_FindLoboto"},
	{L"DodgeTutorial", L"/Game/Gameplay/Quests/LOBO/QUEST_LOBO_210_DodgeTutorial.QUEST_LOBO_210_DodgeTutorial"},
	{L"FreeCoach", L"/Game/Gameplay/Quests/LOBO/QUEST_LOBO_220_FreeCoach.QUEST_LOBO_220_FreeCoach"},
	{L"FindAWayOut", L"/Game/Gameplay/Quests/LOBO/QUEST_LOBO_240_FindAWayOut.QUEST_LOBO_240_FindAWayOut"},
	{L"ZipperDoor", L"/Game/Gameplay/Quests/LOBO/QUEST_LOBO_250_ZipperDoor.QUEST_LOBO_250_ZipperDoor"},
	{L"DefeatCensors", L"/Game/Gameplay/Quests/LOBO/QUEST_LOBO_260_DefeatCensors.QUEST_LOBO_260_DefeatCensors"},
	{L"FindLoboto2", L"/Game/Gameplay/Quests/LOBO/QUEST_LOBO_300_FindLoboto.QUEST_LOBO_300_FindLoboto"},
	{L"ShootUvula", L"/Game/Gameplay/Quests/LOBO/QUEST_LOBO_310_ShootUvula.QUEST_LOBO_310_ShootUvula"},
	{L"GetToSasha", L"/Game/Gameplay/Quests/LOBO/QUEST_LOBO_320_GetToSasha.QUEST_LOBO_320_GetToSasha"},
	{L"DefendAgainstChatteryTeeth", L"/Game/Gameplay/Quests/LOBO/QUEST_LOBO_340_DefendAgainstChatteryTeeth.QUEST_LOBO_340_DefendAgainstChatteryTeeth"},
	{L"FindAWayOut2", L"/Game/Gameplay/Quests/LOBO/QUEST_LOBO_360_FindAWayOut.QUEST_LOBO_360_FindAWayOut"},
	{L"DefeatDoubts", L"/Game/Gameplay/Quests/LOBO/QUEST_LOBO_380_DefeatDoubts.QUEST_LOBO_380_DefeatDoubts"},
	{L"SearchForLoboto", L"/Game/Gameplay/Quests/LOBO/QUEST_LOBO_400_SearchForLoboto.QUEST_LOBO_400_SearchForLoboto"},
	{L"BurnFirstPainting", L"/Game/Gameplay/Quests/LOBO/QUEST_LOBO_420_BurnFirstPainting.QUEST_LOBO_420_BurnFirstPainting"},
	{L"GetBackLobotoTrail", L"/Game/Gameplay/Quests/LOBO/QUEST_LOBO_440_GetBackLobotoTrail.QUEST_LOBO_440_GetBackLobotoTrail"},
	{L"BurnLobotoPainting", L"/Game/Gameplay/Quests/LOBO/QUEST_LOBO_460_BurnLobotoPainting.QUEST_LOBO_460_BurnLobotoPainting"},
	{L"DefeatRegrets", L"/Game/Gameplay/Quests/LOBO/QUEST_LOBO_480_DefeatRegrets.QUEST_LOBO_480_DefeatRegrets"},
	{L"FindAWayOut3", L"/Game/Gameplay/Quests/LOBO/QUEST_LOBO_500_FindAWayOut.QUEST_LOBO_500_FindAWayOut"},
	{L"FollowMilla", L"/Game/Gameplay/Quests/LOBO/QUEST_LOBO_520_FollowMilla.QUEST_LOBO_520_FollowMilla"},
	{L"RollDownDrain", L"/Game/Gameplay/Quests/LOBO/QUEST_LOBO_540_RollDownDrain.QUEST_LOBO_540_RollDownDrain"},
	{L"LeavePlayground", L"/Game/Gameplay/Quests/LOBO/QUEST_LOBO_600_LeavePlayground.QUEST_LOBO_600_LeavePlayground"},
	{L"ReturnLobotoLab", L"/Game/Gameplay/Quests/LOBO/QUEST_LOBO_620_ReturnLobotoLab.QUEST_LOBO_620_ReturnLobotoLab"},
	{L"HubBridge", L"/Game/Gameplay/Quests/LOBO/QUEST_LOBO_700_HubBridge.QUEST_LOBO_700_HubBridge"},
	{L"HUBRoot", L"/Game/Gameplay/Quests/HUB1/QUEST_HUB1_0000_ROOT.QUEST_HUB1_0000_ROOT"},
	{L"CompleteLobo", L"/Game/Gameplay/Quests/HUB1/QUEST_HUB1_1000_CompleteLobo.QUEST_HUB1_1000_CompleteLobo"},
	{L"CheckinFrontDesk", L"/Game/Gameplay/Quests/HUB1/QUEST_HUB1_1005_CheckinFrontDesk.QUEST_HUB1_1005_CheckinFrontDesk"},
};

Quests::Quests() {
	this->all_quests_ = {};
}

void Quests::FindAllQuests() {
	for (auto& it : Quests::name_mapping_) {
		auto quest_object_ptr = UObjectGlobals::StaticFindObject<UObject*>(nullptr, nullptr, it.second);
		if (quest_object_ptr != nullptr) {
			this->all_quests_.insert(std::pair<std::wstring, UObject*>(it.second, quest_object_ptr));
		}
		else {
			this->all_quests_.clear();
			break;
		}
	}
}

bool Quests::AreQuestsFound() {
	return !(this->all_quests_.empty());
}

void Quests::PrintAllQuestStatuses(RC::Unreal::UObject* world_context_object, BlueprintLibrary* blueprint_lib) {
	if (!this->AreQuestsFound()) {
		Output::send<LogLevel::Warning>(STR("[Quests::PrintAllQuestStatuses]: Called before quest objects found!\n"));
		return;
	}
	if (blueprint_lib == nullptr || !blueprint_lib->AreFunctionsFound()) {
		Output::send<LogLevel::Warning>(STR("[Quests::PrintAllQuestStatuses]: Called with null or not ready blueprint lib!\n"));
		return;
	}
	Output::send<LogLevel::Verbose>(STR("[Quests::PrintAllQuestStatuses]: Iterating over all_quests_\n"));
	for (auto& it : this->all_quests_) {
		blueprint_lib->LogQuestStatus(world_context_object, it.second);
	}
}

void Quests::CompleteAllLoboQuests(RC::Unreal::UObject* world_context_object, BlueprintLibrary* blueprint_lib) {
	if (!this->AreQuestsFound()) {
		Output::send<LogLevel::Warning>(STR("[Quests::PrintAllQuestStatuses]: Called before quest objects found!\n"));
		return;
	}
	if (blueprint_lib == nullptr || !blueprint_lib->AreFunctionsFound()) {
		Output::send<LogLevel::Warning>(STR("[Quests::PrintAllQuestStatuses]: Called with null or not ready blueprint lib!\n"));
		return;
	}
	Output::send<LogLevel::Verbose>(STR("[Quests::PrintAllQuestStatuses]: Iterating over loboto_quests_\n"));
	for (auto it : this->loboto_quests_) {
		blueprint_lib->CompleteQuest(world_context_object, this->all_quests_.find(name_mapping_.find(it)->second)->second);
	}
}

RC::Unreal::UObject* Quests::GetQuestByShortName(std::wstring quest_name) {
	if (!this->AreQuestsFound()) {
		Output::send<LogLevel::Warning>(STR("[Quests::GetQuestByShortName]: Called before quest objects found!\n"));
		return nullptr;
	}
	auto long_name = this->name_mapping_.find(quest_name);
	return this->all_quests_.find(long_name->second)->second;
}
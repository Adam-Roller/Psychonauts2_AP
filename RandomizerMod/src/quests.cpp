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
	//L"HubBridge",
};

std::vector<std::wstring> Quests::pre_colu_quests = {
	// Checkin
	L"CheckinFrontDesk",
	// Artifact Storage
	L"InternStart",
	L"EscapeCloset",
	L"FindDoor",
	L"CVHarold",
	L"GoThroughDoor",
	L"EnterBuilding",
	// Back inside + mailroom
	L"InternResume",
	L"MailJob",
	L"SortMail",
	L"DeliverPackage",
	L"ReportToClass",
	// Hollis Class level
	L"WatchClassIntros",
	L"EquipMentalConnection",
	L"ConnectToThought",
	L"MakeAConnection",
	L"MakeHollisHateCilantro",
	L"ArriveAtUpperClass",
	L"BreakMentalBarrier",
	L"EscapeClassroom",
	L"ExitAmbulance",
	L"ParkingLotFight",
	L"GetToXRay",
	L"XRay",
	L"OpenMorgueDoor",
	L"EnterChapel",
	L"RewireHollis",
	L"BridgeToCasino",
	// Hollis RealA
	L"TalkToHollis",
	L"GetGoggles",
	L"FindHollis2",
	// Hollis Casino
	L"EnterAmbulance",
	L"HospitalParkingLotFight",
	L"GetToXRay2",
	L"XRay2",
	L"HighRollerIntro",
	L"FindCardioRace",
	L"LoseIntroRace",
	L"TalkToHeart",
	L"FixRiggedRace",
	L"WinCardioRace",
	L"TalkToRichParents",
	L"FixRoulette",
	L"MaternityJackpot",
	L"EnterPillinkoRoom",
	L"LosePillinko",
	L"TalkToNurse",
	L"TalkToOldPatient",
	L"CreateJudgment",
	L"TalkToYoungPatient",
	L"CreateModeration",
	L"EnterPillinkoMachine",
	L"FixPillinko",
	L"PillinkoJackpot",
	L"ReturntoHighRoller",
	L"DefeatBoss",
	// Hollis RealB
	L"GetToSuite",
	//L"SearchSuite",
};

std::map<std::wstring, std::wstring> Quests::name_mapping_ = {
	// LOBO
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
	// HUB Part 1
	{L"HUBRoot", L"/Game/Gameplay/Quests/HUB1/QUEST_HUB1_0000_ROOT.QUEST_HUB1_0000_ROOT"},
	{L"CompleteLobo", L"/Game/Gameplay/Quests/HUB1/QUEST_HUB1_1000_CompleteLobo.QUEST_HUB1_1000_CompleteLobo"},
	{L"CheckinFrontDesk", L"/Game/Gameplay/Quests/HUB1/QUEST_HUB1_1005_CheckinFrontDesk.QUEST_HUB1_1005_CheckinFrontDesk"},
	{L"InternStart", L"/Game/Gameplay/Quests/HUB1/QUEST_HUB1_1010_InternStart.QUEST_HUB1_1010_InternStart"},
	{L"EscapeTheClosetWrapper", L"/Game/Gameplay/Quests/HUB1/QUEST_HUB1_1020_EscapeTheClosetWrapper.QUEST_HUB1_1020_EscapeTheClosetWrapper"},
	{L"EscapeCloset", L"/Game/Gameplay/Quests/HUB1/QUEST_HUB1_1021_EscapeCloset.QUEST_HUB1_1021_EscapeCloset"},
	{L"FindDoor", L"/Game/Gameplay/Quests/HUB1/QUEST_HUB1_1025_0_FindDoor.QUEST_HUB1_1025_0_FindDoor"},
	{L"CVHarold", L"/Game/Gameplay/Quests/HUB1/QUEST_HUB1_1025_2_CVHarold.QUEST_HUB1_1025_2_CVHarold"},
	{L"FindDoorCode", L"/Game/Gameplay/Quests/HUB1/QUEST_HUB1_1025_FindDoorCode.QUEST_HUB1_1025_FindDoorCode"},
	{L"GoThroughDoor", L"/Game/Gameplay/Quests/HUB1/QUEST_HUB1_1027_GoThroughDoor.QUEST_HUB1_1027_GoThroughDoor"},
	{L"EnterBuilding", L"/Game/Gameplay/Quests/HUB1/QUEST_HUB1_1030_EnterBuilding.QUEST_HUB1_1030_EnterBuilding"},
	{L"InternResume", L"/Game/Gameplay/Quests/HUB1/QUEST_HUB1_1040_InternResume.QUEST_HUB1_1040_InternResume"},
	{L"MailJob", L"/Game/Gameplay/Quests/HUB1/QUEST_HUB1_1060_MailJob.QUEST_HUB1_1060_MailJob"},
	{L"SortMail", L"/Game/Gameplay/Quests/HUB1/QUEST_HUB1_1070_SortMail.QUEST_HUB1_1070_SortMail"},
	{L"DeliverPackage", L"/Game/Gameplay/Quests/HUB1/QUEST_HUB1_1080_DeliverPackage.QUEST_HUB1_1080_DeliverPackage"},
	{L"ReportToClass", L"/Game/Gameplay/Quests/HUB1/QUEST_HUB1_1090_ReportToClass.QUEST_HUB1_1090_ReportToClass"},
	// HOLL_CLASS
	{L"EnterHollisClass", L"/Game/Gameplay/Quests/HUB1/QUEST_HUB1_1100_EnterHollisClass.QUEST_HUB1_1100_EnterHollisClass"},
	{L"ChangeMind", L"/Game/Gameplay/Quests/HOLL/HOLL_CLASS/QUEST_HOLL_CLASS_100_ChangeMind.QUEST_HOLL_CLASS_100_ChangeMind"},
	{L"WatchClassIntros", L"/Game/Gameplay/Quests/HOLL/HOLL_CLASS/QUEST_HOLL_CLASS_110_WatchClassIntros.QUEST_HOLL_CLASS_110_WatchClassIntros"},
	{L"EquipMentalConnection", L"/Game/Gameplay/Quests/HOLL/HOLL_CLASS/QUEST_HOLL_CLASS_120_EquipMentalConnection.QUEST_HOLL_CLASS_120_EquipMentalConnection"},
	{L"ConnectToThought", L"/Game/Gameplay/Quests/HOLL/HOLL_CLASS/QUEST_HOLL_CLASS_125_ConnectToThought.QUEST_HOLL_CLASS_125_ConnectToThought"},
	{L"MakeAConnection", L"/Game/Gameplay/Quests/HOLL/HOLL_CLASS/QUEST_HOLL_CLASS_150_MakeAConnection.QUEST_HOLL_CLASS_150_MakeAConnection"},
	{L"MakeHollisHateCilantro", L"/Game/Gameplay/Quests/HOLL/HOLL_CLASS/QUEST_HOLL_CLASS_175_MakeHollisHateCilantro.QUEST_HOLL_CLASS_175_MakeHollisHateCilantro"},
	{L"ArriveAtUpperClass", L"/Game/Gameplay/Quests/HOLL/HOLL_CLASS/QUEST_HOLL_CLASS_180_ArriveAtUpperClass.QUEST_HOLL_CLASS_180_ArriveAtUpperClass"},
	{L"BreakMentalBarrier", L"/Game/Gameplay/Quests/HOLL/HOLL_CLASS/QUEST_HOLL_CLASS_190_BreakMentalBarrier.QUEST_HOLL_CLASS_190_BreakMentalBarrier"},
	{L"EscapeClassroom", L"/Game/Gameplay/Quests/HOLL/HOLL_CLASS/QUEST_HOLL_CLASS_200_EscapeClassroom.QUEST_HOLL_CLASS_200_EscapeClassroom"},
	{L"ExitAmbulance", L"/Game/Gameplay/Quests/HOLL/HOLL_CLASS/QUEST_HOLL_CLASS_300_ExitAmbulance.QUEST_HOLL_CLASS_300_ExitAmbulance"},
	{L"EnterHospital", L"/Game/Gameplay/Quests/HOLL/HOLL_CLASS/QUEST_HOLL_CLASS_400_EnterHospital.QUEST_HOLL_CLASS_400_EnterHospital"},
	{L"ParkingLotFight", L"/Game/Gameplay/Quests/HOLL/HOLL_CLASS/QUEST_HOLL_CLASS_410_ParkingLotFight.QUEST_HOLL_CLASS_410_ParkingLotFight"},
	{L"GetToXRay", L"/Game/Gameplay/Quests/HOLL/HOLL_CLASS/QUEST_HOLL_CLASS_420_GetToXRay.QUEST_HOLL_CLASS_420_GetToXRay"},
	{L"XRay", L"/Game/Gameplay/Quests/HOLL/HOLL_CLASS/QUEST_HOLL_CLASS_500_XRay.QUEST_HOLL_CLASS_500_XRay"},
	{L"FindHollis", L"/Game/Gameplay/Quests/HOLL/HOLL_CLASS/QUEST_HOLL_CLASS_600_FindHollis.QUEST_HOLL_CLASS_600_FindHollis"},
	{L"OpenMorgueDoor", L"/Game/Gameplay/Quests/HOLL/HOLL_CLASS/QUEST_HOLL_CLASS_625_OpenMorgueDoor.QUEST_HOLL_CLASS_625_OpenMorgueDoor"},
	{L"EnterChapel", L"/Game/Gameplay/Quests/HOLL/HOLL_CLASS/QUEST_HOLL_CLASS_650_EnterChapel.QUEST_HOLL_CLASS_650_EnterChapel"},
	{L"RewireHollis", L"/Game/Gameplay/Quests/HOLL/HOLL_CLASS/QUEST_HOLL_CLASS_700_RewireHollis.QUEST_HOLL_CLASS_700_RewireHollis"},
	// HOLL_REALA
	{L"BridgeToCasino", L"/Game/Gameplay/Quests/HUB1/QUEST_HUB1_1150_BridgeToCasino.QUEST_HUB1_1150_BridgeToCasino"},
	{L"HollisMission", L"/Game/Gameplay/Quests/HUB1/QUEST_HUB1_1200_HollisMission.QUEST_HUB1_1200_HollisMission"},
	{L"TalkToHollis", L"/Game/Gameplay/Quests/HOLL/HOLL_REAL/QUEST_HOLL_REALA_100_TalkToHollis.QUEST_HOLL_REALA_100_TalkToHollis"},
	{L"GetGoggles", L"/Game/Gameplay/Quests/HOLL/HOLL_REAL/QUEST_HOLL_REALA_150_GetGoggles.QUEST_HOLL_REALA_150_GetGoggles"},
	{L"FindHollis2", L"/Game/Gameplay/Quests/HOLL/HOLL_REAL/QUEST_HOLL_REALA_200_FindHollis.QUEST_HOLL_REALA_200_FindHollis"},
	// HOLL_CASINO
	{L"FixMind", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_100_FixMind.QUEST_HOLL_CASINO_100_FixMind"},
	{L"FindWayBack", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_200_FindWayBack.QUEST_HOLL_CASINO_200_FindWayBack"},
	{L"EnterAmbulance", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_201_EnterAmbulance.QUEST_HOLL_CASINO_201_EnterAmbulance"},
	{L"HospitalParkingLotFight", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_202_HospitalParkingLotFight.QUEST_HOLL_CASINO_202_HospitalParkingLotFight"},
	{L"GetToXRay2", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_203_GetToXRay.QUEST_HOLL_CASINO_203_GetToXRay"},
	{L"XRay2", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_210_XRay.QUEST_HOLL_CASINO_210_XRay"},
	{L"HighRollerIntro", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_220_HighRollerIntro.QUEST_HOLL_CASINO_220_HighRollerIntro"},
	{L"EarnBankroll", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_300_EarnBankroll.QUEST_HOLL_CASINO_300_EarnBankroll"},
	{L"WinCardioChip", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_400_WinCardioChip.QUEST_HOLL_CASINO_400_WinCardioChip"},
	{L"FindCardioRace", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_405_FindCardioRace.QUEST_HOLL_CASINO_405_FindCardioRace"},
	{L"LoseIntroRace", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_410_LoseIntroRace.QUEST_HOLL_CASINO_410_LoseIntroRace"},
	{L"TalkToHeart", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_420_TalkToHeart.QUEST_HOLL_CASINO_420_TalkToHeart"},
	{L"FixRiggedRace", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_430_FixRiggedRace.QUEST_HOLL_CASINO_430_FixRiggedRace"},
	{L"WinCardioRace", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_440_WinCardioRace.QUEST_HOLL_CASINO_440_WinCardioRace"},
	{L"WinMaternity", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_500_WinMaternity.QUEST_HOLL_CASINO_500_WinMaternity"},
	{L"TalkToRichParents", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_510_TalkToRichParents.QUEST_HOLL_CASINO_510_TalkToRichParents"},
	{L"FixRoulette", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_520_FixRoulette.QUEST_HOLL_CASINO_520_FixRoulette"},
	{L"MaternityJackpot", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_530_MaternityJackpot.QUEST_HOLL_CASINO_530_MaternityJackpot"},
	{L"WinPillinko", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_600_WinPillinko.QUEST_HOLL_CASINO_600_WinPillinko"},
	{L"EnterPillinkoRoom", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_605_EnterPillinkoRoom.QUEST_HOLL_CASINO_605_EnterPillinkoRoom"},
	{L"LosePillinko", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_610_LosePillinko.QUEST_HOLL_CASINO_610_LosePillinko"},
	{L"SolvePillinkoMconnPuzzle", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_611_SolvePillinkoMconnPuzzle.QUEST_HOLL_CASINO_611_SolvePillinkoMconnPuzzle"},
	{L"TalkTo3Players", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_612_TalkTo3Players_NoHUD_NonSeq.QUEST_HOLL_CASINO_612_TalkTo3Players_NoHUD_NonSeq"},
	{L"JudgmentCreationParent", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_613_JudgmentCreationParent.QUEST_HOLL_CASINO_613_JudgmentCreationParent"},
	{L"TalkToJudgmentPair", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_614_TalkToJudgmentPair_NoHUD_NonSeq.QUEST_HOLL_CASINO_614_TalkToJudgmentPair_NoHUD_NonSeq"},
	{L"TalkToNurse", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_615_TalkToNurse.QUEST_HOLL_CASINO_615_TalkToNurse"},
	{L"TalkToOldPatient", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_616_TalkToOldPatient.QUEST_HOLL_CASINO_616_TalkToOldPatient"},
	{L"CreateJudgment", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_617_CreateJudgment.QUEST_HOLL_CASINO_617_CreateJudgment"},
	{L"TalkToYoungPatient", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_618_TalkToYoungPatient.QUEST_HOLL_CASINO_618_TalkToYoungPatient"},
	{L"CreateModeration", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_619_CreateModeration.QUEST_HOLL_CASINO_619_CreateModeration"},
	{L"EnterPillinkoMachine", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_620_EnterPillinkoMachine.QUEST_HOLL_CASINO_620_EnterPillinkoMachine"},
	{L"FixPillinko", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_630_FixPillinko.QUEST_HOLL_CASINO_630_FixPillinko"},
	{L"PillinkoJackpot", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_640_PillinkoJackpot.QUEST_HOLL_CASINO_640_PillinkoJackpot"},
	{L"ReturntoHighRoller", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_700_ReturntoHighRoller.QUEST_HOLL_CASINO_700_ReturntoHighRoller"},
	{L"DefeatBoss", L"/Game/Gameplay/Quests/HOLL/HOLL_CASINO/QUEST_HOLL_CASINO_800_DefeatBoss.QUEST_HOLL_CASINO_800_DefeatBoss"},
	// HOLL_REALB
	{L"GetToSuite", L"/Game/Gameplay/Quests/HOLL/HOLL_REAL/QUEST_HOLL_REALB_50_GetToSuite.QUEST_HOLL_REALB_50_GetToSuite"},
	{L"SearchSuite", L"/Game/Gameplay/Quests/HOLL/HOLL_REAL/QUEST_HOLL_REALB_100_SearchSuite.QUEST_HOLL_REALB_100_SearchSuite"},
	// HUB Part 2
	{L"BridgeToHQ", L"/Game/Gameplay/Quests/HUB1/QUEST_HUB1_1250_BridgeToHQ.QUEST_HUB1_1250_BridgeToHQ"},
	{L"COLU_Sidetrack", L"/Game/Gameplay/Quests/HUB1/QUEST_HUB1_2005_COLU_Sidetrack.QUEST_HUB1_2005_COLU_Sidetrack"},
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
			Output::send<LogLevel::Verbose>(STR("[Quests::FindAllQuests]:Failed to find {}\n"), it.second);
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
		Output::send<LogLevel::Warning>(STR("[Quests::CompleteAllLoboQuests]: Called before quest objects found!\n"));
		return;
	}
	if (blueprint_lib == nullptr || !blueprint_lib->AreFunctionsFound()) {
		Output::send<LogLevel::Warning>(STR("[Quests::CompleteAllLoboQuests]: Called with null or not ready blueprint lib!\n"));
		return;
	}
	Output::send<LogLevel::Verbose>(STR("[Quests::CompleteAllLoboQuests]: Iterating over loboto_quests_\n"));
	for (auto it : this->loboto_quests_) {
		if (auto name_entry = name_mapping_.find(it); name_entry != name_mapping_.end()) {
			if (auto quest_entry = all_quests_.find(name_entry->second); quest_entry != all_quests_.end()) {
				Output::send<LogLevel::Verbose>(STR("[Quests::CompleteAllLoboQuests]: {}\n"), name_entry->second);
				blueprint_lib->CompleteQuest(world_context_object, quest_entry->second);
			}
			else {
				Output::send<LogLevel::Warning>(STR("[Quests::CompleteAllLoboQuests]: Failed to find quest object for {}\n"), name_entry->second);
				break;
			}
		}
		else {
			Output::send<LogLevel::Warning>(STR("[Quests::CompleteAllLoboQuests]: Failed to find quest name for {}\n"), it);
			break;
		}
	}
}

void Quests::CompleteEarlyHQINQuests(RC::Unreal::UObject* world_context_object, BlueprintLibrary* blueprint_lib) {
	if (!this->AreQuestsFound()) {
		Output::send<LogLevel::Warning>(STR("[Quests::CompleteEarlyHQINQuests]: Called before quest objects found!\n"));
		return;
	}
	if (blueprint_lib == nullptr || !blueprint_lib->AreFunctionsFound()) {
		Output::send<LogLevel::Warning>(STR("[Quests::CompleteEarlyHQINQuests]: Called with null or not ready blueprint lib!\n"));
		return;
	}
	Output::send<LogLevel::Verbose>(STR("[Quests::CompleteEarlyHQINQuests]: Iterating over pre_colu_quests_\n"));
	for (auto it : this->pre_colu_quests) {
		if (auto name_entry = name_mapping_.find(it); name_entry != name_mapping_.end()) {
			if (auto quest_entry = all_quests_.find(name_entry->second); quest_entry != all_quests_.end()) {
				Output::send<LogLevel::Verbose>(STR("[Quests::CompleteEarlyHQINQuests]: {}\n"), name_entry->second);
				blueprint_lib->CompleteQuest(world_context_object, quest_entry->second);
			}
			else {
				Output::send<LogLevel::Warning>(STR("[Quests::CompleteEarlyHQINQuests]: Failed to find quest object for {}\n"), name_entry->second);
				break;
			}
		}
		else {
			Output::send<LogLevel::Warning>(STR("[Quests::CompleteEarlyHQINQuests]: Failed to find quest name for {}\n"), it);
			break;
		};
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

std::vector<std::wstring> Quests::GetQuestNames() {
	std::vector<std::wstring> q_names;
	for (auto it : name_mapping_) {
		q_names.push_back(it.first);
	}
	return q_names;
}
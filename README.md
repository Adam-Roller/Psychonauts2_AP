Building:

See the UE4SS repo for details on general UE4SS mod creation/installation. This project uses the main branch as a submodule and the experimental release as a base (install UE4SS experimental release files then replace UE4SS.dll and UE4SS.pdb with the files built as part of this mod's build process). Don't forget to force UE4SS to target Unreal 4.26 in the UE4SS-settings.ini file.

The command from the root directory to create the visual studio solution file is "cmake -S . -B Output" (You may need to build the project using a non "CasePreserving" target)

See the projects Issues for more information related to future progression options.

Tools used so far:

UE4SS

Visual Studio 2026

FModel

Unreal Engine (4.26)

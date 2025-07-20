// Copyright Epic Games, Inc. All Rights Reserved.

using System.IO;
using UnrealBuildTool;

public class WTIIN : ModuleRules
{
	public WTIIN(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicIncludePaths.AddRange(new string[] { "WTIIN" });

        PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput", "Slate", 
															"SlateCore", "UMG", "NavigationSystem", "AIModule", "GameplayTasks", 
															"Chaos", "ChaosSolverEngine", "ChaosCore", "GeometryCollectionEngine", "FieldSystemEngine", "NetCore", "Niagara"});

		PrivateDependencyModuleNames.AddRange(new string[] {  });
        if (Target.Type != TargetType.Server)
        {
            PublicDependencyModuleNames.Add("Boost");
            
        }
        PublicIncludePaths.Add(Path.Combine(ModuleDirectory, "../../Server/LobbyServer/LobbyServer"));
        PublicDefinitions.Add("WITH_CUSTOM_REPLICATION_CONDITIONS=1");

        PublicDefinitions.Add("BOOST_THROW_EXCEPTION_DISABLE");
        // Uncomment if you are using Slate UI
        // PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

        // Uncomment if you are using online features
        // PrivateDependencyModuleNames.Add("OnlineSubsystem");

        // To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true


    }
}

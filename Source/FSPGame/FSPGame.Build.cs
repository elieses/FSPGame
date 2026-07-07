// Fill out your copyright notice in the Description page of Project Settings.

using UnrealBuildTool;

public class FSPGame : ModuleRules
{
	public FSPGame(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[] { 
			"Core", 
			"CoreUObject", 
			"Engine", 
			"InputCore" ,
			"EnhancedInput",
			"UMG", 
			"Slate", 
			"SlateCore",
			"AIModule",
			"SmartObjectsModule",
			"GameplayTags",
			"GameplayBehaviorsModule",
			"NavigationSystem"
			
		});

		// Uncomment if you are using Slate UI
		// PrivateDepReceptionendencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });
		
		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}

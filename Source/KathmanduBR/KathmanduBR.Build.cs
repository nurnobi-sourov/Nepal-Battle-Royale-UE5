using UnrealBuildTool;

public class KathmanduBR : ModuleRules
{
    public KathmanduBR(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[]
        {
            "Core",
            "CoreUObject",
            "Engine",
            "InputCore",
            "EnhancedInput",
            "AIModule",
            "GameplayTasks",
            "NavigationSystem",
            "OnlineSubsystem",
            "OnlineSubsystemUtils"
        });
    }
}

using UnrealBuildTool;

public class ProjectDharma : ModuleRules
{
    public ProjectDharma(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new[] {
            "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput",
            "AIModule", "NavigationSystem", "GameplayTasks",
            "UMG", "Slate", "SlateCore", "Niagara", "GameplayAbilities",
            "GameplayTags", "LevelSequence", "MovieScene"
        });
        PrivateDependencyModuleNames.AddRange(new[] { "Chaos", "PhysicsCore", "DeveloperSettings" });
    }
}

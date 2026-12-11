using UnrealBuildTool;
using System.Collections.Generic;

public class ProjectDharmaTarget : TargetRules
{
    public ProjectDharmaTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
        ExtraModuleNames.Add("ProjectDharma");
    }
}

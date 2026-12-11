using UnrealBuildTool;

public class ProjectDharmaEditorTarget : TargetRules
{
    public ProjectDharmaEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
        ExtraModuleNames.Add("ProjectDharma");
    }
}

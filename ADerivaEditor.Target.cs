using UnrealBuildTool;
using System.Collections.Generic;

public class ADerivaEditorTarget : TargetRules
{
    public ADerivaEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V2;
        ExtraModuleNames.AddRange(new string[] { "ADeriva" });
    }
}
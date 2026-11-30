using UnrealBuildTool;
using System.Collections.Generic;

public class ADerivaTarget : TargetRules
{
    public ADerivaTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V2;
        ExtraModuleNames.AddRange(new string[] { "ADeriva" });
    }
}
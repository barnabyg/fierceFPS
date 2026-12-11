using UnrealBuildTool;

public class HollowVaultTarget : TargetRules
{
    public HollowVaultTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V8;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
        ExtraModuleNames.Add("HollowVault");
    }
}

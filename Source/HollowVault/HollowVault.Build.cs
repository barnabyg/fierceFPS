using UnrealBuildTool;

public class HollowVault : ModuleRules
{
    public HollowVault(ReadOnlyTargetRules target) : base(target)
    {
        PublicDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine", "InputCore", "AudioMixer" });
    }
}

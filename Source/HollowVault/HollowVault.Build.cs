using UnrealBuildTool;

public class HollowVault : ModuleRules
{
    public HollowVault(ReadOnlyTargetRules target) : base(target)
    {
        PrivateDependencyModuleNames.Add("SlateCore");
        PublicDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine", "InputCore", "AudioMixer" });
    }
}

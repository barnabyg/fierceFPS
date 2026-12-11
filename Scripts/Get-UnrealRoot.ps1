#requires -Version 7.2
if ($env:UE_ROOT) { return $env:UE_ROOT }

$version = '5.9'
$locations = @(
    Get-ItemPropertyValue -Path 'HKCU:/Software/Epic Games/Unreal Engine/Builds' -Name $version -ErrorAction Ignore
    Get-ItemPropertyValue -Path "HKLM:/Software/EpicGames/Unreal Engine/$version" -Name InstalledDirectory -ErrorAction Ignore
    "$env:ProgramFiles/Epic Games/UE_$version"
)
foreach ($location in $locations) {
    if (Test-Path -LiteralPath "$location/Engine/Binaries/Win64/UnrealEditor-Cmd.exe" -PathType Leaf) { return $location }
}
throw "Cannot find Unreal Engine $version. Set UE_ROOT to the installation directory containing Engine."

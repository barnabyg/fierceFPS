#requires -Version 7.2
. "$PSScriptRoot/../Plate/Build.ps1"
Invoke-PlateBuild -Character 'Keeper' -Folder 'Keeper/Raiment' -Source "$PSScriptRoot/Keeper.py"

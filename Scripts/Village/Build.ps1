#requires -Version 7.2
. "$PSScriptRoot/../Scenery.ps1"
Invoke-SceneryBuild -Name Village -Dependencies Vault, Camp -Packages 'Village/*.uasset' `
    -ExportScript "$PSScriptRoot/village.py" -ImportScript "$PSScriptRoot/import_village.py"

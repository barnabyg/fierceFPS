#requires -Version 7.2
. "$PSScriptRoot/Scenery.ps1"
Invoke-SceneryBuild -Name Portcullis -Dependencies Vault, Armoury/Sentinel -Packages 'Armoury/Rack*.uasset' `
    -ExportScript "$PSScriptRoot/CarvePortcullis.py" -ImportScript "$PSScriptRoot/ImportPortcullis.py"

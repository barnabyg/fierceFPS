#requires -Version 7.2
. "$PSScriptRoot/Scenery.ps1"
Invoke-SceneryBuild -Name Shop -Dependencies Vault, Village, Camp -Packages 'Puzzle/*.uasset' `
    -ExportScript "$PSScriptRoot/CarveCottage.py" -ImportScript "$PSScriptRoot/ImportShop.py" -Prepare {
    param($logs)
    Invoke-Step Sound (Get-Command python).Source @("$PSScriptRoot/OakSounds.py", '--cottage')
    Copy-Item "$root/Saved/Cottage*.wav" -Destination $logs
}

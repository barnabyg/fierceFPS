#requires -Version 7.2
. "$PSScriptRoot/../Plate/Build.ps1"
Invoke-PlateBuild -Character Wisp -Folder 'Supplies/Wisp' -Source "$PSScriptRoot/Wisp.py"

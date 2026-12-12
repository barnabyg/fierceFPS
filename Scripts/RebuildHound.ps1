#requires -Version 7.2
. "$PSScriptRoot/Plate/Build.ps1"
Invoke-PlateBuild -Character Hound -Folder Hound -Source "$PSScriptRoot/CarveHound.py"

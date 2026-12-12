#requires -Version 7.2
[CmdletBinding()]
param([Parameter(Mandatory)][ValidateSet('Sentinel', 'Warden')][string]$Character)

. "$PSScriptRoot/Build.ps1"
$folder = if ($Character -eq 'Sentinel') { 'Armoury/Sentinel' } else { 'Belfry/Warden' }
Invoke-PlateBuild -Character $Character -Folder $folder -Source "$PSScriptRoot/$Character.py"

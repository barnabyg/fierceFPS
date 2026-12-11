# Optional art rebuild inputs. Run from the project root.
$ErrorActionPreference = 'Stop'
New-Item -ItemType Directory -Force Saved | Out-Null
# Poly Haven publishes MD5 for transfer integrity over HTTPS. Replace when it offers SHA-256.
function Test-DownloadChecksum {
    [Diagnostics.CodeAnalysis.SuppressMessageAttribute('PSAvoidUsingBrokenHashAlgorithms', '', Justification = 'Match the provider checksum only. HTTPS authenticates the source.')]
    param($Path, $Expected)
    return (Get-FileHash $Path -Algorithm MD5).Hash -eq $Expected
}
foreach ($id in 'stone_fire_pit', 'wooden_lantern_01', 'rock_moss_set_01', 'wooden_bucket_01', 'wooden_crate_01', 'pine_bark') {
    $files = Invoke-RestMethod "https://api.polyhaven.com/files/$id" -TimeoutSec 90
    $size = if ($id -eq 'stone_fire_pit') { '2k' } else { '1k' }
    $inputs = @{}
    if ($id -ne 'pine_bark') {
        $inputs["$id.gltf"] = $files.gltf.$size.gltf
        $inputs["$id.bin"] = $files.gltf.$size.gltf.include."$id.bin"
    }
    foreach ($map in 'Diffuse', 'nor_dx', 'arm') {
        $inputs["${id}_$map.jpg"] = $files.$map.$size.jpg
    }
    foreach ($entry in $inputs.GetEnumerator()) {
        $path = "Saved/$($entry.Key)"
        if ((Test-Path $path) -and (Test-DownloadChecksum -Path $path -Expected $entry.Value.md5)) { continue }
        Invoke-WebRequest $entry.Value.url -OutFile $path -TimeoutSec 180
        if (!(Test-DownloadChecksum -Path $path -Expected $entry.Value.md5)) { throw "Checksum mismatch for $path" }
    }
}
Invoke-WebRequest https://opengameart.org/sites/default/files/fire.wav -OutFile Saved/fire.wav -TimeoutSec 180
& "$PSScriptRoot/FetchSteps.ps1"

# CC0 recordings. See docs/camp.md for authors and source pages.
$ErrorActionPreference = 'Stop'
New-Item -ItemType Directory -Force Saved | Out-Null
$files = @{
    'Fantozzi-footsteps.7z' = '415D360E0911C1C1C5355EE94023B772E6F4044F59B9B580610E7DBFFD1840FD'
    '03-footstep.ogg'       = '9817CC93897ED1DE5DA87675B26BE4196BFDA3DAA6F1DE9DC4398A68D250CDB9'
    '04-footstep.ogg'       = 'B373FF981E44D6F7BA2291225A4803078771029615ED81606136FDB9599906D5'
    '06-footstep.ogg'       = '39147CC1B98ABB4B5378AD07B15D50D18F2AA0F0FD2F5514F078C1E574D14773'
}
foreach ($name in $files.Keys) {
    $path = "Saved/$name"
    if ((Test-Path $path) -and (Get-FileHash $path).Hash -eq $files[$name]) { continue }
    Invoke-WebRequest "https://opengameart.org/sites/default/files/$name" -OutFile $path -TimeoutSec 180
    if ((Get-FileHash $path).Hash -ne $files[$name]) { throw "Checksum mismatch for $path" }
}
tar.exe -xf Saved/Fantozzi-footsteps.7z -C Saved 'Fantozzi-footsteps/flac/Fantozzi-Stone*'
if ($LASTEXITCODE) { throw 'Could not unpack the stone recordings' }

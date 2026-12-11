#requires -Version 7.2
param([switch]$SourceOnly)
$ErrorActionPreference = 'Stop'
Import-Module PSScriptAnalyzer -RequiredVersion 1.24.0
Push-Location (Split-Path $PSScriptRoot)
try {
    $format = (Get-Command clang-format.exe -ErrorAction Ignore).Source
    if (!$format) {
        $format = (Get-Item 'C:/Program Files/Microsoft Visual Studio/*/*/VC/Tools/Llvm/x64/bin/clang-format.exe' |
                Select-Object -Last 1).FullName
    }
    if ((& $format --version) -notmatch 'version 22\.1\.3(\s|$)') { throw 'Install clang-format 22.1.3' }
    $cpp = git ls-files -- '*.cpp' '*.h'
    $python = git ls-files -- '*.py'
    $scripts = git ls-files -- '*.ps1' '*.psm1' '*.psd1'
    if ($LASTEXITCODE -or !$cpp -or !$python -or !$scripts) { throw 'Missing tracked sources' }
    & $format --dry-run --Werror @cpp
    if ($LASTEXITCODE) { throw 'C++ formatting failed' }
    python -m ruff format --check @python
    if ($LASTEXITCODE) { throw 'Python formatting failed' }
    foreach ($file in $scripts) {
        $source = Get-Content $file -Raw
        if ((Invoke-Formatter -ScriptDefinition $source).Replace("`r`n", "`n") -cne $source.Replace("`r`n", "`n")) {
            throw "Run Invoke-Formatter on $file"
        }
    }
    git diff --check HEAD
    if ($LASTEXITCODE) { throw 'Whitespace check failed' }
    python -m ruff check @python
    if ($LASTEXITCODE) { throw 'Python lint failed' }
    foreach ($file in $scripts) {
        $issues = Invoke-ScriptAnalyzer -Path $file
        if ($issues) { $issues | Format-Table | Out-Host; throw "PowerShell analysis failed for $file" }
    }
    if ((python -m mypy --version) -notmatch '^mypy 1\.19\.1(\s|$)') { throw 'Install mypy 1.19.1' }
    python -m mypy @python
    if ($LASTEXITCODE) { throw 'Python type checking failed' }
    if (!$SourceOnly) {
        & "$PSScriptRoot/TestChecks.ps1"
        & "$PSScriptRoot/Scan.ps1"
    }
}
finally { Pop-Location }

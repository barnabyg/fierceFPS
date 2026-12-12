$format = (Get-Command clang-format.exe -ErrorAction Ignore).Source
if (!$format) {
    $format = (Get-Item 'C:/Program Files/Microsoft Visual Studio/*/*/VC/Tools/Llvm/x64/bin/clang-format.exe' |
            Select-Object -Last 1).FullName
}
if ((& $format --version) -notmatch 'version 22\.1\.3(\s|$)') { throw 'Install clang-format 22.1.3' }
$format

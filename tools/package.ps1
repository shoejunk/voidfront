param([ValidatePattern('^[A-Za-z0-9][A-Za-z0-9_-]*$')][string]$Name)
. "$PSScriptRoot/common.ps1"
Assert-RunningAllowed
$artifacts = Join-Path $Repo 'artifacts'
$out = Join-Path $artifacts 'package'
if ($Name) {
    $snapshot = Join-Path $artifacts $Name
    if (Test-Path -LiteralPath $snapshot) { throw "Package destination already exists: $snapshot" }
}
& "$PSScriptRoot/build.ps1" -Configuration Release
if ($Name) {
    # Publish only a complete export. Independent attempts use separate
    # staging directories and Directory.Move refuses an existing destination.
    $out = Join-Path $artifacts ('.export-' + [Guid]::NewGuid().ToString('N'))
}
New-Item -ItemType Directory -Force $out | Out-Null
Invoke-ProjectGodot @('--headless','--path',"$Repo/client",'--editor','--import')
Invoke-ProjectGodot @('--headless','--path',"$Repo/client",'--export-release','Windows Desktop',"$out/Voidfront.exe")
Copy-Item "$Repo/PLAY.md" $out
Copy-Item "$Repo/third_party/GODOT_CPP_LICENSE.md" $out
& "$Repo/build/windows/sim/Release/voidfront_headless.exe" --map economy --seed 42 --ticks 1200 --record "$out/glass-reach-opening.vfr"
Assert-NativeExit 'Record the example Glass Reach opening'
if ($Name) {
    $expected = 'Voidfront.exe','Voidfront.pck','voidfront_bridge.dll','PLAY.md','GODOT_CPP_LICENSE.md','glass-reach-opening.vfr'
    $files = @(Get-ChildItem -LiteralPath $out -Force)
    if ((Compare-Object $expected $files.Name) -or ($files | Where-Object { $_.PSIsContainer -or !$_.Length })) {
        throw "Incomplete or unexpected Windows package contents in $out"
    }
    if ((Get-FileHash "$out/voidfront_bridge.dll").Hash -ne (Get-FileHash "$Repo/client/bin/Release/voidfront_bridge.dll").Hash) {
        throw "Exported bridge differs from the Release build in $out"
    }
    [IO.Directory]::Move($out, $snapshot)
    $out = $snapshot
}
Write-Output "Package: $out/Voidfront.exe"

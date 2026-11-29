. "$PSScriptRoot/common.ps1"
Assert-RunningAllowed
& "$PSScriptRoot/build.ps1" -Configuration Release
$out = Join-Path $Repo 'artifacts/package'
New-Item -ItemType Directory -Force $out | Out-Null
Invoke-ProjectGodot @('--headless','--path',"$Repo/client",'--editor','--import')
Invoke-ProjectGodot @('--headless','--path',"$Repo/client",'--export-release','Windows Desktop',"$out/Voidfront.exe")
Copy-Item "$Repo/PLAY.md" $out
Copy-Item "$Repo/third_party/GODOT_CPP_LICENSE.md" $out
& "$Repo/build/windows/sim/Release/voidfront_headless.exe" --map economy --seed 42 --ticks 1200 --record "$out/glass-reach-opening.vfr"
Assert-NativeExit 'Record the example Glass Reach opening'
Write-Output "Package: $out/Voidfront.exe"

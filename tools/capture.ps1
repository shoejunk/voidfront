param([switch]$Packaged,[switch]$Movie,[switch]$Movement,[switch]$Crowd,[switch]$Scale,[switch]$Economy,[switch]$Production,[switch]$Flux,[switch]$Match,[switch]$Victory,[switch]$Exploration,[switch]$Queue,[switch]$NetworkReturn,[switch]$MatchRealtime,[ValidateRange(1,250)][int]$UnitsPerTeam=250,[int]$Ticks=400,[string]$Name='runtime',[switch]$CameraEdge,[ValidatePattern('^[1-9][0-9]{1,4}x[1-9][0-9]{1,4}$')][string]$Resolution='1920x1080',[string]$PackagePath='artifacts/package/Voidfront.exe')
. "$PSScriptRoot/common.ps1"
Assert-RunningAllowed
Assert-Godot
if ($CameraEdge) {
    if ($Movement -or $Crowd -or $Scale -or $Economy -or $Production -or $Flux -or $Match -or $Victory -or $Exploration -or $Queue -or $NetworkReturn -or $MatchRealtime) { throw 'CameraEdge requires its own offline fixture.' }
    if (-not $PSBoundParameters.ContainsKey('Ticks')) { $Ticks = 10000 }
    if ($Ticks -lt 1 -or $Ticks -gt 10000) { throw 'CameraEdge requires 1..10000 ticks.' }
}
if (($Queue -or $NetworkReturn) -and ($Movement -or $Crowd -or $Scale -or $Economy -or $Production -or $Flux -or $Match -or $Victory -or $Exploration -or $MatchRealtime -or ($Queue -and $NetworkReturn))) { throw 'Queue and NetworkReturn require separate fixtures.' }
if ($Queue -and ($Ticks -lt 300 -or $Ticks -gt 2000)) { throw 'Queue capture requires 300..2000 ticks.' }
if ($Exploration -and ($Victory -or $Match -or $Production -or $Economy -or $Movement -or $Crowd -or $Scale)) { throw 'Exploration requires its own fixture.' }
if ($Victory -and $Match) { throw 'Choose Victory or Match.' }
if ($Victory) { $Match = $true }
if ($MatchRealtime -and -not $Match) { throw 'MatchRealtime requires Match.' }
if ($Match -and ($Production -or $Economy -or $Movement -or $Crowd -or $Scale -or $Ticks -lt 1 -or $Ticks -gt 12000)) { throw 'Match capture requires its own 1..12000 tick fixture.' }
if ($Flux -and ($Production -or $Economy -or $Match -or $Movement -or $Crowd -or $Scale -or $Ticks -lt 1 -or $Ticks -gt 6000)) { throw 'Flux capture requires its own 1..6000 tick fixture.' }
if ($Production -and ($Economy -or $Movement -or $Crowd -or $Scale -or $Ticks -lt 1 -or $Ticks -gt 2400)) { throw 'Production capture requires its own 1..2400 tick fixture.' }
if ($Economy -and ($Movement -or $Crowd -or $Scale -or $Ticks -lt 1 -or $Ticks -gt 2400)) { throw 'Economy capture requires its own 1..2400 tick fixture.' }
if ($Movement -and ($Ticks -lt 1 -or $Ticks -gt 600)) { throw 'Movement capture requires 1..600 ticks.' }
if ($Crowd -and ($Movement -or $Ticks -lt 1 -or $Ticks -gt 600)) { throw 'Crowd capture requires its own 1..600 tick fixture.' }
if ($Scale -and ($Movement -or $Crowd -or $Ticks -lt 200 -or $Ticks -gt 1000)) { throw 'Scale capture requires its own 200..1000 tick fixture.' }
if ($Name -notmatch '^[a-zA-Z0-9_-]+$') { throw 'Capture name must contain only letters, digits, underscores and hyphens.' }
$out = Join-Path $Repo 'artifacts'
New-Item -ItemType Directory -Force $out | Out-Null
if (-not $Packaged -and $PSBoundParameters.ContainsKey('PackagePath')) { throw 'PackagePath requires Packaged.' }
$executable = if ($Packaged) { (Resolve-Path -LiteralPath ([IO.Path]::Combine($Repo, $PackagePath))).Path } else { $Toolchain.godot_console }
$payload = @{}
if ($Packaged) {
    foreach ($file in @($executable, [IO.Path]::ChangeExtension($executable, 'pck'), (Join-Path (Split-Path $executable) 'voidfront_bridge.dll'))) {
        $payload[$file] = (Get-FileHash -LiteralPath $file -ErrorAction Stop).Hash.ToLowerInvariant()
    }
}
$arguments = @('--log-file',"$out/$Name-engine.log",'--resolution',$Resolution)
if (-not $Packaged) { $arguments += @('--path',"$Repo/client") }
if ($Movie) { $arguments += @('--write-movie',"$out/$Name.avi",'--fixed-fps','60') }
$smokeOption = if ($CameraEdge) { '--camera-edge-smoke' } elseif ($Queue) { '--queue-smoke' } elseif ($NetworkReturn) { '--network-return-smoke' } elseif ($Exploration) { '--exploration-smoke' } elseif ($Victory) { '--victory-smoke' } elseif ($Match) { '--match-smoke' } elseif ($Flux) { '--flux-smoke' } elseif ($Production) { '--production-smoke' } elseif ($Economy) { '--economy-smoke' } elseif ($Scale) { '--scale-smoke' } elseif ($Movement) { '--movement-smoke' } elseif ($Crowd) { '--crowd-smoke' } else { '--smoke' }
$arguments += @('--',$smokeOption,"--ticks=$Ticks","--capture=$out/$Name.png","--report=$out/$Name.json")
if ($NetworkReturn) {
    $reservations = @()
    try {
        for ($i = 0; $i -lt 2; $i++) {
            $socket = New-Object System.Net.Sockets.UdpClient
            $socket.Client.Bind((New-Object System.Net.IPEndPoint([System.Net.IPAddress]::Loopback, 0)))
            $reservations += $socket
        }
        $arguments += @('--player=1', "--port=$($reservations[0].Client.LocalEndPoint.Port)", "--remote-port=$($reservations[1].Client.LocalEndPoint.Port)")
    } finally { foreach ($socket in $reservations) { $socket.Close() } }
}
if ($Scale) { $arguments += "--units-per-team=$UnitsPerTeam" }
if ($MatchRealtime) { $arguments += "--match-realtime" }
$originalAppData = $env:APPDATA
if (Test-Path "$out/$Name.json") { Remove-Item -LiteralPath "$out/$Name.json" }
try {
    $env:APPDATA = Join-Path $out 'godot-profile'
    $process = Start-Process -FilePath $executable -ArgumentList $arguments -WindowStyle Hidden -PassThru -RedirectStandardOutput "$out/$Name-stdout.log" -RedirectStandardError "$out/$Name-stderr.log"
    $null = $process.Handle # cache the handle so Windows PowerShell 5.1 can read ExitCode after exit
    Write-Output "Capture process: $($process.Id)"
    $timer = [Diagnostics.Stopwatch]::StartNew()
    $peakResident = 0L
    # Offline movie encoding can run slower than the fixed simulation clock.
    # Scale only the helper watchdog; tick counts and gameplay budgets stay fixed.
    $watchdogSeconds = if ($Movie) { [Math]::Max(180, [Math]::Ceiling($Ticks / 20.0 * 4 + 60)) } elseif ($Match -or $Flux) { [Math]::Max(180, [Math]::Ceiling($Ticks / 20.0 + 90)) } elseif ($Scale) { 300 } else { 180 }
    while (-not $process.WaitForExit(1000)) {
        $process.Refresh()
        $peakResident = [Math]::Max($peakResident, $process.PeakWorkingSet64)
        if ($timer.Elapsed.TotalSeconds -gt $watchdogSeconds) {
            $process.Kill()
            throw 'Owned capture process exceeded its bounded smoke watchdog.'
        }
    }
    $process.WaitForExit() # populate ExitCode reliably after the polling loop
    $hostData = @{ wall_seconds=$timer.Elapsed.TotalSeconds; peak_resident_bytes=$peakResident; movie=[bool]$Movie; source='Windows process PeakWorkingSet64 sampled once per second' }
    $hostData.requested_resolution = $Resolution
    $hostData.executable = $executable
    if ($Packaged) {
        foreach ($file in $payload.Keys) {
            if ((Get-FileHash -LiteralPath $file -ErrorAction Stop).Hash -ne $payload[$file]) {
                throw "Packaged file changed during capture: $file"
            }
        }
        $hostData.package = $payload
    }
    $hostData | ConvertTo-Json | Set-Content "$out/$Name-host.json"
    if ($process.ExitCode -ne 0) { throw "Runtime smoke failed ($($process.ExitCode)); inspect artifacts/$Name logs." }
    $errors = Get-Content "$out/$Name-stderr.log" | Where-Object { $_ -match '^(SCRIPT ERROR:|ERROR:)' -and $_ -notmatch '^ERROR: Failed to read the root certificate store\.' }
    if ($errors) { throw "Runtime reported errors: $($errors -join ' | ')" }
    if (-not (Test-Path "$out/$Name.json")) { throw 'Runtime exited without smoke report.' }
    $report = Get-Content "$out/$Name.json" -Raw | ConvertFrom-Json
    if (-not $report.ok) { throw 'Runtime smoke assertions failed.' }
    Write-Output (Get-Content "$out/$Name.json" -Raw)
} finally { $env:APPDATA = $originalAppData }

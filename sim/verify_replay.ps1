param(
    [Parameter(Mandatory=$true)][string]$Executable,
    [Parameter(Mandatory=$true)][string]$OutputDirectory
)
$ErrorActionPreference = 'Stop'
if (Test-Path (Join-Path (Split-Path $PSScriptRoot) '.voidfront-agent/STOP')) { throw 'Voidfront STOP switch is present.' }
New-Item -ItemType Directory -Force $OutputDirectory | Out-Null
$recordPath = Join-Path $OutputDirectory 'record.vfr'
$recordTrace = Join-Path $OutputDirectory 'record.trace'
$replayTrace = Join-Path $OutputDirectory 'replay.trace'
& $Executable --ticks 2000 --seed 42 --record $recordPath --trace $recordTrace
if ($LASTEXITCODE -ne 0) { throw 'Recording process failed' }
& $Executable --replay $recordPath --trace $replayTrace
if ($LASTEXITCODE -ne 0) { throw 'Replay process failed' }
if ((Get-FileHash $recordTrace).Hash -ne (Get-FileHash $replayTrace).Hash) { throw 'Record and replay traces differ' }
[byte[]]$golden = [IO.File]::ReadAllBytes($recordPath)
if ($golden[3] -ne 3 -or [BitConverter]::ToUInt32($golden,32) -ne 0) { throw 'Fresh Foundry recording must identify its content and map' }
$headerSize = 36
$firstUnitOffset = $headerSize + 4 + 26
$lastUnitOffset = $firstUnitOffset + 4 * ([BitConverter]::ToUInt32($golden,$firstUnitOffset - 4) - 1)
$rejected = 0
function Reject-Replay([string]$Name, [byte[]]$Bytes) {
    $invalidPath = Join-Path $OutputDirectory "$Name.vfr"
    [IO.File]::WriteAllBytes($invalidPath, $Bytes)
    # Rejection writes to stderr by design; Windows PowerShell 5.1 would otherwise treat it as terminating.
    $previous = $ErrorActionPreference; $ErrorActionPreference = 'Continue'
    $diagnostic = & $Executable --replay $invalidPath 2>&1
    $ErrorActionPreference = $previous
    if ($LASTEXITCODE -eq 0) { throw "Malformed replay accepted: $Name" }
    $script:rejected++
    Write-Output "$Name rejected: $diagnostic"
}
foreach ($length in @(0, 3, 20, 23, 24, 31, 35, ($golden.Length - 1))) {
    $prefix = New-Object byte[] $length
    [Array]::Copy($golden, $prefix, $length)
    Reject-Replay "truncated-$length" $prefix
}
foreach ($mutation in @(
    @{ Name='protocol-version'; Offset=4; Value=999 },
    @{ Name='zero-team-size'; Offset=12; Value=0 },
    @{ Name='zero-ticks'; Offset=16; Value=0 },
    @{ Name='frame-limit'; Offset=20; Value=100001 },
    @{ Name='unknown-map'; Offset=32; Value=999 },
    @{ Name='frame-length'; Offset=$headerSize; Value=4294967295 },
    @{ Name='command-after-end'; Offset=($headerSize + 8); Value=2000 },
    @{ Name='foreign-unit'; Offset=$lastUnitOffset; Value=7 }
)) {
    [byte[]]$bad = $golden.Clone()
    [byte[]]$value = [BitConverter]::GetBytes([uint32]$mutation.Value)
    [Array]::Copy($value, 0, $bad, $mutation.Offset, 4)
    Reject-Replay $mutation.Name $bad
}
[byte[]]$bad = $golden.Clone()
$bad[3] = 4
Reject-Replay 'container-version' $bad
[byte[]]$bad = $golden.Clone()
$bad[24] = $bad[24] -bxor 1
Reject-Replay 'wrong-content' $bad
Reject-Replay 'trailing-data' ([byte[]]($golden + 0))
# Existing Foundry VFR1 and VFR2 recordings still use the implicit map.
foreach ($version in 1,2) {
    $lastHeaderByte = if ($version -eq 1) {23} else {31}
    [byte[]]$legacy = $golden[0..$lastHeaderByte] + $golden[$headerSize..($golden.Length - 1)]
    $legacy[3] = $version
    $legacyPath = Join-Path $OutputDirectory "foundry-v$version.vfr"
    $legacyTrace = Join-Path $OutputDirectory "foundry-v$version.trace"
    [IO.File]::WriteAllBytes($legacyPath, $legacy)
    & $Executable --replay $legacyPath --trace $legacyTrace
    if ($LASTEXITCODE -ne 0 -or (Get-FileHash $legacyTrace).Hash -ne (Get-FileHash $recordTrace).Hash) { throw "Legacy Foundry VFR$version playback differs" }
}
# A valid replay with no frames must leave both teams idle: no generated AI.
[byte[]]$empty = $golden[0..($headerSize - 1)]
[Array]::Clear($empty, 20, 4)
$emptyPath = Join-Path $OutputDirectory 'empty-input.vfr'
$emptyTrace = Join-Path $OutputDirectory 'empty-input.trace'
[IO.File]::WriteAllBytes($emptyPath, $empty)
& $Executable --replay $emptyPath --trace $emptyTrace
if ($LASTEXITCODE -ne 0) { throw 'Valid zero-command replay failed' }
if ((Get-Content $emptyTrace -TotalCount 1) -eq (Get-Content $recordTrace -TotalCount 1)) { throw 'Replay unexpectedly generated AI inputs' }
Write-Output "PASS: separate record/replay traces match; $rejected malformed replays rejected; empty replay generates no AI"

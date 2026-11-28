$ErrorActionPreference = 'Stop'
$dir = Join-Path $env:RUNNER_TEMP 'TPFC Startup Test With Spaces'
if (Test-Path $dir) { throw 'Startup launcher test directory already exists.' }
New-Item -ItemType Directory -Path $dir | Out-Null
Copy-Item -LiteralPath 'startup/TPFCStartup.exe' -Destination $dir
Copy-Item -LiteralPath 'startup/startup_target_stub.exe' -Destination (Join-Path $dir 'TPFanControl.exe')
$process = Start-Process -FilePath (Join-Path $dir 'TPFCStartup.exe') -WorkingDirectory $env:RUNNER_TEMP -PassThru
if (-not $process.WaitForExit(15000)) { $process.Kill(); throw 'Startup launcher timed out.' }
if ($process.ExitCode -ne 0) { throw "Startup launcher returned $($process.ExitCode)." }
$marker = Join-Path $dir 'startup-test-marker.txt'
$deadline = [DateTime]::UtcNow.AddSeconds(10)
while (-not (Test-Path -LiteralPath $marker) -and [DateTime]::UtcNow -lt $deadline) { Start-Sleep -Milliseconds 100 }
if (-not (Test-Path -LiteralPath $marker)) { throw 'The launcher did not run the adjacent test application in its own working directory.' }
Write-Host 'Startup launcher opened the adjacent test application from a path containing spaces.'

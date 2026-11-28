$ErrorActionPreference = 'Stop'
$setup = (Resolve-Path 'dist/TPFanControl-Preview-Setup.exe').Path
$installDir = Join-Path $env:RUNNER_TEMP 'tpfc-setup-test'
if (Test-Path $installDir) { throw 'Test install directory already exists.' }

function Invoke-Installer([string]$path, [string[]]$arguments) {
    $process = Start-Process -FilePath $path -ArgumentList $arguments -Wait -PassThru
    if ($process.ExitCode -ne 0) { throw "Installer returned exit code $($process.ExitCode)." }
}

$installArgs = @('/VERYSILENT', '/SUPPRESSMSGBOXES', '/NORESTART', '/SP-', "/DIR=`"$installDir`"")
Invoke-Installer $setup $installArgs
foreach ($name in @('TPFanControl.exe', 'tpfcicon.exe', 'tpfcicon_noballons.exe', 'TPFanControl.ini', 'unins000.exe')) {
    if (-not (Test-Path -LiteralPath (Join-Path $installDir $name) -PathType Leaf)) { throw "Missing installed file: $name" }
}
$config = Join-Path $installDir 'TPFanControl.ini'
$marker = 'user-configuration-preservation-test'
Set-Content -LiteralPath $config -Value $marker
Invoke-Installer $setup $installArgs
if ((Get-Content -LiteralPath $config -Raw).Trim() -ne $marker) { throw 'Upgrade overwrote the existing configuration.' }
Invoke-Installer (Join-Path $installDir 'unins000.exe') @('/VERYSILENT', '/SUPPRESSMSGBOXES', '/NORESTART')
if (-not (Test-Path -LiteralPath $config)) { throw 'Uninstall removed the user configuration.' }
if (Test-Path -LiteralPath (Join-Path $installDir 'TPFanControl.exe')) { throw 'Uninstall left the application executable installed.' }
if ((Get-Content -LiteralPath $config -Raw).Trim() -ne $marker) { throw 'Uninstall modified the user configuration.' }
Write-Host 'Install, upgrade preservation and uninstall preservation checks passed.'

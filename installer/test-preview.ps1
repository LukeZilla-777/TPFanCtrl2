$ErrorActionPreference = 'Stop'
$setup = (Resolve-Path 'dist/TPFanControl-Preview-Setup.exe').Path
$installDir = Join-Path $env:RUNNER_TEMP 'tpfc-setup-test'
$startupLink = Join-Path ([Environment]::GetFolderPath('Startup')) 'TPFanControl Preview (Startup).lnk'
if (Test-Path $installDir) { throw 'Test install directory already exists.' }
if (Test-Path $startupLink) { throw 'Test startup shortcut already exists.' }

function Invoke-Installer([string]$path, [string[]]$arguments) {
    $process = Start-Process -FilePath $path -ArgumentList $arguments -Wait -PassThru
    if ($process.ExitCode -ne 0) { throw "Installer returned exit code $($process.ExitCode)." }
}

$installArgs = @('/VERYSILENT', '/SUPPRESSMSGBOXES', '/NORESTART', '/SP-', "/DIR=`"$installDir`"")
Invoke-Installer $setup $installArgs
if (Test-Path $startupLink) { throw 'Startup must be opt-in on a fresh installation.' }
foreach ($name in @('TPFanControl.exe', 'tpfcicon.exe', 'tpfcicon_noballons.exe', 'TPFanControl.ini', 'unins000.exe')) {
    if (-not (Test-Path -LiteralPath (Join-Path $installDir $name) -PathType Leaf)) { throw "Missing installed file: $name" }
}
$config = Join-Path $installDir 'TPFanControl.ini'
$marker = 'user-configuration-preservation-test'
Set-Content -LiteralPath $config -Value $marker
Invoke-Installer $setup ($installArgs + @('/TASKS=startup'))
if ((Get-Content -LiteralPath $config -Raw).Trim() -ne $marker) { throw 'Upgrade overwrote the existing configuration.' }
if (-not (Test-Path -LiteralPath $startupLink)) { throw 'Opting in did not create the startup shortcut.' }
$shortcut = (New-Object -ComObject WScript.Shell).CreateShortcut($startupLink)
if ([IO.Path]::GetFileName($shortcut.TargetPath) -ine 'TPFCStartup.exe') { throw 'Startup shortcut has an unexpected target.' }
if ($shortcut.TargetPath -ine (Join-Path $installDir 'TPFCStartup.exe')) { throw 'Startup shortcut points outside the preview installation.' }
if ($shortcut.Arguments) { throw 'Startup shortcut has unexpected arguments.' }
if (-not (Test-Path -LiteralPath (Join-Path $installDir 'TPFCStartup.exe'))) { throw 'Startup helper is missing.' }
Invoke-Installer (Join-Path $installDir 'unins000.exe') @('/VERYSILENT', '/SUPPRESSMSGBOXES', '/NORESTART')
if (-not (Test-Path -LiteralPath $config)) { throw 'Uninstall removed the user configuration.' }
if (Test-Path -LiteralPath (Join-Path $installDir 'TPFanControl.exe')) { throw 'Uninstall left the application executable installed.' }
if ((Get-Content -LiteralPath $config -Raw).Trim() -ne $marker) { throw 'Uninstall modified the user configuration.' }
if (Test-Path -LiteralPath $startupLink) { throw 'Uninstall left the startup shortcut behind.' }
Write-Host 'Install, upgrade preservation and uninstall preservation checks passed.'

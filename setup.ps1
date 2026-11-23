#Requires -Version 5.1
<#
.SYNOPSIS
    Installs and verifies the Windows toolchain for the N-Body simulator.

.DESCRIPTION
    Installs Git, CMake, Python 3.12, the Visual Studio 2022 Build Tools with the
    C++ workload, and Claude Code. Anything already installed is skipped, so the
    script is safe to run more than once. Use -Build to also configure, build,
    and run the project.

    Windows may show UAC prompts for the Visual Studio Build Tools installer.
    You do not need to run PowerShell as Administrator.

.EXAMPLE
    powershell -ExecutionPolicy Bypass -File .\setup.ps1

.EXAMPLE
    powershell -ExecutionPolicy Bypass -File .\setup.ps1 -Build -SkipClaude
#>
[CmdletBinding()]
param(
    [switch]$SkipClaude,
    [switch]$Build
)

# Native commands (winget, cmake) report failure through $LASTEXITCODE, which
# we check explicitly. 'Stop' would turn their stderr output into terminating errors.
$ErrorActionPreference = 'Continue'

$RepoRoot   = $PSScriptRoot
$MinCMake   = [version]'3.20'

function Write-Step([string]$Message) { Write-Host "`n==> $Message" -ForegroundColor Cyan }
function Write-Ok([string]$Message)   { Write-Host "    [ok]   $Message" -ForegroundColor Green }
function Write-Skip([string]$Message) { Write-Host "    [skip] $Message" -ForegroundColor DarkGray }

function Update-SessionPath {
    # Installers update the registry PATH, but this shell keeps the old one.
    $machine = [Environment]::GetEnvironmentVariable('Path', 'Machine')
    $user    = [Environment]::GetEnvironmentVariable('Path', 'User')
    $env:Path = "$machine;$user"
}

function Test-Tool([string]$Name) {
    return [bool](Get-Command $Name -ErrorAction SilentlyContinue)
}

function Test-WingetPackage([string]$Id) {
    $output = winget list --id $Id --exact --accept-source-agreements 2>&1 | Out-String
    return ($output -match [regex]::Escape($Id))
}

function Invoke-WingetInstall {
    param(
        [Parameter(Mandatory)][string]$Id,
        [Parameter(Mandatory)][string]$Name,
        [string]$Override
    )
    Write-Step "Installing $Name"
    $wingetArgs = @(
        'install', '--id', $Id, '--exact',
        '--accept-package-agreements', '--accept-source-agreements'
    )
    if ($Override) { $wingetArgs += @('--override', $Override) }

    winget @wingetArgs
    if ($LASTEXITCODE -ne 0) {
        throw "winget failed installing $Name (exit code $LASTEXITCODE)."
    }
    Update-SessionPath
    Write-Ok "$Name installed"
}

function Test-VCBuildTools {
    $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
    if (-not (Test-Path $vswhere)) { return $false }
    $install = & $vswhere -latest -products * `
        -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 `
        -property installationPath
    return [bool]$install
}

function Get-CMakeVersion {
    if (-not (Test-Tool 'cmake')) { return $null }
    $line = (cmake --version | Select-Object -First 1)
    if ($line -match '(\d+\.\d+(\.\d+)?)') { return [version]$Matches[1] }
    return $null
}

function Test-Python {
    # The Windows "python" alias can exist without a real interpreter behind it.
    if (-not (Test-Tool 'python')) { return $false }
    return ((python --version 2>&1 | Out-String) -match 'Python 3')
}

# ---------------------------------------------------------------------------

Update-SessionPath

Write-Step "Checking prerequisites"
if (-not (Test-Tool 'winget')) {
    throw "winget was not found. Install 'App Installer' from the Microsoft Store, then re-run this script."
}
Write-Ok "winget found"

# Git
if (Test-Tool 'git') {
    Write-Skip "Git already installed ($(git --version))"
} else {
    Invoke-WingetInstall -Id 'Git.Git' -Name 'Git for Windows'
}

# CMake (needs 3.20+ for this project)
$cmakeVersion = Get-CMakeVersion
if ($cmakeVersion -and $cmakeVersion -ge $MinCMake) {
    Write-Skip "CMake $cmakeVersion already installed"
} else {
    if ($cmakeVersion) { Write-Host "    CMake $cmakeVersion is older than $MinCMake; upgrading." }
    Invoke-WingetInstall -Id 'Kitware.CMake' -Name 'CMake'
}

# Python (used later for plotting)
if (Test-Python) {
    Write-Skip "Python already installed ($(python --version 2>&1))"
} else {
    Invoke-WingetInstall -Id 'Python.Python.3.12' -Name 'Python 3.12'
}

# Visual Studio Build Tools with the C++ workload (MSVC compiler + Windows SDK)
Write-Step "Visual Studio 2022 Build Tools (C++ workload)"
if (Test-VCBuildTools) {
    Write-Skip "C++ build tools already installed"
} else {
    Invoke-WingetInstall `
        -Id 'Microsoft.VisualStudio.2022.BuildTools' `
        -Name 'Visual Studio 2022 Build Tools' `
        -Override '--wait --add Microsoft.VisualStudio.Workload.VCTools --includeRecommended'
}

# Claude Code
if ($SkipClaude) {
    Write-Skip "Claude Code (-SkipClaude)"
} elseif (Test-Tool 'claude') {
    Write-Skip "Claude Code already installed"
} else {
    Write-Step "Installing Claude Code"
    try {
        Invoke-RestMethod -Uri 'https://claude.ai/install.ps1' -ErrorAction Stop | Invoke-Expression
        Update-SessionPath
        Write-Ok "Claude Code installed"
    } catch {
        Write-Warning "Claude Code install failed: $($_.Exception.Message)"
        Write-Warning "Install it manually with: irm https://claude.ai/install.ps1 | iex"
    }
}

# ---------------------------------------------------------------------------

Write-Step "Verifying toolchain"
$checks = [ordered]@{
    'git'    = { git --version }
    'cmake'  = { cmake --version | Select-Object -First 1 }
    'python' = { python --version 2>&1 }
    'claude' = { claude --version 2>&1 }
}
$failed = @()
foreach ($tool in $checks.Keys) {
    if (-not (Test-Tool $tool)) {
        if ($tool -eq 'claude' -and $SkipClaude) { continue }
        Write-Host "    [FAIL] $tool not found on PATH" -ForegroundColor Red
        $failed += $tool
        continue
    }
    $version = & $checks[$tool] | Out-String
    Write-Ok "$tool : $($version.Trim())"
}
if (-not (Test-VCBuildTools)) {
    Write-Host "    [FAIL] C++ build tools not detected (run vswhere check in the README)" -ForegroundColor Red
    $failed += 'vc-build-tools'
} else {
    Write-Ok "C++ build tools detected"
}

if ($failed.Count -gt 0) {
    Write-Host "`nSome tools are missing: $($failed -join ', ')." -ForegroundColor Yellow
    Write-Host "Close this terminal, open a new one, and re-run the script."
    exit 1
}

# ---------------------------------------------------------------------------

if ($Build) {
    Write-Step "Configuring, building, and running nbody"
    Push-Location $RepoRoot
    try {
        cmake -S . -B build
        if ($LASTEXITCODE -ne 0) { throw "CMake configure failed (exit code $LASTEXITCODE)." }

        cmake --build build --config Release
        if ($LASTEXITCODE -ne 0) { throw "Build failed (exit code $LASTEXITCODE)." }

        & .\build\Release\nbody.exe
        if ($LASTEXITCODE -ne 0) { throw "nbody.exe exited with code $LASTEXITCODE." }
        Write-Ok "nbody ran successfully"
    } finally {
        Pop-Location
    }
}

Write-Host "`nSetup complete." -ForegroundColor Green
if (-not $Build) {
    Write-Host "Build the project with: powershell -ExecutionPolicy Bypass -File .\setup.ps1 -Build"
}
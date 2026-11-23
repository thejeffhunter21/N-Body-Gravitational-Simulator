# N-Body Gravitational Simulator

A portable C++20 gravitational N-body simulator. It is the first project in a
computational physics and software engineering curriculum: Stage 1 builds a
validated Newtonian N-body simulation with numerical integration, automated
tests, and CI.

## Status

| Milestone | Description | Status |
|---|---|---|
| 0 | CMake project with a C++20 executable | In progress |
| 1 | Automated test framework | Not started |
| 2 | `Body` type (mass, position, velocity) | Not started |
| 3 | Gravitational acceleration and two-body orbit | Not started |
| 4 | Leapfrog integration, energy and momentum checks | Not started |

## Quick start (Windows)

The setup script installs everything the project needs and verifies it.

```powershell
powershell -ExecutionPolicy Bypass -File .\setup.ps1
```

It installs:

- Git for Windows
- CMake 3.20 or newer
- Python 3.12
- Visual Studio 2022 Build Tools with the C++ workload (MSVC compiler and Windows SDK)
- Claude Code (the `claude` command-line assistant)

Options:

| Flag | Effect |
|---|---|
| `-SkipClaude` | Don't install Claude Code |
| `-Build` | After installing, configure, build, and run the project |

Anything already installed is skipped, so the script is safe to re-run.
Visual Studio Build Tools may show UAC prompts. You don't need to run
PowerShell as Administrator. Open a **new** terminal after the script finishes so
the updated PATH takes effect.

### Requirements

- Windows 10 (version 1809 or later) or Windows 11
- `winget` (included with the Microsoft **App Installer** package)

## Building manually

```powershell
cmake -S . -B build
cmake --build build --config Release
.\build\Release\nbody.exe
```

The Visual Studio generator is multi-config. That's why you pass
`--config Release` at build time, and why the executable lands in
`build\Release\`.

To check that the C++ build tools are installed:

```powershell
& "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property displayName
```

If this prints nothing, the C++ workload is missing. Run the setup script or
install Visual Studio Build Tools with the "Desktop development with C++" workload.

## Project layout

```
.
├── CMakeLists.txt   # build configuration (C++20, warnings enabled)
├── setup.ps1        # Windows toolchain installer and verifier
├── src/
│   └── main.cpp     # executable entry point
├── .gitignore       # ignores build outputs and Visual Studio user files
└── README.md
```

## Building on other platforms

Only Windows is documented so far. The CMake project is portable, and macOS
(Apple Clang) and Linux/WSL2 setup instructions will be added when the project
first builds there.

## Roadmap

Development follows six stages. This repo covers Stage 1, which runs from
toolchain setup through validated N-body integration. See the milestone table
above for current progress.

## License

Not yet chosen.

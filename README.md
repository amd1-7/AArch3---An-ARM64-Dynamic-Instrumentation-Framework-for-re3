# AArch3---An-ARM64-Dynamic-Instrumentation-Framework-for-re3

## About

A personal project to learn how to use **macOS Mach modules** (`task_for_pid`, `mach_vm_read`, `mach_vm_write`) and how to **get into a remote process** on Apple Silicon.

The test target is [re3](https://github.com/hottabxp/re3), a reimplementation of GTA III. The game's cheat codes are rebuilt from the outside, by reading/writing its memory or calling its functions.

> ⚠️ You need the **original game files** (GTA III) to run re3. They are not included here.

## How it works

- **`scanner/`**: LLDB scripts that attach to the game, get the PID and the pointers (`FindPlayerPed()`, `CWorld::Players[0]`), and compute the field offsets (health, armour, money, weapons).
- **`engine/`**: C++17 core. The `Cheat` class wraps the Mach calls. Each cheat inherits from it and writes to `pointer + offset` in the game process.
- **`framework/`**: native modules exposed to Python with pybind11, driven by `main.py`.
- **`GIVEUSATANK`**: a `dylib` loaded *inside* the game. It finds the game's `SpawnCar` function with `dlsym` and starts a local TCP server (`127.0.0.1:4444`). When it receives a byte, it spawns a Rhino on the main thread (`dispatch_async`).

## Tools used

| Tool | Use |
|------|-----|
| **Mach API** | Read/write memory of the remote process |
| **LLDB** | Attach to the game, find pointers and offsets |
| **C++17** + **CMake** | Engine and build |
| **pybind11** | C++ to Python bindings |
| **Python** + **uv** | Menu, scripts, dependencies |
| **spdlog** | C++ logs |
| **loguru** / **python-dotenv** | Python logs and config |
| **GoogleTest** | Unit tests (the build only runs if they pass) |
| **GitHub Actions** | CI on macOS |

## Requirements:
 - **uv**: I use uv as package manager.
- **lldb**: lldb is native debugger of Apple Silicon Macos but it is unvailable into PyPi's package.
so to get lldb into your venv you must do this.
```bash
lldb -P > "$(.venv/bin/python -c 'import site; print(site.getsitepackages()[0])')/lldb.pth" # with python 3.9
```

## Reverse To-Do:
   | Effect                          | Code              |
|----------------------------------|-------------------|
| Get all weapons                  | `GUNSGUNSGUNS` ✅   |
| Restore health                   | `GESUNDHEIT`✅|
| Full armour                      | `TORTOISE`✅|
| Get $250,000                     | `BITCH&MONEY`✅ |
| Spawn a tank                     | `GIVEUSATANK` ✅    |
| Flying cars                      | `CHITTYCHITTYBB`  |
| All pedestrians attack           | `ITSALLGOINGMAAAD`|
| Max wanted level                 | `MOREPOLICEPLEASE`|
| Remove wanted level              | `NOPOLICEPLEASE`  |
| All cars explode                 | `BANGBANGBANG`    |

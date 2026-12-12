# Double-Slit Experiment

A desktop simulation of the double-slit experiment that shows the wave/particle
duality of light (Problem Solving Methods, Assignment 0).
The full assignment text is in [ProblemStatement.md](ProblemStatement.md).

> Work in progress. So far the project has its build setup, the three layers
> and the first tests. The simulation and the GUI come in later commits.

## Architecture

The code is split into three layers. Each layer only uses the layer below it.

| Folder      | Layer             | Uses         |
|-------------|-------------------|--------------|
| `gui/`      | user interface    | `services/`  |
| `services/` | physics and logic | `maths/`     |
| `maths/`    | own maths library | nothing      |

Tests live in `tests/` (one folder per layer) and use GoogleTest.

## Requirements

- A C++20 compiler
- CMake 3.25 or newer
- gcovr (only for the coverage report)

GoogleTest is downloaded automatically by CMake on the first build,
so you don't need to install it.

**macOS**

```bash
xcode-select --install
```
```bash
brew install cmake gcovr
```

**Linux (Ubuntu / Debian)**

```bash
sudo apt install build-essential cmake gcovr
```

## Build and run

Clone the project, then run the other commands from inside its folder.

```bash
git clone https://github.com/tea-timbus/DoubleSlitExperiment.git
```
```bash
cd DoubleSlitExperiment
```
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
```
```bash
cmake --build build -j
```
```bash
./build/gui/double_slit
```

In CLion: open the folder, wait for CMake to load, then pick `dse_gui` and press Run.

## Tests

```bash
ctest --test-dir build --output-on-failure
```

Each test has a label, so one layer can be tested on its own:

```bash
ctest --test-dir build -L maths
```
```bash
ctest --test-dir build -L services
```

## Coverage report

```bash
./scripts/coverage.sh
```

This builds the project in `build-coverage/`, runs all tests and writes an HTML
report to [reports/coverage/index.html](reports/coverage/index.html).
It covers the `maths/` and `services/` code and fails if line coverage is
below 99 %. The latest report is committed in the repository.

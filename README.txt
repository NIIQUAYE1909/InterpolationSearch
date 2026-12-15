PROJECT: Interpolation Search Visualiser
COURSE:  CE/DS 373 - Data Structures and Algorithms (Group 9, Searching)
GROUP MEMBERS: <name - index number> (fill in all members)

LANGUAGE / VERSION: C++17 (GCC 9+, Clang 10+ or MSVC 2019+)
GUI FRAMEWORK:      raylib 5.5 + raygui 4.0 (downloaded automatically by CMake)
BUILD SYSTEM:       CMake 3.16+

DEPENDENCIES
  - A C++17 compiler, CMake, and Git (CMake uses it to download raylib/raygui).
  - Internet access the FIRST time you configure (raylib is then cached in build/).
  - Windows: Visual Studio Build Tools (MSVC) or MinGW-w64. Nothing else.
  - macOS:   Xcode command line tools (xcode-select --install) and cmake (brew install cmake).
  - Linux:   sudo apt install build-essential cmake git libx11-dev libxrandr-dev libxinerama-dev
                              libxcursor-dev libxi-dev libgl1-mesa-dev libxkbcommon-dev

COMPILATION AND EXECUTION (command line, from the project root folder)
  cmake -S Source_Code -B build -DCMAKE_BUILD_TYPE=Release
  cmake --build build --config Release
  Run the GUI:   build/interpolation_gui          (Windows MSVC: build\Release\interpolation_gui.exe)
  Run tests:     build/test_search                (writes test_results.csv in the current folder)
  Run benchmark: build/benchmark                  (writes benchmark_results.csv)

VS CODE
  1. Install the "CMake Tools" and "C/C++" extensions (recommended automatically).
  2. File > Open Folder > Group09_InterpolationSearch. Choose a compiler kit when asked.
  3. Click Build in the status bar, pick the target "interpolation_gui" (status bar), then press Launch (play icon).

FILES (Source_Code/)
  src/interpolation_search.hpp/.cpp   core algorithm (+ binary and linear search for comparison)
  src/main.cpp                        GUI
  tests/test_search.cpp               test table  -> test_results.csv
  benchmark/benchmark.cpp             raw performance data -> benchmark_results.csv
  CMakeLists.txt                      build configuration

USAGE GUIDE
  - The app opens with a default dataset and target; press Start to watch it run.
  - Dataset box + "Apply custom": whole numbers separated by commas/spaces (max 100).
    Click inside a text box to edit it. Unsorted input is sorted first (the algorithm requires it).
  - "Random" generates a dataset and picks a target; "Default" restores the demo.
  - Start / Pause / Resume / Step / Reset, and a speed slider.
  - Colours: gray = discarded, blue = current range, orange = probe, green = found.
  - The panel under the chart shows the current operation, comparison count,
    status and final result (found index or not found).

KNOWN LIMITATIONS
  - Integers only (magnitude up to 1,000,000,000). Maximum 100 elements in the GUI.
  - With duplicates, any one matching index may be reported (not necessarily the first).
  - Worst case is O(n) on heavily skewed data (see the "skewed" rows in benchmark_results.csv).
  - Not yet verified on a second computer: do this before submitting.

================================================================================
   ___ _   _ _____ ___ ___ ___  ___  _      _ _____ ___ ___  _  _
  |_ _| \ | |_   _| __| _ \ _ \/ _ \| |    /_\_   _|_ _/ _ \| \| |
   | ||  \| | | | | _||   /  _/ (_) | |__ / _ \| |  | | (_) | .` |
  |___|_|\__| |_| |___|_|_\_|  \___/|____/_/ \_\_| |___\___/|_|\_|
                  SEARCH VISUALISER  |  CE/DS 373  |  GROUP 9
================================================================================

PROJECT TITLE     : Interpolation Search Algorithm & Interactive Visualiser
SCHOOL            : University of Mines and Technology (UMaT), Tarkwa
DEPARTMENT        : Computing and Data Analytics
COURSE            : CE/DS 373 - Data Structures and Algorithms (Searching)
LECTURER          : Emmanuel Asante
GROUP             : Group 9
LANGUAGE / STD    : C++17 (GCC 9+, Clang 10+, or MSVC 2019+)
GUI FRAMEWORK     : raylib 5.5 + raygui 4.0 (auto-fetched via CMake)
BUILD SYSTEM      : CMake 3.16+ (Ninja, Makefiles, or Visual Studio generators)
LOGO & APP ICON   : Source_Code/assets/app_logo.png, app_icon.ico, app.rc, umat_logo.png

--------------------------------------------------------------------------------
1. GROUP MEMBERS
--------------------------------------------------------------------------------
  No.  Full Name                                Index Number
  ---  ---------------------------------------  -------------------
  1    Mortson Evangelina Nyanyuie              SRI.41.008.098.24
  2    Daniel Yaw Dadzie                        SRI.41.008.063.24
  3    Ahenkan Poku Adusei                      SRI.41.008.005.24
  4    Awuah Micheal Baffour                    SRI.41.008.046.24
  5    Nii Quaye Kingsley Asare                 SRI.41.008.102.24
  6    Annan Mensah Fred                        SRI.41.008.032.24

--------------------------------------------------------------------------------
2. PROJECT OVERVIEW
--------------------------------------------------------------------------------
This project provides a self-contained C++17 implementation, interactive GUI
visualiser, automated verification suite, and empirical benchmark for the
Interpolation Search algorithm.

Key highlights:
  * Pure Algorithm Core (isearch): Manual implementations of Interpolation
    Search, Insertion Sort (for optional GUI preprocessing), Binary Search,
    and Linear Search with no standard-library search/sort helpers.
  * Overflow-Safe Probing: Uses 64-bit integer arithmetic (long long) and an
    equal-endpoints guard (arr[high] == arr[low]) to prevent overflow and
    division by zero.
  * Strict Input Validation: Shared dataset and target parsers enforce integer
    formatting, +-1,000,000,000 value bounds, and ascending-order checks.
  * Interactive Visualiser (interpolation_gui): Real-time bar chart animation,
    step-by-step execution, live probe formula trace, custom/random datasets,
    and custom dark-mode branding with embedded app icon and header logo.
  * Verification & Benchmarking: 30 automated unit/validation tests and
    uniform vs. skewed comparative benchmarks against Binary and Linear Search.

--------------------------------------------------------------------------------
3. DIRECTORY STRUCTURE
--------------------------------------------------------------------------------
  Group09_InterpolationSearch/ (currently InterpolationSearch/)
    |-- README.txt                       Project documentation & build guide
    |-- Group_Contributions.docx         [Required for submission] Member log
    |-- Report/
    |     +-- Group09_InterpolationSearch_Report.docx        [Required]
    |-- Presentation/
    |     +-- Group09_InterpolationSearch_Presentation.pptx  [Required]
    |-- Screenshots/                     Captured GUI workflow screenshots
    +-- Source_Code/
          |-- CMakeLists.txt             CMake build & FetchContent config
          |-- assets/
          |     |-- app_logo.png         256x256 visualiser logo & window icon
          |     |-- app_icon.ico         Multi-resolution Windows icon
          |     |-- app.rc               Windows resource file for .exe icon
          |     +-- umat_logo.png        Official UMaT university crest
          |-- src/
          |     |-- interpolation_search.hpp   Core declarations & validators
          |     |-- interpolation_search.cpp   Algorithm & parser implementations
          |     +-- main.cpp                   raylib + raygui visualiser UI
          |-- tests/
          |     +-- test_search.cpp            30-case verification suite
          |-- benchmark/
          |     +-- benchmark.cpp              Performance & comparison harness
          |-- test_results.csv                 Generated test report table
          +-- benchmark_results.csv            Generated benchmark dataset

--------------------------------------------------------------------------------
4. DEPENDENCIES & PREREQUISITES
--------------------------------------------------------------------------------
General requirements (all platforms):
  * C++17-compatible compiler (GCC 9+, Clang 10+, or MSVC 2019+)
  * CMake 3.16 or newer
  * Git (used by CMake FetchContent to download raylib 5.5 and raygui 4.0)
  * Internet connection on the FIRST CMake configure (sources are cached inside
    build/_deps/ afterward for offline rebuilds)

Platform notes:
  * Windows: Visual Studio Build Tools (MSVC) OR MinGW-w64 (e.g. MSYS2 MinGW64).
             MinGW builds link the C/C++ runtime statically (-static), so the
             generated .exe files run standalone without extra MinGW DLLs.
  * macOS:   Xcode Command Line Tools (`xcode-select --install`) and CMake
             (`brew install cmake`).
  * Linux:   Build toolchain plus X11/OpenGL development headers:
               sudo apt install build-essential cmake git libx11-dev \
                 libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev \
                 libgl1-mesa-dev libxkbcommon-dev

--------------------------------------------------------------------------------
5. COMPILATION & EXECUTION
--------------------------------------------------------------------------------
Run the following commands from the project root folder (InterpolationSearch/):

  1) Configure (Release):
       cmake -S Source_Code -B build -DCMAKE_BUILD_TYPE=Release

     (Optional: using Ninja on MSYS2 MinGW64)
       cmake -S Source_Code -B build -G Ninja -DCMAKE_BUILD_TYPE=Release

     (Optional: build tests/benchmark only, without GUI/raylib download)
       cmake -S Source_Code -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_GUI=OFF

  2) Build all targets:
       cmake --build build --config Release

  3) Run executables:
     * GUI Visualiser:
         Linux/macOS : ./build/interpolation_gui
         Windows GCC : .\build\interpolation_gui.exe
         Windows MSVC: .\build\Release\interpolation_gui.exe

     * Automated Test Suite (run from Source_Code/ to update test_results.csv):
         cd Source_Code
         ../build/test_search          (Windows: ..\build\test_search.exe)

     * Performance Benchmark (run from Source_Code/ to update benchmark_results.csv):
         cd Source_Code
         ../build/benchmark            (Windows: ..\build\benchmark.exe)

VS Code setup:
  1. Install the recommended extensions ("CMake Tools" and "C/C++") from
     .vscode/extensions.json.
  2. Open the InterpolationSearch/ folder in VS Code and select a compiler kit.
  3. Build using the CMake status bar, select target "interpolation_gui", and
     click Launch.

--------------------------------------------------------------------------------
6. GUI USAGE GUIDE
--------------------------------------------------------------------------------
Upon launch, the visualiser loads a default sorted dataset (14 elements) and
target (66), ready for immediate demonstration.

Controls:
  * Dataset field + "Apply custom" : Enter whole numbers separated by commas,
    semicolons, or spaces (1 to 100 items, each within +-1,000,000,000).
    Unsorted input is automatically sorted via Insertion Sort with an onscreen
    notice explaining why sorting is required.
  * Target field : Whole number within +-1,000,000,000. Invalid or out-of-range
    input displays an error banner without discarding your input text.
  * "Random"     : Generates 10-20 unique sorted integers and selects a target.
  * "Default"    : Restores the predefined demonstration dataset and target.
  * "Start"      : Builds the execution trace (auto-sorting/validating any edits)
                   and runs the animation continuously.
  * "Pause/Resume" : Pauses or resumes an active search trace.
  * "Step"       : Advances exactly one algorithm snapshot (Start -> Probe ->
                   Range Update -> Found/Not Found).
  * "Reset"      : Clears the current trace while keeping the dataset/target.
  * "Speed"      : Adjusts playback interval from 1.0 s/step (slow) to 0.1 s/step.

Visual Indicators:
  * Blue bar         : Element inside the active search range [low, high]
  * Gray bar         : Element discarded from the search range
  * Orange bar + v   : Current probed position (pos)
  * Green bar        : Target found at this index
  * Dashed gold line : Target value level relative to dataset range
  * low / high tags  : Active boundary indices (displayed when n <= 30)
  * Bottom panel     : Live probe formula calculation, comparison counter,
                       step counter, element count, status pill, and result.

--------------------------------------------------------------------------------
7. TESTING & BENCHMARK SUMMARY
--------------------------------------------------------------------------------
  * Test Suite (test_search.cpp -> test_results.csv):
      30/30 test cases passing, covering: sorted mid/first/last positions,
      PRNG-generated random sorted data (present & absent), absent targets
      (below min, inside range, above max), empty and single-element arrays,
      duplicates and all-equal values, negative integers, large arrays
      (n = 100,000), skewed exponential data (2^i), unsorted & reverse-sorted
      rejection, Insertion Sort preprocessing, and 10 dataset/target input
      validation cases.

  * Benchmark (benchmark.cpp -> benchmark_results.csv):
      Compares Interpolation Search against Binary Search and Linear Search on
      nearly-uniform sorted arrays (n = 1,000 to 1,000,000; Linear skipped at
      n = 1,000,000) and skewed exponential arrays (2^i, n = 5 to 30).

--------------------------------------------------------------------------------
8. KNOWN LIMITATIONS & PRE-SUBMISSION CHECKLIST
--------------------------------------------------------------------------------
Known Limitations:
  * Supports 32-bit integer values constrained to [-1,000,000,000, 1,000,000,000]
    and a maximum of 100 elements in the GUI visualiser.
  * Duplicate matches: when a target appears multiple times, any matching index
    may be returned (not necessarily the leftmost occurrence).
  * Skewed distributions (e.g., exponential growth) degrade performance toward
    O(n) comparisons (demonstrated in benchmark_results.csv).
  * Chart readability thresholds: bar value labels hide when n > 45, and bar
    index / low / high markers hide when n > 30 to avoid overlapping text.

Pre-Submission Action Items (for Group 9):
  [ ] Fill in Programme name on the Report cover page and actual member
      contributions/signatures in Group_Contributions.docx.
  [ ] Verify build and execution on a second computer using Section 5 steps.
  [ ] Confirm Report/, Presentation/, Screenshots/, and Group_Contributions.docx
      are populated inside Group09_InterpolationSearch.zip before uploading.
================================================================================

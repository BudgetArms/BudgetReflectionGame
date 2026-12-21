# BudgetReflectionGame
Uses [BudgetArmsEngine](https://github.com/BudgetArms/BudgetArmsEngine) to create an example of the C++26 reflection features.

# Features
- Categories and subcategories, `[[=bae::Reflection::Category("Foo|Bar") int fizzBar{};`
- Custom Errors when an annotation is incorrectly applied (currently only happens for Categories)

To be implemented:
- Namespace parsing
- Visibility/Access specifiers
- ImGui Outliner
- Clamp Min/Max for specific types
- Attach Getters/Settters Functions to Variable (called in outliner)
- Custom Errors when an annotation is incorrectly applied for:
  - Visibility/Access, Clamp and Getter/Setter annotation specifiers


# MinGW GCC Download (Windows)

Download GCC 16.2 or higher:
- The release (a .7z file) should be version `16.2.0` or higher, [MinGW Binary Releases](https://github.com/niXman/mingw-builds-binaries/releases)
  - The name should start with `x86-64` and contain `ucrt` in the file name,
   -  example: `x86_64-16.2.0-release-win32-seh-ucrt-rt_v14-rev1.7z`
- Extract the .7z file and you should see a folder `mingw64` which contains the following folders:
  - lib, share, bin, include, etc, opt, x86_64-w64-mingw32, and more

- To easily use GCC with the CMakePreset in this repository, go copy the `mingw64/bin`'s directory and add it to PATH Environment
   - Tutorial how to add directories to PATH: [WikiHow Tutorial](https://www.wikihow.com/Change-the-PATH-Environment-Variable-on-Windows)

Add a compiler (sometimes called a toolchain) in your IDE and set it to the mingw64 path.
Make sure you never delete this folder, so put it somewhere u won't delete it, you can also rename the folder.

If using Windows:
- Add the 'bin' folder to the environment variable's Path for ease of use (e.g. bc using Visual Studio)

Then compile the CMakeList file, make sure you have CMake 4.3 or higher



[![Build Status](https://github.com/BudgetArms/BudgetReflectionGame/actions/workflows/cmake.yml/badge.svg)](https://github.com/BudgetArms/cmake/actions)
[![Build Status](https://github.com/BudgetArms/BudgetReflectionGame/actions/workflows/emscripten.yml/badge.svg)](https://github.com/BudgetArms/emscripten/actions)

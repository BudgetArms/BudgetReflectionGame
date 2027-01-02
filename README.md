# BudgetReflectionGame

Uses [BudgetArmsEngine](https://github.com/BudgetArms/BudgetArmsEngine) to create an example of the C++26 reflection
features. <br>
CMake 4.3 or higher is required. <br>
C++ 26 or higher is required.

[![Build Status](https://github.com/BudgetArms/BudgetReflectionGame/actions/workflows/cmake.yml/badge.svg)](https://github.com/BudgetArms/cmake/actions)
[![Build Status](https://github.com/BudgetArms/BudgetReflectionGame/actions/workflows/emscripten.yml/badge.svg)](https://github.com/BudgetArms/emscripten/actions)

# Features

- Categories and subcategories, `[[=bae::Reflection::Category("Foo|Bar") int fizzBar{};`
- Visibility/Access specifiers, `[[=bae::Reflection::Access::Editable]] float fooBar{};`
- Namespace parsing `bae::Reflection::ParseNamespace<^^Game, bRecursiveNamespaceSearch>();`
- ImGui Outliner
- Clamp Min/Max for specific types
- Custom Errors for:
  - Parsing Namespace when the input is not a namespace
  - Variable has more than one `Category`, `Access`, `Clamp` specifier (detected when parsing)
  - Variable `Category` has special symbols, besides the allowed `-`, `_` and `|` symbols
  - Clamp Min is bigger than Max
  - Clamp Type cannot be compared
  - Clamp Type is not the same as Variable Type
    
To be implemented:

- Attach Getters/Settters Functions to Variable (called in outliner)
- Custom Errors when an annotation is incorrectly applied for:
    - Getter/Setter annotation specifiers

# MinGW GCC Download (Windows)

Download GCC 16.2 or higher:

- The release (a .7z file) should be version `16.2.0` or
  higher, [MinGW Binary Releases](https://github.com/niXman/mingw-builds-binaries/releases)
    - The name should start with `x86-64` and contain `ucrt` in the file name
    - example: `x86_64-16.2.0-release-win32-seh-ucrt-rt_v14-rev1.7z`
- Extract the .7z file and you should see a folder `mingw64` which contains the following folders:
    - lib, share, bin, include, etc, opt, x86_64-w64-mingw32, and more

- To easily use GCC with the CMakePreset in this repository, go copy the `mingw64/bin`'s directory and add it to PATH
  Environment
    - Tutorial how to add directories to
      PATH: [WikiHow Tutorial](https://www.wikihow.com/Change-the-PATH-Environment-Variable-on-Windows)

## Commit Style

Follow the Conventional Commit [style](https://www.conventionalcommits.org/). <br>
Breaking changes' commit messages are marked with both ! and an BREAKING CHANGE footer. <br>
The scope must always be mentioned, whenever possible.


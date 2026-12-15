# LazyIMGui

A lazy method to add a simple display to a C++ project.

For detailed Windows 11 and Debian/ChromeOS build, install, and consumer
instructions, see [INSTALL.md](INSTALL.md).

## Build and install

LazyIMGui vendors Dear ImGui and uses Allegro 5.

### Unix

Install the Allegro 5 core, primitives, and image addon development libraries plus `pkg-config` using your system package manager. CMake will discover Allegro through its pkg-config modules.

```sh
cmake -S . -B build -DCMAKE_INSTALL_PREFIX="$HOME/.local"
cmake --build build --parallel
cmake --install build
```

### Windows with vcpkg

```powershell
cmake -S . -B build `
  -DBOOL_USE_VCPKG=ON `
  -DCMAKE_TOOLCHAIN_FILE="<vcpkg-root>/scripts/buildsystems/vcpkg.cmake" `
  -DCMAKE_INSTALL_PREFIX="<library-install-dir>"
cmake --build build --config Release
cmake --install build --config Release
```

The install prefix contains the library, public headers, and CMake package files.

## Use from another CMake project

Add the install prefix to `CMAKE_PREFIX_PATH`, or pass it as a `find_package` hint, then link the exported target:

```cmake
find_package(lazyimgui CONFIG REQUIRED)
target_link_libraries(my_app PRIVATE lazyimgui::lazyimgui)
```

`find_package` loads Allegro's CMake package or pkg-config modules as a transitive dependency. If Allegro is installed outside the default search paths, make its prefix visible through `CMAKE_PREFIX_PATH` or `PKG_CONFIG_PATH`.

When using vcpkg, configure the consuming project with the same vcpkg toolchain so CMake can locate Allegro. For MusicFileManager, set `LAZYIMGUI_INSTALL_DIR` to the install prefix when it is not using the default sibling `LazyIMGui/install` location.

When building the paired MusicFileManager repository, run its cheatsheet from the MusicFileManager root: `.\cheatsheet_win.ps1` in PowerShell or `bash ./cheatsheet_unix.sh` on Unix. Each script builds and installs LazyIMGui, builds MusicFileManager, then launches it in the foreground. The scripts use the sibling `LazyIMGui` directory by default; set `LAZYIMGUI_SOURCE_DIR` if the repositories are elsewhere. Set `VCPKG_ROOT` to the vcpkg directory or toolchain file, or set `VCPKG_TOOLCHAIN_FILE` directly, to use vcpkg.

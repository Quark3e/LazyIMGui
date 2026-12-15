# Installing LazyIMGui

LazyIMGui is a C++17 library that provides a small GUI layer using Allegro 5
and the Dear ImGui sources vendored in this repository. It exports the CMake
target `lazyimgui::lazyimgui`.

## Requirements

- CMake 3.14 or newer.
- A C++17 compiler.
- Allegro 5 core, primitives, and image addon development files.
- On Unix, pkg-config modules named `allegro-5` and
  `allegro_primitives-5` and `allegro_image-5`.
- On Windows, Visual Studio 2022 with the **Desktop development with C++**
  workload, a Windows SDK, and vcpkg (recommended).

The installed CMake package records Allegro as a transitive dependency.
Consumers must keep Allegro installed and make its CMake package or
pkg-config modules available when they configure their own project.

## Debian and ChromeOS Baguette

On Debian, including a Debian-based ChromeOS Linux (Baguette) environment,
install CMake, a C++ compiler, pkg-config, and Allegro:

```sh
sudo apt update
sudo apt install build-essential cmake pkg-config liballegro5-dev
```

Check that CMake can discover the Allegro modules:

```sh
pkg-config --modversion allegro-5 allegro_primitives-5 allegro_image-5
```

From the LazyIMGui repository root, build and install to a per-user prefix:

```sh
cmake -S . -B build/debian \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_INSTALL_PREFIX="$HOME/.local"
cmake --build build/debian --parallel
cmake --install build/debian
```

The installation contains the public headers, library, and CMake package
files under `$HOME/.local`. To make that prefix visible to other projects,
either pass it as `CMAKE_PREFIX_PATH` or use the consuming project's
`LAZYIMGUI_INSTALL_DIR` setting:

```sh
cmake -S /path/to/consumer -B /path/to/consumer/build \
  -DCMAKE_PREFIX_PATH="$HOME/.local"
```

MusicFileManager uses `LAZYIMGUI_INSTALL_DIR`; see the
[MusicFileManager installation guide](../MusicFileManager/INSTALL.md) when
the repositories are checked out as siblings.

For ChromeOS, enable the Linux development environment and run these
commands in its Debian terminal. Running a GUI application also requires the
ChromeOS Linux GUI/display integration to be available.

## Windows 11 with vcpkg

Install Visual Studio 2022 with the C++ workload, CMake, Git, and vcpkg.
Example vcpkg setup:

```powershell
git clone https://github.com/microsoft/vcpkg.git C:\tools\vcpkg
& C:\tools\vcpkg\bootstrap-vcpkg.bat
$env:VCPKG_ROOT = 'C:\tools\vcpkg'
$toolchain = Join-Path $env:VCPKG_ROOT 'scripts\buildsystems\vcpkg.cmake'
```

The repository's `vcpkg.json` declares `allegro5`. Configure with the
vcpkg toolchain and the x64 triplet:

```powershell
$prefix = Join-Path $env:USERPROFILE 'Libraries\LazyIMGui'
cmake -S . -B build\win11-vcpkg -G "Visual Studio 17 2022" -A x64 `
  -DBOOL_USE_VCPKG=ON `
  "-DCMAKE_TOOLCHAIN_FILE=$toolchain" `
  "-DCMAKE_INSTALL_PREFIX=$prefix" `
  -DVCPKG_TARGET_TRIPLET=x64-windows
cmake --build build\win11-vcpkg --config Release --parallel
cmake --install build\win11-vcpkg --config Release
```

The vcpkg manifest dependencies are installed beneath
`build\win11-vcpkg\vcpkg_installed\x64-windows`. Keep that directory if a
consumer will rely on its Allegro CMake package. With the default dynamic
`x64-windows` triplet, the Allegro runtime DLLs are in its `bin` directory;
Debug DLLs are in `debug\bin`.

## Use LazyIMGui from another CMake project

In the consumer's `CMakeLists.txt`:

```cmake
find_package(lazyimgui CONFIG REQUIRED)
target_link_libraries(my_app PRIVATE lazyimgui::lazyimgui)
```

Configure the consumer with the install prefix. For a vcpkg build, also make
the same Allegro package visible to the consumer, for example:

```powershell
$prefix = Join-Path $env:USERPROFILE 'Libraries\LazyIMGui'
$lazyBuild = 'C:\path\to\LazyIMGui\build\win11-vcpkg'
$allegroDir = Join-Path $lazyBuild `
  'vcpkg_installed\x64-windows\share\allegro5'
cmake -S . -B build\consumer -G "Visual Studio 17 2022" -A x64 `
  "-DCMAKE_PREFIX_PATH=$prefix" `
  "-DAllegro_DIR=$allegroDir" `
  "-DCMAKE_TOOLCHAIN_FILE=$toolchain" `
  -DVCPKG_TARGET_TRIPLET=x64-windows
```

Adapt the Allegro package path to the actual LazyIMGui build directory and
triplet. The exported `lazyimgui` config calls `find_dependency(Allegro)`;
installing LazyIMGui alone does not bundle Allegro.

## Using LazyIMGui directly from source

MusicFileManager's CMake configuration can build LazyIMGui as a subdirectory
when no installed `lazyimgui` package is found. Point
`LAZYIMGUI_SOURCE_DIR` at this repository and use a separate build directory
for each compiler, generator, and dependency configuration. If an older
installed package is being selected instead of the source tree, disable
package lookup explicitly:

```sh
cmake -S /path/to/MusicFileManager -B /path/to/MusicFileManager/build/source \
  -DLAZYIMGUI_SOURCE_DIR=/path/to/LazyIMGui \
  -DCMAKE_DISABLE_FIND_PACKAGE_lazyimgui=TRUE
```

Allegro must still be discoverable by that build.

## Common issues

- **Allegro config not found on Windows:** Pass `Allegro_DIR` pointing to the
  vcpkg triplet's `share\allegro5` directory, and configure with the matching
  vcpkg toolchain/triplet.
- **Allegro modules not found on Debian:** Install `liballegro5-dev` and
  `pkg-config`; verify both required module names with `pkg-config`.
- **Missing DLL at runtime on Windows:** Add the matching vcpkg
  `bin` directory to `PATH`, or deploy the runtime DLLs with the application.
- **CMake generator mismatch:** Do not reuse one CMake build directory after
  switching between Visual Studio, Ninja, Unix Makefiles, architectures, or
  vcpkg triplets. Configure a new build directory instead.

The paired MusicFileManager build and runtime instructions are in the
[MusicFileManager installation guide](../MusicFileManager/INSTALL.md) when
both repositories are siblings.

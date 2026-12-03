## Building this program

### Prerequisites
- Git
- CMake 3.24 or newer
- A C++ compiler
- Recommendations (instructions if not installed):
  - Windows (recommended): MSVC (Download Build Tools for Visual Studio, select Desktop development with C++, and if CMake is not installed run build commands in Developer Powershell for VS)
  - macOS: Apple Clang (xcode-select --install, brew install cmake)
  - Linux (not recommended): GCC


### Cloning
This repository includes a submodule (wxWidgets), so it must be cloned recursively. Downloading the .zip file will NOT work.

git clone --recurse-submodules https://github.com/jakeprince/AutoSchedule.git

or

git clone https://github.com/jakeprince/AutoSchedule.git

git submodule update --init --recursive


cd AutoSchedule


### Building
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release

cmake --build build --config Release


It is recommended that you build for Windows, as it is the primary development platform. The MacOS GUI works but has not been tuned as much as the Windows version.
The first build will also build wxWidgets, which can take several minutes.

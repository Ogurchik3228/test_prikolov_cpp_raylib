# test_prikolov_cpp_raylib is not a viable engine/library
### this repo's only purpose is learning of basic stuff interwined with native app's development.
The stack is C++20 with Raylib as a backend renderer with help of Dear ImGui (rlImGui.cpp as a bridge) for creating an interface.
All main code of the project is inside vn/vn.cpp.
Also for auto-compiling the project used vn/nob.c, in which build process is maintained around compiling for Windows and Linux simultaneously, while for cross-compilation wine is used on Linux and wsl is used on Windows.
vn/nob.c also used for auto-linking images/audio/text into bytes (which get linked into executable in compilation process), while in process creating a resources.cpp with generated code of bytes, while those bytes get transported through class ResourceManager.

By clicking on right shift you open the bash, which works almost similar for Windows and Linux.

Requirements for compilation: gcc, g++, libwebp, libavif, libraylib, libaom, libbfd, libdav1d, libyuv.
# test_prikolov_cpp_raylib is not a viable engine/library
### this repo's only purpose is learning of basic stuff interwined with native app's development.
The stack is C++20 with Raylib as a backend renderer with help of Dear ImGui (rlImGui.cpp as a bridge) for creating an interface. Also used nob.h for building process, stb_truetype.h for parsing truetype fonts, webp and avif headers for their parsing, and json.hpp for creating a proper save files.
All main code of the project is inside vn/vn.cpp.
All comments inside a vn/vn.cpp is written by hand and their main goal is to keep me cleared in what my code is doing.
Also for auto-compiling the project used vn/nob.c, in which build process is maintained around compiling for Windows and Linux simultaneously, while for cross-compilation wine is used on Linux and wsl is used on Windows.
vn/nob.c also used for auto-linking images/audio/text into bytes (which get linked into executable in compilation process), while in process creating a resources.cpp with generated code of bytes, while those bytes get transported through class ResourceManager.

By clicking on right shift you open the bash, which works almost similar for Windows and Linux. It's implementation involves a class Parser, boolean function lex and handling/rendering inside of class DebugShell. 

Requirements for compilation: gcc, g++, libwebp, libavif, libraylib, libaom, libbfd, libdav1d, libyuv.
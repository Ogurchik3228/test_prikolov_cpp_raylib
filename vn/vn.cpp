#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define Rectangle WinRectangle
#define CloseWindow WinCloseWindow
#define ShowCursor WinShowCursor
#define DrawTextA WinDrawTextA
#define DrawTextW WinDrawTextW
#define DrawTextExA WinDrawTextExA
#define DrawTextExW WinDrawTextExW
#define PlaySoundA WinPlaySoundA
#define PlaySoundW WinPlaySoundW
#define LoadImageA WinLoadImageA
#define LoadImageW WinLoadImageW
#include <windows.h>
#undef Rectangle
#undef CloseWindow
#undef ShowCursor
#undef DrawText
#undef DrawTextA
#undef DrawTextW
#undef DrawTextEx
#undef DrawTextExA
#undef DrawTextExW
#undef PlaySound
#undef PlaySoundA
#undef PlaySoundW
#undef LoadImage
#undef LoadImageA
#undef LoadImageW
#include <winsock2.h>
#include <tlhelp32.h>

#elif defined(PLATFORM_WEB)
#include <emscripten/emscripten.h>

#elif defined(__APPLE__)
#include <sys/sysctl.h>
#include <unistd.h>
#include <sys/utsname.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <CoreGraphics/CGDisplay.h>
#include <CoreFoundation/CoreFoundation.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <termios.h>
#include <signal.h>

#else
#define Font X11_Font
#include <X11/Xlib.h>
#undef Font
#include <unistd.h>
#include <sys/utsname.h>
#include <sys/sysinfo.h>
/*
Жизненный цикл TCP-соединения
• Сервер: socket() -> bind() -> listen() -> accept() -> recv() / send() -> close().
• Клиент: socket() -> connect() -> send() / recv() -> close().
*/
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <termios.h>
#endif
/*
the #include below says about dependecies;
*/
#define STBTT_STATIC
#define STB_TRUETYPE_IMPLEMENTATION
#define STBTT_assert(x) ((void)0)
#define STBTT_ifloor(x) ((int)floor(x))
#define STBTT_iceil(x) ((int)ceil(x))
#include "stb_truetype.h"
#include "resources.hpp" // #include <cstring>; #include <cstddef>
#include "raylib.h" // #include <stdarg.h>; #if (defined(__STDC__) && __STDC_VERSION__ >= 199901L) || (defined(_MSC_VER) && _MSC_VER >= 1800): #include <stdbool.h>
#include "rlgl.h" // #include <math.h>; #include <string.h>; #include <stdlib.h>
#include "raymath.h" // #include <math.h>;#if defined(__SSE__) || defined(_M_X64) || (defined(_M_IX86_FP) && (_M_IX86_FP >= 1)): #include <xmmintrin.h>
#include "imgui.h" // #include "imconfig.h"; #include <float.h>; #include <stdarg.h>; #include <stddef.h>; #include <string.h>; #include <assert.h>; #include "imgui_user.h"
#include "rlImGui.h" // #include "raylib.h"; #include "extras/IconsFontAwesome6.h"
#include "avif/avif.h" // #include <stddef.h>; #include <stdint.h>
#include "zstd.h" // #include <stddef.h>; #include "zstd_errors.h"; #if defined(ZSTD_STATIC_LINKING_ONLY) && !defined(ZSTD_H_ZSTD_STATIC_LINKING_ONLY): #include <limits.h>
//#include "avif/avif_cxx.h"
#include "json.hpp" //#include <algorithm>; #include <cstddef>; #include <functional>; #include <initializer_list>; #include <iosfwd>; #include <iterator>; #include <memory>; #include <string>; #include <vector>; #include <utility>; #include <array>; #include <tuple>; #include <forward_list>; #include <type_traits>; #include <map>; #include <iterator>; #include <unordered_map>; #include <utility>; #include <valarray>; #include <unordered_map>; #include <exception>; #include <stdexcept>; #include <cmath>; #include <cstdint>; #include <limits>; #include <version>; #include <cstdlib>; #include <cassert>; #include <compare>; #include <optional>; #include <filesystem>; #include <string_view>; #include <ranges>; #include <cstdio>; #include <bit>; #include <numeric>; #include <istream>; #include <initializer_list>; #include <clocale>; #include <cfloat>; #include <charconv>; #include <system_error>; #include <cerrno>; #include <set>; #include <ostream>; #include <ios>; #include <any>; #include <string_view>; #include <format>; 
#include <webp/decode.h> // #include <stddef.h>; #include "webp/types.h"; #include <inttypes.h>;
#include <cctype>
#include <iostream>
#include <fstream>
#include <sstream>
#include <random>
#include <csignal>
#include <atomic>
#include <thread>
#include <chrono>
#include <mutex>
#include <condition_variable>
#include <deque>
#include <semaphore>
class Config {
public:
    struct Resolution {
        int width = 0;
        int height = 0;
        // преобразование структуры в вектор чисел из элементов структуры
        operator std::vector<int>() const { return {width, height}; }
    };
    // static - одна переменная на всю программу; inline - инициализация статической переменной, разрешённая в классе; constexpr - вычисления значения при компиляции
#ifdef _WIN32
    static constexpr char path_separator = '\\';
#else
    static constexpr char path_separator = '/';
#endif
    static constexpr const char* app_folder = "prikol";
    static constexpr const char* game_folder = ".";
    static constexpr uint64_t from_b_to_kb = 1024;
    static constexpr uint64_t from_b_to_mb = from_b_to_kb * 1024;
    static constexpr uint64_t from_b_to_gb = from_b_to_mb * 1024;
    static inline std::string window_title = "Прикольчик";
    static inline int framerate = 60;
    static inline const std::string err_type = "ERROR";
    static inline const std::string info_type = "INFO";
    static inline const std::string gamedir = "game/";
    static inline std::string shader_number_string = "";
private:
    Resolution res;
    static std::string glsl_version_from_raylib(int v) {
        switch (v) {
            case RL_OPENGL_21: return "120";
            case RL_OPENGL_33: return "330";
            case RL_OPENGL_43: return "430"; // 330
            case RL_OPENGL_ES_20: return "100";
            case RL_OPENGL_ES_30: return "300 es";
            default: return ""; // software и OpenGL 1.1 шейдеров не имеют
        }
    }
public:
    static inline std::function<std::string()> shader_version = [] { return glsl_version_from_raylib(rlGetVersion()).empty() ? std::string{} : std::string("#version ") + glsl_version_from_raylib(rlGetVersion()) + "\n"; };
    // void* GetWindowHandle(void); - возвращение нативного дескриптора окна ОС (raylib.h)
#ifdef _WIN32
    HWND hwnd = 0;
#elif defined(__APPLE__)
    void* nswindow = nullptr;
#elif defined(__linux__)
    unsigned long x11_window = 0;
#endif
    void* get_hwnd() {
    #ifdef _WIN32
        if (hwnd == 0) hwnd = (HWND)GetWindowHandle();
        return (void*)hwnd;
    #elif defined(__APPLE__)
        if (nswindow == nullptr) nswindow = GetWindowHandle();
        return nswindow;
    #elif defined(__linux__)
        if (x11_window == 0) x11_window = (unsigned long)GetWindowHandle();
        return (void*)x11_window;
    #else
        return 0;
    #endif
    }
    bool window_exists_in_memory() {
    #ifdef _WIN32
        if (hwnd == 0) return false;
    #elif defined(__APPLE__)
        if (nswindow == nullptr) return false;
    #elif defined(__linux__)
        if (x11_window == 0) return false;
    #else
        return false;
    #endif
        return true;
    }
    //char* std::getenv(const char* name); - возвращает строку переменной окружения ОС
    std::string save_path() {
    #ifdef _WIN32
        char *localAppData = std::getenv("LOCALAPPDATA");
        if (!localAppData) return "";
        return std::string(localAppData) + path_separator + app_folder + path_separator + game_folder;
    #elif defined(__APPLE__)
        char *home = std::getenv("HOME");
        if (!home) return "";
        return std::string(home) + path_separator + "Library" + path_separator + "Application Support" + path_separator + app_folder + path_separator + game_folder;
    #else
        char *xdgData = std::getenv("XDG_DATA_HOME");
        if (xdgData && xdgData[0]) return std::string(xdgData) + path_separator + app_folder + path_separator + game_folder;
        char *home = std::getenv("HOME");
        if (!home) return "";
        return std::string(home) + path_separator + ".local" + path_separator + "share" + path_separator + app_folder + path_separator + game_folder;
    #endif
    }
    // & здесь это квалификатор ссылки (не создаётся копия объекта внутри функции) как часть типа данных
    // std::filesystem::path - класс с методами filename, parent_path, stem (filename without ext), extension, root_name и др. и операторами сравнения без создания копий строк
    std::vector<std::filesystem::path> find_files_by_extensions(const std::filesystem::path& dir, const std::string& ext) {
        std::vector<std::filesystem::path> result;
        for (const auto& entry: std::filesystem::recursive_directory_iterator(dir)) if (entry.is_regular_file() && entry.path().extension() == ext) result.push_back(entry.path());
        return result;
    }
    // PID == 0 это планировщик в Linux/группа процессов текущего процесса в контексте waitpid; PID == -1 это ожидание любого дочернего процесса в контексте waitpid или сигнал всем процессам в контексте kill; PID == 1 это корень ОС
    int getpid() {
    #ifdef _WIN32
        return GetCurrentProcessId();
    #else
        return ::getpid();
    #endif
    }
    int getuid() {
    #ifdef _WIN32
        HANDLE hToken = nullptr;
        // BOOL OpenProcessToken([in] HANDLE ProcessHandle, [in] DWORD DesiredAccess, [out] PHANDLE TokenHandle); - открывает процесс для записи в него 1. Хэндл процесса, который открывается. 2. Права которые могут быть: TOKEN_ADJUST_PRIVILEGES, TOKEN_QUERY, TOKEN_DUPLICATE 3. Куда запишется дескриптор маркера откуда можно брать информацию
        // HANDLE GetCurrentProcess(void) - возвращает предескриптор окна, смещением которого можно узнать о процессе (kernel32.dll, processthreadsapi.h)
        if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &hToken)) return 0;
        DWORD dwSize = 0;
        // BOOL GetTokenInformation([in] HANDLE TokenHandle, [in] TOKEN_INFORMATION_CLASS TokenInformationClass, [out, optional] LPVOID TokenInformation, [in] DWORD TokenInformationLength, [out] PDWORD ReturnLength); (securitybaseapi.h, advapi32.dll)
        // Получение выбранного класса данных по маркеру с указанием куда записать выходные данные.
        GetTokenInformation(hToken, TokenUser, nullptr, 0, &dwSize);
        // typedef struct _TOKEN_USER { SID_AND_ATTRIBUTES User; } TOKEN_USER, *PTOKEN_USER; - содержит SID (идентификатор безопасности) пользователя (winnt.h, ntifs.h)
        // HLOCAL LocalAlloc([in] UINT uFlags, [in] SIZE_T uBytes); - выделение памяти указанного размера в куче процесса (эквивалентно GlobalAlloc в последних версиях винды)
        PTOKEN_USER pTokenUser = reinterpret_cast<PTOKEN_USER>(LocalAlloc(LPTR, dwSize));
        uint32_t uid = 1;
        if (GetTokenInformation(hToken, TokenUser, pTokenUser, dwSize, &dwSize)) {
            PSID pSid = pTokenUser->User.Sid;
            // PUCHAR GetSidSubAuthorityCount([in] PSID pSid); - возвращает указатель на поле структуры SID с количеством его вложенных центров (securitybaseapi.h, advapi32.dll)
            DWORD dwSubAuthorities = *GetSidSubAuthorityCount(pSid);
            // PDWORD GetSidSubAuthority([in] PSID  pSid, [in] DWORD nSubAuthority); - возвращает указатель на субавторизирующий элемент (RID) в структуре SID (securitybaseapi.h, advapi32.dll)
            if (dwSubAuthorities > 0) uid = *GetSidSubAuthority(pSid, dwSubAuthorities - 1);
        }
        LocalFree(pTokenUser);
        CloseHandle(hToken);
        return uid;
    #else
        return static_cast<int>(::getuid());
    #endif
    }
    int getgid() {
    #ifdef _WIN32
        HANDLE hToken = nullptr;
        if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &hToken)) return 0;
        DWORD dwSize = 0;
        GetTokenInformation(hToken, TokenUser, nullptr, 0, &dwSize);
        PTOKEN_USER pTokenUser = reinterpret_cast<PTOKEN_USER>(LocalAlloc(LPTR, dwSize));
        uint32_t gid = 1;
        GetTokenInformation(hToken, TokenPrimaryGroup, nullptr, 0, &dwSize);
        // typedef struct _TOKEN_PRIMARY_GROUP { PSID PrimaryGroup; } TOKEN_PRIMARY_GROUP, *PTOKEN_PRIMARY_GROUP; - задаёт SID основной группы для маркера доступа
        PTOKEN_PRIMARY_GROUP pTokenGroup = reinterpret_cast<PTOKEN_PRIMARY_GROUP>(LocalAlloc(LPTR, dwSize));
        if (GetTokenInformation(hToken, TokenPrimaryGroup, pTokenGroup, dwSize, &dwSize)) {
            PSID pSid = pTokenGroup->PrimaryGroup;
            DWORD dwSubAuthorities = *GetSidSubAuthorityCount(pSid);
            if (dwSubAuthorities > 0) gid = *GetSidSubAuthority(pSid, dwSubAuthorities - 1);
        }
        LocalFree(pTokenGroup);
        CloseHandle(hToken);
        return gid;
    #else
        return static_cast<int>(::getgid());
    #endif
    }
    std::string getCPUarchitecture() {
    #ifdef _WIN32
        // typedef struct _SYSTEM_INFO { union { DWORD dwOemId; struct { WORD wProcessorArchitecture; WORD wReserved; } DUMMYSTRUCTNAME; } DUMMYUNIONNAME; DWORD dwPageSize; LPVOID lpMinimumApplicationAddress; LPVOID lpMaximumApplicationAddress; DWORD_PTR dwActiveProcessorMask; DWORD dwNumberOfProcessors; DWORD dwProcessorType; DWORD dwAllocationGranularity; WORD wProcessorLevel; WORD wProcessorRevision;} SYSTEM_INFO, *LPSYSTEM_INFO; (sysinfoapi.h)
        SYSTEM_INFO sysInfo;
        // void GetNativeSystemInfo([out] LPSYSTEM_INFO lpSystemInfo); - записывает данные о системе для 32-разрядных (или их эмулирующих 64-разрядных) приложений в переданный параметр
        GetNativeSystemInfo(&sysInfo);
        switch (sysInfo.wProcessorArchitecture) {
            case PROCESSOR_ARCHITECTURE_AMD64: return "x86_64";
            case PROCESSOR_ARCHITECTURE_INTEL: return "x86";
            case PROCESSOR_ARCHITECTURE_ARM64: return "arm64";
            case PROCESSOR_ARCHITECTURE_ARM: return "arm";
            default: return "unknown";
        }
    #else
/*
struct utsname {
    char sysname[_UTSNAME_LENGTH];
    char nodename[_UTSNAME_LENGTH];
    char release[_UTSNAME_LENGTH];
    char version[_UTSNAME_LENGTH];
    char machine[_UTSNAME_LENGTH];
#ifdef _GNU_SOURCE
    char domainname[_UTSNAME_LENGTH];
#else
    char __domainname[_UTSNAME_LENGTH];
#endif
};

*/ // 1 - имя операционной системы, 2 - имя узла в сети, 3 - релиз ядра, 4 - версия ядра, 5 - архитектура процессора, 6 - имя домена NIS (специфично для macOS/FreeBSD (<sys/utsname.h>)
        struct utsname buffer;
        // int uname(struct utsname *buf); - заполняет переданную структуру данными как системный вызов (<sys/utsname.h>)
        if (uname(&buffer) == 0) return std::string(buffer.machine);
        return "unknown";
    #endif
    }
    Resolution getMonitorResolution() {
        if (res.width == 0 && res.height == 0) {
        #ifdef _WIN32
            // int GetSystemMetrics([in] int nIndex); - возвращает системную метрику в зависимости от константы (user32.dll)
            // SM_CXSCREEN / SM_CYSCREEN    Ширина и высота основного экрана в пикселях.
            res.width = GetSystemMetrics(SM_CXSCREEN);
            res.height = GetSystemMetrics(SM_CYSCREEN);
        #elif defined(__APPLE__)
            // 
            CGDirectDisplayID displayID = CGMainDisplayID();
            res.width = static_cast<int>(CGDisplayPixelsWide(displayID));
            res.height = static_cast<int>(CGDisplayPixelsHigh(displayID));
        #elif defined(__linux__)
            // <X11/Xlib.h>
            Display* display = XOpenDisplay(nullptr);
            if (display) {
                int screen = DefaultScreen(display);
                res.width = DisplayWidth(display, screen);
                res.height = DisplayHeight(display, screen);
                XCloseDisplay(display);
            }
        #endif
        }
        return res;
    }
    uint64_t getcurrentRAMb() {
    #ifdef _WIN32
        // typedef struct _MEMORYSTATUSEX { DWORD dwLength; DWORD dwMemoryLoad; DWORDLONG ullTotalPhys; DWORDLONG ullAvailPhys; DWORDLONG ullTotalPageFile; DWORDLONG ullAvailPageFile; DWORDLONG ullTotalVirtual; DWORDLONG ullAvailVirtual; DWORDLONG ullAvailExtendedVirtual; } MEMORYSTATUSEX, *LPMEMORYSTATUSEX;
        MEMORYSTATUSEX status;
        status.dwLength = sizeof(status);
        // BOOL GlobalMemoryStatusEx([in, out] LPMEMORYSTATUSEX lpBuffer); - заполняет данными переданную структуру, возвращает 0 при ошибке (sysinfoapi.h, kernel32.dll)
        if (GlobalMemoryStatusEx(&status)) return static_cast<int>(status.ullTotalPhys); // весь размер физической оперативной памяти
        return 0;
    #elif defined(__APPLE__)
        uint64_t size = 0;
        size_t len = sizeof(size);
        // MIB - Management Information Base, #define CTL_HW 6 #define HW_MEMSIZE 24 (<sys/sysctl.h>)
        int mib[2] = {CTL_HW, HW_MEMSIZE};
        // int sysctl(const int *name, u_int namelen, void *oldp, size_t *oldlenp, const void *newp, size_t newlen); // массив целых чисел определяет к какому уровню иерархии MIB обратится и за чем
        // системный вызов и интерфейс ядра в UNIX-подобных системах (BSD, macOS, Linux), предназначенный для чтения и динамического изменения параметров работы ядра в рантайме без необходимости перекомпиляции.
        if (sysctl(mib, 2, &size, &len, nullptr, 0) == 0) return static_cast<int>(size);
        return 0;
    #else
        // struct sysinfo { long uptime; unsigned long loads[3]; unsigned long totalram; unsigned long freeram; unsigned long sharedram; unsigned long bufferram; unsigned long totalswap; unsigned long freeswap; unsigned short procs; unsigned long totalhigh; unsigned long freehigh; unsigned int mem_unit; char _f[20-2*sizeof(long)-sizeof(int)]; };
        // sysinfo - в этой структуре всё измеряется в mem_unit и нужно домножать/делить на него чтобы получить значение в байтах (linux/sysinfo.h)
        struct sysinfo memInfo;
        // int sysinfo(struct sysinfo *info); - системный вызов, который принимает указатель на структуру sysinfo, которую заполняет данными (sys/sysinfo.h)
        if (sysinfo(&memInfo) == 0) {
            uint64_t total_ram = static_cast<uint64_t>(memInfo.totalram) * memInfo.mem_unit;
            return total_ram;
        }
        return 0;
    #endif
    }
    int getcurrentRAMMb() {
    #ifdef _WIN32
        MEMORYSTATUSEX status;
        status.dwLength = sizeof(status);
        if (GlobalMemoryStatusEx(&status)) return static_cast<int>(status.ullTotalPhys / from_b_to_mb);
        return 0;
    #elif defined(__APPLE__)
        uint64_t size = 0;
        size_t len = sizeof(size);
        int mib[2] = {CTL_HW, HW_MEMSIZE};
        if (sysctl(mib, 2, &size, &len, nullptr, 0) == 0) return static_cast<int>(size / from_b_to_mb);
        return 0;
    #else
        struct sysinfo memInfo;
        if (sysinfo(&memInfo) == 0) {
            uint64_t total_ram = static_cast<uint64_t>(memInfo.totalram) * memInfo.mem_unit;
            return static_cast<int>(total_ram / from_b_to_mb);
        }
        return 0;
    #endif
    }
    uint64_t getTotalRAMb() {
    #ifdef _WIN32
        MEMORYSTATUSEX status;
        status.dwLength = sizeof(status);
        if (GlobalMemoryStatusEx(&status)) return static_cast<int>(status.ullTotalPhys);
        return 0;
    #elif defined(__APPLE__)
        uint64_t size = 0;
        size_t len = sizeof(size);
        int mib[2] = {CTL_HW, HW_MEMSIZE};
        if (sysctl(mib, 2, &size, &len, nullptr, 0) == 0) return static_cast<int>(size);
        return 0;
    #else
        struct sysinfo memInfo;
        if (sysinfo(&memInfo) == 0) {
            uint64_t total_ram = static_cast<uint64_t>(memInfo.totalram) * memInfo.mem_unit;
            return total_ram;
        }
        return 0;
    #endif
    }
    int getTotalRAMMb() {
    #ifdef _WIN32
        MEMORYSTATUSEX status;
        status.dwLength = sizeof(status);
        if (GlobalMemoryStatusEx(&status)) return static_cast<int>(status.ullTotalPhys / from_b_to_mb);
        return 0;
    #elif defined(__APPLE__)
        uint64_t size = 0;
        size_t len = sizeof(size);
        int mib[2] = {CTL_HW, HW_MEMSIZE};
        if (sysctl(mib, 2, &size, &len, nullptr, 0) == 0) return static_cast<int>(size / from_b_to_mb);
        return 0;
    #else
        struct sysinfo memInfo;
        if (sysinfo(&memInfo) == 0) {
            uint64_t total_ram = static_cast<uint64_t>(memInfo.totalram) * memInfo.mem_unit;
            return static_cast<int>(total_ram / from_b_to_mb);
        }
        return 0;
    #endif
    }
    int getppid() {
    #ifdef _WIN32
        int ppid = 0;
        //HANDLE CreateToolhelp32Snapshot(DWORD dwFlags, DWORD th32ProcessID); - создаёт дескриптор со снимком всех процессов/потоков в конкретный момент (<tlhelp32.h>, kernel32.dll)
        // #define TH32CS_SNAPPROCESS 0x00000002
        HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        // #define INVALID_HANDLE_VALUE ((HANDLE)(LONG_PTR)-1)
        if (hSnapshot != INVALID_HANDLE_VALUE) {
            // th32ProcessID == PID, th32ParentProcessID == PPID, pcPriClassBase - базовый приоритет создаваемых потоков, szExeFile - имя исполняемого файла, а остальное кроме размера это нули
            //typedef struct tagPROCESSENTRY32 { DWORD dwSize; DWORD cntUsage; DWORD th32ProcessID; ULONG_PTR th32DefaultHeapID; DWORD th32ModuleID; DWORD cntThreads; DWORD th32ParentProcessID; LONG pcPriClassBase; DWORD dwFlags; CHAR szExeFile[MAX_PATH]; } PROCESSENTRY32;
            PROCESSENTRY32 pe32;
            pe32.dwSize = sizeof(PROCESSENTRY32);
            DWORD currentPid = GetCurrentProcessId();
            // BOOL Process32First(HANDLE hSnapshot, LPPROCESSENTRY32 lppe); - записывает инфу о первом процессе в системе
            if (Process32First(hSnapshot, &pe32)) {
                do {
                    if (pe32.th32ProcessID == currentPid) {
                        ppid = pe32.th32ParentProcessID;
                        break;
                    }
                // BOOL Process32Next(HANDLE hSnapshot, LPPROCESSENTRY32 lppe); - записывает инфу о следующем после прошлого процесса в хэндле
                } while (Process32Next(hSnapshot, &pe32));
            }
            CloseHandle(hSnapshot);
        }
        return ppid;
    #else
        return ::getppid();
    #endif
    }
    std::string getOSLanguage() {
    #ifdef _WIN32
        WCHAR localeName[LOCALE_NAME_MAX_LENGTH]; // LOCALE_NAME_MAX_LENGTH == 85 wchar == 170 byte
        // int GetUserDefaultLocaleName(LPWSTR lpLocaleName, int cchLocaleName); - lpLocaleName указатель на массив широких символов, куда будет записано имя, размер переданного буфера lpLocaleName в WCHAR, возвращает количество записанных символов
        int len = GetUserDefaultLocaleName(localeName, LOCALE_NAME_MAX_LENGTH);
        if (len > 0) {
            //int WideCharToMultiByte(UINT CodePage, DWORD dwFlags, LPCWCH lpWideCharStr, int cchWideChar, LPSTR lpMultiByteStr, int cbMultiByte, LPCCH lpDefaultChar, LPBOOL lpUsedDefaultChar); (<stringapiset.h>, kernel32.dll)
            int size_needed = WideCharToMultiByte(CP_UTF8, 0, localeName, len, NULL, 0, NULL, NULL); 
            std::string result(size_needed, 0);
            WideCharToMultiByte(CP_UTF8, 0, localeName, len, &result[0], size_needed, NULL, NULL);
            if (!result.empty() && result.back() == '\0') result.pop_back(); // result уже содержит \0 в конце при создании, после первой записи появляется ещё один
            return result;
        }
        return "";
    #else
        const char* lang = std::getenv("LC_ALL");
        if (!lang || !lang[0]) lang = std::getenv("LC_MESSAGES");
        if (!lang || !lang[0]) lang = std::getenv("LANG");
        if (lang && lang[0]) {
            std::string result(lang);
            size_t dot = result.find('.');
            if (dot != std::string::npos) result = result.substr(0, dot);
            size_t at = result.find('@');
            if (at != std::string::npos) result = result.substr(0, at);
            // template<class ForwardIt, class T> void replace(ForwardIt first, ForwardIt last, const T& old_value, const T& new_value); (<algorithm>) - заменяет все вхождения с одного на другое в заданном диапазоне
            std::replace(result.begin(), result.end(), '_', '-');
            return result;
        }
        return "";
    #endif
    }
    bool isProcessElevated() {
    #ifdef _WIN32
        BOOL isAdmin = FALSE;
        PSID adminGroup = nullptr;
        SID_IDENTIFIER_AUTHORITY ntAuthority = SECURITY_NT_AUTHORITY;
        if (AllocateAndInitializeSid(&ntAuthority, 2, SECURITY_BUILTIN_DOMAIN_RID, DOMAIN_ALIAS_RID_ADMINS, 0, 0, 0, 0, 0, 0, &adminGroup)) {
            CheckTokenMembership(nullptr, adminGroup, &isAdmin);
            FreeSid(adminGroup);
        }
        return isAdmin != FALSE;
    #else
        return geteuid() == 0;
    #endif
    }
    bool hasInternetConnection() {
    #ifdef _WIN32
        // typedef struct WSAData { WORD wVersion; WORD wHighVersion; unsigned short iMaxSockets; unsigned short iMaxUdpDg; char *lpVendorInfo; char szDescription[WSADESCRIPTION_LEN + 1]; char szSystemStatus[WSASYS_STATUS_LEN + 1]; } WSADATA, *LPWSADATA;
        // wVersion - Версия спецификации Windows Sockets, которую библиотека Ws2_32.dll ожидает от вызывающего приложения. Младший байт содержит основной номер версии (major), старший — дополнительный (minor).
        // wHighVersion - Наивысшая версия спецификации Windows Sockets, которую поддерживает данная библиотека DLL. Формат аналогичен wVersion.
        // iMaxSockets - Максимальное количество сокетов, которое может открыть один процесс. Поле является устаревшим: в Winsock 2.0 и выше оно игнорируется (заполняется нулем).
        // iMaxUdpDg - Максимальный размер датаграммы протокола UDP в байтах, который может отправить или получить приложение. Устаревшее поле: в Winsock 2.0+ игнорируется, актуальный размер следует запрашивать через getsockopt с параметром SO_MAX_MSG_SIZE.
        // lpVendorInfo (char * / указатель). Указатель на структуру данных, специфичную для конкретного поставщика (вендора) сетевого стека. В Winsock 2.0+ не используется и всегда устанавливается в NULL.
        // szDescription (char[257]). Завершающаяся нулем строка ASCII, в которую Ws2_32.dll записывает текстовое описание реализации Windows Sockets, включая идентификатор поставщика (например, "WinSock 2.0").
        // szSystemStatus (char[129]). Завершающаяся нулем строка ASCII, содержащая информацию о текущем состоянии или конфигурации библиотеки Winsock (обычно "Running").
        WSADATA wsaData;
        // int WSAAPI WSAStartup(WORD wVersionRequired, LPWSADATA lpWSAData);
        // wVersionRequired (WORD / входной параметр [in]). Наивысшая версия спецификации Windows Sockets, которую может использовать вызывающее приложение. Старший байт определяет дополнительный номер версии (minor), а младший байт — основной номер версии (major).
        // lpWSAData (LPWSADATA / выходной параметр [out]). Указатель на структуру WSADATA, которая получает сведения о реализации сокетов Windows.
        // #define MAKEWORD(a, b) ((WORD)(((BYTE)(((DWORD_PTR)(a)) & 0xff)) | ((WORD)((BYTE)(((DWORD_PTR)(b)) & 0xff))) << 8)) (minwindef.h)
        if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) return false;
        // typedef UINT_PTR SOCKET; - индекс в таблице открытых файлов процесса в ядре
        // SOCKET WSAAPI socket(int af, int type, int protocol); - af (int [in]). Спецификация семейства адресов, type (int [in]). Спецификация типа нового сокета, определяющая семантику передачи данных, protocol (int [in]). Конкретный протокол, используемый с данным сокетом. Если передать 0, поставщик услуг сам выберет протокол по умолчанию для заданной связки af и type. Возвращает дескриптор нового сокета
        // SOCK_STREAM (1): потоковый сокет (надежная двусторонняя передача потока байтов без дублирования и с сохранением порядка; для IPv4/IPv6 использует TCP).
        // SOCK_DGRAM (2): датаграммный сокет (передача отдельных пакетов фиксированной максимальной длины без гарантии доставки и порядка; для IPv4/IPv6 использует UDP).
        // SOCK_RAW (3): сырой сокет (позволяет приложению напрямую работать с заголовками сетевых протоколов; требует прав администратора).
        // IPPROTO_TCP (6): протокол TCP (используется с AF_INET/AF_INET6 и SOCK_STREAM). IPPROTO_UDP (17): протокол UDP (используется с AF_INET/AF_INET6 и SOCK_DGRAM).
        // AF_INET (2): IPv4. AF_INET6 (23): IPv6. AF_UNSPEC (0): семейство адресов не задано
        SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        // INVALID_SOCKET ((SOCKET)(~0)). Специальная константа, которая возвращается функцией socket() (или WSASocket()) при ошибке создания сокета. В числовом виде это максимальное беззнаковое значение (все единицы в битах: 0xFFFFFFFF для x86 или 0xFFFFFFFFFFFFFFFF для x64).
        if (sock == INVALID_SOCKET) {
            // WSACleanup
            WSACleanup();
            return false;
        }
        // typedef struct sockaddr_in { ADDRESS_FAMILY sin_family; USHORT sin_port; IN_ADDR sin_addr; CHAR sin_zero[8]; } SOCKADDR_IN, *PSOCKADDR_IN, *LPSOCKADDR_IN;
        // sin_family (ADDRESS_FAMILY / short, 2 байта). Семейство адресов транспортного протокола. Для sockaddr_in всегда должно устанавливаться в AF_INET (2), что указывает на использование протокола IPv4.
        // sin_port (USHORT / uint16_t, 2 байта). Номер порта TCP или UDP. Должен быть записан в сетевом порядке байтов (big-endian). Если указать 0, система автоматически назначит случайный свободный порт при вызове bind().
        // sin_addr (IN_ADDR / struct in_addr, 4 байта). Структура, содержащая 32-битный IPv4-адрес в сетевом порядке байтов (big-endian). Заполняется через функции преобразования строк или константами.
        // sin_zero (CHAR[8], 8 байт). padding нужен для того, чтобы выровнять размер sockaddr_in (16 байт) под размер базовой обобщенной структуры sockaddr (16 байт) при приведении типов (sockaddr*)&addr.
        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        // uint16_t htons(uint16_t hostshort); (Host TO Network Short) - преобразует 16-битное беззнаковое целое число из порядка байтов хоста в сетевой порядок байтов (от старшего к младшему)
        addr.sin_port = htons(53);
        // in_addr_t inet_addr(const char *cp); cp - строка IPv4 адреса, возвращает 32-битное беззнаковое целое число типа in_addr_t (~ uint32_t в Linux), представляющее IPv4-адрес в сетевом порядке байтов (big-endian) или INADDR_NONE.
        addr.sin_addr.s_addr = inet_addr("8.8.8.8");
        DWORD timeout = 3000;
        // int setsockopt(int sockfd, int level, int optname, const void *optval, socklen_t optlen); - возвращает ноль или отрицательное число, level уровень протокола, на котором действует опция,
        // optname имя устанавливаемой опции, optval указатель на буфер в памяти, содержащий новое значение для опции optlen размер буфера optval в байтах.
        // Виды протоколов
        // SOL_SOCKET базовый уровень самого сокета. Используется для настроек, которые не зависят от конкретного транспортного протокола (работают одинаково и для TCP, и для UDP).
        // IPPROTO_TCP — уровень протокола TCP. Опции этого уровня управляют поведением конкретного TCP-соединения. Работают только для потоковых сокетов (SOCK_STREAM).
        // IPPROTO_IP — уровень протокола IPv4. Используется для низкоуровневой работы с IP-пакетами
        // IPPROTO_IPV6 — уровень протокола IPv6. Аналог IPPROTO_IP для сетей шестого поколения
        // Опции сокетов
        // SO_REUSEADDR После закрытия серверного приложения ядро ОС еще некоторое время (обычно 1–2 минуты, состояние TIME_WAIT) удерживает порт заблокированным, чтобы отловить запоздавшие пакеты из сети (optval 0 || 1)
        // SO_REUSEPORT Позволяет нескольким разным процессам или потокам привязаться (bind) к абсолютно одинаковому IP-адресу и порту одновременно. Ядро ОС само будет балансировать входящие подключения между ними (optval 0 || 1)
        // SO_RCVTIMEO и SO_SNDTIMEO задают максимальное время ожидания. Если время вышло, функция вернет -1, а errno станет равен EAGAIN или EWOULDBLOCK. (optval struct timeval || DWORD)
        // SO_RCVBUF и SO_SNDBUF Позволяют увеличить или уменьшить объем памяти в ядре ОС, выделенный под хранение входящих (еще не прочитанных программой) и исходящих данных. (optval int byte)
        // SO_KEEPALIVE Заставляет ОС периодически отправлять пустые проверочные пакеты, если по TCP-соединению долго нет данных. Если удаленный узел не отвечает (например, выдернули сетевой кабель), сокет закроется с ошибкой. (optval 0 || 1)
        // SO_BROADCAST Без этой опции попытка отправить UDP-пакет на широковещательный адрес (например, 255.255.255.255) завершится ошибкой доступа. (optval 0 || 1)
        // SO_LINGER Позволяет либо заставить программу ждать их доставки заданное число секунд, либо мгновенно сбросить соединение с отправкой пакета RST (жесткий разрыв) (optval struct linger).
        setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeout, sizeof(timeout));
        setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (const char*)&timeout, sizeof(timeout));
        // int connect(int sockfd, const struct sockaddr *addr, socklen_t addrlen); если вернул ноль, то для TCP это означает, что трехэтапное рукопожатие успешно завершено и соединение установлено; для UDP — что адрес по умолчанию привязан к сокету
        // struct sockaddr {sa_family_t sa_family; char sa_data[14]; }; // 1 - семейство адресов (2 байта, например AF_INET) 2 - все остальные данные адреса в куче (14 байт)
        bool result = (connect(sock, (sockaddr*)&addr, sizeof(addr)) == 0);
        // int WSAAPI closesocket(SOCKET s); - принимает дескриптор, возвращает отрицательное при ошибке.
        closesocket(sock);
        // int WSAAPI WSACleanup(void); - возвращает SOCKET_ERROR при ошибке, уменьшает счётчик ссылок Ws2_32.dll при вызове библиотек в многопоточном приложении.
        WSACleanup();
        return result;
    #else
        // int socket(int domain, int type, int protocol);
        // domain (int). Домен коммуникации (семейство протоколов), определяющий формат адресов. В Unix-документации вместо AF_* (Address Family) часто встречаются константы PF_* (Protocol Family), но в POSIX они имеют одинаковые числовые значения
        int sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) return false;
        // struct timeval { time_t tv_sec; suseconds_t tv_usec; }; tv_usec - микросекунды (sys/time.h)
        struct timeval timeout{};
        timeout.tv_sec = 3;
        timeout.tv_usec = 0;
        setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
        setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));
        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_port = htons(53);
        // int inet_pton(int af, const char *src, void *dst); - записывает бинарный адрес из строки src в структуру, переданную как dst в af: семейство адресов
        inet_pton(AF_INET, "8.8.8.8", &addr.sin_addr);
        bool result = (connect(sock, (sockaddr*)&addr, sizeof(addr)) == 0);
        close(sock);
        return result;
    #endif
    }
    std::string getCurrentDirectory() { 
    #ifdef _WIN32
        // DWORD GetCurrentDirectoryW(DWORD nBufferLength, LPWSTR lpBuffer); - возвращает количество символов записанных в буфер (в буфере абсолютный путь в UTF-16), если передать NULL, то вернёт размер (<winbase.h>, kernel32.dll)
        DWORD size = GetCurrentDirectoryW(0, nullptr);
        if (size == 0) return "";
        std::wstring wpath(size, L'\0');
        if (GetCurrentDirectoryW(size, &wpath[0]) == 0) return "";
        if (!wpath.empty() && wpath.back() == L'\0') wpath.pop_back();
        int utf8_size = WideCharToMultiByte(CP_UTF8, 0, wpath.c_str(), -1, nullptr, 0, nullptr, nullptr); // если буфер lpMultiByteStr это NULL, то возвращает размер
        if (utf8_size == 0) return "";
        std::string result(utf8_size - 1, '\0');
        WideCharToMultiByte(CP_UTF8, 0, wpath.c_str(), -1, &result[0], utf8_size, nullptr, nullptr);
        return result;
    #else
        char buffer[4096];
        // char *getcwd(char *buf, size_t size); - системный вызов - записывает в массив символов полный путь с нулём (unistd.h)
        if (getcwd(buffer, sizeof(buffer)) != nullptr) return std::string(buffer);
        return "";
    #endif
    }
    uint64_t get_cpu_cycles() {
    #if defined(_MSC_VER) && (defined(_M_IX86) || defined(_M_X64))
        //unsigned __int64 __rdtsc(void); - возвращает 64-битное значение счетчика тактов процессора с момента его последнего сброса (<intrin.h> или <x86intrin.h>)
        return static_cast<uint64_t>(__rdtsc());
    #elif defined(__GNUC__) && (defined(__i386__) || defined(__x86_64__))
        uint32_t low = 0, high = 0;
        // __asm__ __volatile__ ( "instruction" : output_operands : input_operands : clobbered_registers ); - ассемблерный код, который компилятор не может менять, output_operands: Список выходных C-переменных, в которые будут записаны значения из регистров процессора, 
        // clobbered_registers: Список регистров или флагов (например, "memory", "cc"), которые ассемблерный код перезаписывает в процессе работы, чтобы компилятор не хранил в них важные данные
        __asm__ __volatile__("rdtsc" : "=a"(low), "=d"(high));
        return (static_cast<uint64_t>(high) << 32) | static_cast<uint64_t>(low); // распределение 32 битных чисел по 64 битному числу.
    #else
        return 0;
    #endif
    }
    uint64_t get_monotonic_time_ns() { // TODO: переписать кроссплатформенную часть на стандарт С++11 через timespec
        auto now = std::chrono::steady_clock::now();
        auto duration = now.time_since_epoch();
        return std::chrono::duration_cast<std::chrono::nanoseconds>(duration).count();
    }
};
namespace DebugShell {
static inline constexpr std::string rawname = "mysh";
static inline const std::wstring rawname_wstring = L"mysh";
namespace SIG {
static inline constexpr int HUP = 1;
static inline constexpr int INT = 2;
static inline constexpr int QUIT = 3;
static inline constexpr int KILL = 9;
static inline constexpr int TERM = 15;
static inline constexpr int CONT = 18;
static inline constexpr int STOP = 19;
static inline constexpr int TSTP = 20;
static inline constexpr int PERMISSION_DENIED_OR_INVALID_EXECUTABLE = 126;
static inline constexpr int COMMAND_NOT_FOUND = 127;
static inline constexpr int EXIT_BASE = 128;
}
enum class TokenType { Word, Pipe, Amp, Semi, AndIf, OrIf, LParen, RParen, Less, Greater, DGreat, Eof }; // ограничение области видимости сравнительно обычного enum
struct Token {
    TokenType type = TokenType::Eof;
    std::string text;
};
struct Redirect {
    std::string op;
    std::string file;
};
struct Node {
    enum Kind { List, AndOr, Pipeline, Simple, Subshell }; // список возможных видов узла AST
    Kind kind = List; // текущий вид узла для интерпретации
    std::vector<std::shared_ptr<Node>> children; // умные указатели на дочерние узлы (умные т.к. иначе рекурсивность возникает) вида shared_ptr ввиду ссылок в нескольких местах
    std::vector<std::string> ops; // вектор строк разделителей между children
    std::vector<std::string> words;
    std::vector<Redirect> redirects;
};
using NodePtr = std::shared_ptr<Node>; // NodePtr ptr == std::make_shared<Node>();
struct Job {
    int id = 0;
    std::string cmdline;
    int pid = 0;
    bool running = false;
    bool stopped = false;
    int status = 0;
};
struct ShellState {
    std::string cwd; //  текущая рабочая директория
    int last_status = 0;
    std::vector<Job> jobs;
    int next_job_id = 1;
    int current_job_id = 0;
    int previous_job_id = 0;
    int subshell_depth = 0;
    std::vector<std::string> dir_stack; // стек директорий для pushd/popd
};
static std::string trim_copy(const std::string& value) { // обрезка строки без регулярных выражений
    size_t begin = value.find_first_not_of(" \t\r\n\f\v"); // std::string::find_first_not_of() позиция первого символа строки, который не входит в ""
    if (begin == std::string::npos) return ""; // static const size_t npos = -1; == no position (никакая позиция не может быть равна верхней границе)
    size_t end = value.find_last_not_of(" \t\r\n\f\v");
    return value.substr(begin, end - begin + 1);
}
static void append_utf8(std::string& out, unsigned int cp) { // в конец строки добавить байты, которыми cp кодируется в UTF-8
    if (cp < 0x80) out.push_back(static_cast<char>(cp)); // ascii
    else if (cp < 0x800) { // 110xxxxx 10xxxxxx
        out.push_back(static_cast<char>(0xC0 | (cp >> 6))); // 0xC0 == 11000000, старшие биты в первый байт
        out.push_back(static_cast<char>(0x80 | (cp & 0x3F))); // 0x80 == 10000000, младшие 6 бит во второй байт, 00111111 == 0x3F
    } else if (cp < 0x10000) { // 1110xxxx 10xxxxxx 10xxxxxx
        out.push_back(static_cast<char>(0xE0 | (cp >> 12))); // старшие 4 бита, 11100000 == 0xE0
        out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F))); // средние 6 бит
        out.push_back(static_cast<char>(0x80 | (cp & 0x3F))); // младшие 6 бит
    } else { // 11110xxx 10xxxxxx 10xxxxxx 10xxxxxx
        out.push_back(static_cast<char>(0xF0 | (cp >> 18))); // старшие 3 бита, 11110000 == 0xF0
        out.push_back(static_cast<char>(0x80 | ((cp >> 12) & 0x3F))); // средние 6 бит
        out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F))); // средние 6 бит
        out.push_back(static_cast<char>(0x80 | (cp & 0x3F))); // младшие 6 бит
    }
}
static size_t utf8_char_length(const std::string & s, size_t i) { // длина символа UTF-8 в байтах по его первому байту
    unsigned char c = static_cast<unsigned char>(s[i]);
    if (c < 0x80) return 1; // 0xxxxxxx == ascii
    if ((c & 0xE0) == 0xC0) return 2; // 110xxxxx
    if ((c & 0xF0) == 0xE0) return 3; // 1110xxxx
    if ((c & 0xF8) == 0xF0) return 4; // 11110xxx
    return 1; // байт вида 10xxxxxx вне начала символа считается за один, чтобы не зациклиться на битой последовательности
}
static size_t utf8_prev_boundary(const std::string & s, size_t i) { // позиция начала символа, который заканчивается перед байтом i
    if (i == 0) return 0;
    size_t j = i - 1;
    while (j > 0 && (static_cast<unsigned char>(s[j]) & 0xC0) == 0x80) --j; // идём назад через байты-продолжения
    return j;
}
static size_t utf8_next_boundary(const std::string & s, size_t i) { // позиция первого байта символа, идущего за байтом i
    if (i >= s.size()) return s.size();
    size_t len = utf8_char_length(s, i);
    if (i + len > s.size()) return s.size(); // обрезанный символ в конце строки не позволяет выйти за пределы
    return i + len;
}
static bool is_meta(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '|' || c == '&' || c == ';' || c == '(' || c == ')' || c == '<' || c == '>'; }
static const char* token_name(TokenType t) {
    switch (t) {
        case TokenType::Word: return "word";
        case TokenType::Pipe: return "|"; // вывод input[0] передаётся на вход input[1]
        case TokenType::Amp: return "&"; // запуск в фоне
        case TokenType::Semi: return ";";
        case TokenType::AndIf: return "&&"; // input[0] успех => input[1]
        case TokenType::OrIf: return "||"; // input[0] ошибка => input[1]
        case TokenType::LParen: return "(";
        case TokenType::RParen: return ")";
        case TokenType::Less: return "<";
        case TokenType::Greater: return ">";
        case TokenType::DGreat: return ">>";
        case TokenType::Eof: return "end of input";
    }
    return "?";
}

static bool lex(const std::string& input, std::vector<Token>& tokens, std::string& error) {
    tokens.clear(); // уничтожение токенов, размер нулевой
    size_t i = 0;
    const size_t n = input.size();
    auto push = [&](TokenType type, const std::string& text = "") { tokens.push_back({type, text}); }; // [&] обращение к ссылкам вне лямбда-функции; tokens.push_back({type, text}) - создание объекта типа Token из type и text и добавление в массив
    while (i < n) {
        char c = input[i];
        if (c == '\r' || c == ' ' || c == '\t') { ++i; continue; }
        if (c == '\n') {
            push(TokenType::Semi); // \n == ; семантически
            ++i;
            continue;
        }
        if (c == '#') {
            while (i < n && input[i] != '\n') ++i; // пропуск комментария
            continue;
        }
        if (c == '|') {
            if (i + 1 < n && input[i + 1] == '|') {
                push(TokenType::OrIf);
                i += 2;
            } else {
                push(TokenType::Pipe);
                ++i;
            }
            continue;
        }
        if (c == '&') {
            if (i + 1 < n && input[i + 1] == '&') {
                push(TokenType::AndIf);
                i += 2;
            } else {
                push(TokenType::Amp);
                ++i;
            }
            continue;
        }
        if (c == ';') {
            push(TokenType::Semi);
            ++i;
            continue;
        }
        if (c == '(') {
            push(TokenType::LParen);
            ++i;
            continue;
        }
        if (c == ')') {
            push(TokenType::RParen);
            ++i;
            continue;
        }
        if (c == '<') {
            push(TokenType::Less);
            ++i;
            continue;
        }
        if (c == '>') {
            if (i + 1 < n && input[i + 1] == '>') {
                push(TokenType::DGreat);
                i += 2;
            } else {
                push(TokenType::Greater);
                ++i;
            }
            continue;
        }
        std::string word;
        bool got = false;
        while (i < n) { // сбор слова
            c = input[i];
            if (is_meta(c)) break; // разделитель не часть слова
            if (c == '#') { // символ # может быть частью слова
                word.push_back(c);
                ++i;
                got = true;
                continue;
            }
            if (c == '\'') { // обработка одинарных кавычек как регулярного выражения
                ++i;
                while (i < n && input[i] != '\'') {
                    word.push_back(input[i]);
                    ++i;
                }
                if (i >= n) {
                    error = "unterminated single quote";
                    return false;
                }
                ++i;
                got = true;
                continue;
            }
            if (c == '"') { // обработка двойных кавычек с поддержкой регулярных выражений
                ++i;
                while (i < n && input[i] != '"') {
                    if (input[i] == '\\' && i + 1 < n) { // \\ == '\'
                        char nx = input[i + 1];
                        if (nx == '"' || nx == '\\') {
                            word.push_back(nx);
                            i += 2;
                        } else if (nx == '\n') { // перенос длинных строк
                            i += 2;
                        } else { // прочие регулярные выражения
                            word.push_back('\\');
                            word.push_back(nx);
                            i += 2;
                        }
                    } else { // обычные символы
                        word.push_back(input[i]);
                        ++i;
                    }
                }
                if (i >= n) {
                    error = "unterminated double quote";
                    return false;
                }
                ++i;
                got = true;
                continue;
            }
            if (c == '\\') {
                if (i + 1 < n) {
                    char nx = input[i + 1];
                    if (nx == '\n') {
                        i += 2;
                    } else {
                        word.push_back(nx);
                        i += 2;
                    }
                    got = true;
                } else {
                    word.push_back(c);
                    ++i;
                    got = true;
                }
                continue;
            }
            word.push_back(c);
            ++i;
            got = true;
        }
        if (got) push(TokenType::Word, word); // запись захваченного слова
        else if (i < n) {
            error = std::string("unexpected character: ") + c;
            return false;
        }
    }
    push(TokenType::Eof);
    return true;
}
static NodePtr make_node(Node::Kind kind) {
    auto n = std::make_shared<Node>();
    n->kind = kind;
    return n;
}
class Parser {
    std::vector<Token> toks;
    size_t pos = 0;
public:
    std::string error;
    explicit Parser(std::vector<Token> tokens) : toks(std::move(tokens)) {} // explicit – квалификатор конструктора, суть которого в запрете неявных преобразований класса. std::move(tokens) – заполнение внутреннего массива токенов внешним аргументом.
    const Token& peek() const { return toks[pos]; }
    void advance() { if (pos + 1 < toks.size()) ++pos; }
    NodePtr parse() {
        NodePtr root = parse_list();
        if (!error.empty()) return nullptr;
        if (peek().type != TokenType::Eof) {
            error = std::format("syntax error: unexpected {}", token_name(peek().type));
            return nullptr;
        }
        return root;
    }
    NodePtr parse_list() { // ops[i] = разделитель после children[i], а не между ними
        NodePtr node = make_node(Node::List);
        bool first = true; // пустой ввод это ошибка, но хвостовой ; или & после команды нет
        while (true) {
            NodePtr child = parse_and_or();
            if (!error.empty()) return nullptr;
            if (child) {
                node->children.push_back(child);
                node->ops.push_back(""); // заглушка под будущий разделитель
            } else if (first) {
                error = "syntax error: command expected";
                return nullptr;
            }
            first = false;
            if (peek().type == TokenType::Semi || peek().type == TokenType::Amp) {
                if (node->ops.empty()) node->ops.push_back(""); // разделитель без предыдущей команды, ops пуст
                if (peek().type == TokenType::Amp) node->ops.back() = "&";
                else node->ops.back() = ";";
                advance();
                continue;
            }
            break;
        }
        return node;
    }
    NodePtr parse_and_or() { // если нет &&/||, лишний узел AndOr не создаётся, возвращается чистый пайплайн
        NodePtr first = parse_pipeline();
        if (!error.empty() || !first) return first;
        if (peek().type != TokenType::AndIf && peek().type != TokenType::OrIf) return first;
        NodePtr node = make_node(Node::AndOr);
        node->children.push_back(first);
        while (peek().type == TokenType::AndIf || peek().type == TokenType::OrIf) {
            std::string op = token_name(peek().type);
            advance();
            NodePtr next = parse_pipeline();
            if (!error.empty()) return nullptr;
            if (!next) {
                error = "syntax error: pipeline expected";
                return nullptr;
            }
            node->children.push_back(next);
            node->ops.push_back(op); // ops[i] = оператор между children[i] и children[i+1]
        }
        return node;
    }
    NodePtr parse_pipeline() { // аналогично, если нет |, лишний узел Pipeline не создаётся
        NodePtr first = parse_command();
        if (!error.empty() || !first) return first;
        if (peek().type != TokenType::Pipe) return first;
        NodePtr node = make_node(Node::Pipeline);
        node->children.push_back(first);
        while (peek().type == TokenType::Pipe) {
            advance();
            NodePtr next = parse_command();
            if (!error.empty()) return nullptr;
            if (!next) {
                error = "syntax error: command expected";
                return nullptr;
            }
            node->children.push_back(next);
        }
        return node;
    }
    NodePtr parse_command() {
        if (peek().type == TokenType::LParen) return parse_subshell();
        if (peek().type == TokenType::Word || peek().type == TokenType::Less || peek().type == TokenType::Greater || peek().type == TokenType::DGreat) return parse_simple();
        return nullptr;
    }
    bool parse_redirect(Redirect& red) {
        TokenType t = peek().type;
        if (t != TokenType::Less && t != TokenType::Greater && t != TokenType::DGreat) return false;
        red.op = token_name(t);
        advance();
        if (peek().type != TokenType::Word) {
            error = "syntax error: redirection expects word";
            return false;
        }
        red.file = peek().text;
        advance();
        return true;
    }
    NodePtr parse_simple() { // редиректы могут идти до, после и между словами команды
        NodePtr node = make_node(Node::Simple);
        while (true) {
            Redirect red;
            if (parse_redirect(red)) node->redirects.push_back(red);
            else break;
        }
        if (!error.empty()) return nullptr;
        if (peek().type != TokenType::Word) {
            error = "syntax error: command expected";
            return nullptr;
        }
        while (true) {
            if (peek().type == TokenType::Word) {
                node->words.push_back(peek().text);
                advance();
                continue;
            }
            Redirect red;
            if (parse_redirect(red)) node->redirects.push_back(red);
            else break;
        }
        if (!error.empty()) return nullptr;
        if (node->words.empty()) {
            error = "syntax error: empty command";
            return nullptr;
        }
        return node;
    }
    NodePtr parse_subshell() {
        advance();
        NodePtr list = parse_list();
        if (!error.empty()) return nullptr;
        if (peek().type != TokenType::RParen) {
            error = "syntax error: ) expected";
            return nullptr;
        }
        advance();
        NodePtr node = make_node(Node::Subshell);
        node->children.push_back(list);
        while (true) { // редиректы после ) применяются ко всему подшеллу, т.е. (cmd) > file
            Redirect red;
            if (parse_redirect(red)) node->redirects.push_back(red);
            else break;
        }
        if (!error.empty()) return nullptr;
        return node;
    }
};
#ifdef _WIN32
// std::basic_string<wchar_t> == std::wstring => UTF-16
// CP_UTF8 == 65001
static std::wstring utf8_to_wide(const std::string& s) {
    if (s.empty()) return std::wstring();
    // int MultiByteToWideChar(UINT CodePage, DWORD dwFlags, LPCCH lpMultiByteStr, int cbMultiByte, LPWSTR lpWideCharStr, int cchWideChar); lpMultiByteStr - указатель на строку, cbMultiByte - длина, если == -1 то чтение до \0, 
    int size = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, nullptr, 0); // т.к. cchWideChar == 0 то ничего не пишет в s
    if (size <= 0) return std::wstring();
    std::wstring w(static_cast<size_t>(size - 1), L'\0'); // заполнение строки широкими нулями
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, &w[0], size); // преобразование строки в строку длина которой равна количеству широких символов без завершающего нуля
    return w;
}
static std::string win_error_message(DWORD code) {
    // LPSTR - LP = Long pointer, STR = string, => LPSTR = long pointer string ~ char*
    LPSTR buf = nullptr;
    // DWORD FormatMessageA(DWORD dwFlags, LPCVOID lpSource, DWORD dwMessageId, DWORD dwLanguageId, LPSTR lpBuffer, DWORD nSize, va_list* Arguments); lpBuffer при FORMAT_MESSAGE_ALLOCATE_BUFFER - выделяет память через локальную кучу Windows и кладёт адрес этой памяти в переменную
    //FORMAT_MESSAGE_IGNORE_INSERTS т.к. Arguments == nullptr, FORMAT_MESSAGE_FROM_SYSTEM т.к. lpSource == nullptr, 
    FormatMessageA(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, nullptr, code, 0, reinterpret_cast<LPSTR>(&buf), 0, nullptr);
    std::string s = buf ? std::string(buf) : std::string("unknown error");
    // HLOCAL LocalFree(HLOCAL hMem); HLOCAL это HANDLE выделанная в куче Windows
    if (buf) LocalFree(buf);
    while (!s.empty() && (s.back() == '\n' || s.back() == '\r')) s.pop_back(); // удаление лишних символов.
    return s;
}
static std::wstring quote_win(const std::wstring& s) { // экранирование обратных слэшей и двойных кавычек внутри широкой строки
    std::wstring r = L"\"";
    int backslashes = 0;
    for (wchar_t c : s) {
        if (c == L'\\') {
            ++backslashes;
            continue;
        }
        if (c == L'"') {
            r.append(backslashes + 1, L'\\');
            r.push_back(L'"');
            backslashes = 0;
            continue;
        }
        r.append(backslashes, L'\\');
        r.push_back(c);
        backslashes = 0;
    }
    r.append(backslashes, L'\\');
    r.push_back(L'"');
    return r;
}
static std::string to_wsl_path(const std::string& p) {
    std::error_code ec; // структура с методами .message(), .value(), .category()
    std::filesystem::path abs = std::filesystem::absolute(p, ec); // std::filesystem::absolute() преобразует любой относительный путь в абсолютный с проверкой существования
    if (ec) abs = p; // если директория абсолютно недоступна/не существует => относительно
    std::string s = abs.generic_string(); // обычные слэши
    if (s.size() >= 2 && s[1] == ':') {
        char drive = static_cast<char>(std::tolower(static_cast<unsigned char>(s[0])));
        std::string rest = s.substr(2); // первый символ имя диска, второе это :
        size_t start = rest.find_first_not_of("/\\");
        if (start == std::string::npos) rest.clear();
        else rest = rest.substr(start);
        return std::string("/mnt/") + drive + (rest.empty() ? "" : ("/" + rest));
    }
    if (s.empty()) return "/";
    if (s[0] != '/') return "/" + s;
    return s;
}
static std::string translate_wsl_arg(const std::string& arg, const std::string& cwd) {
    if (arg == "-") return arg;
    std::filesystem::path p(arg);
    std::error_code ec;
    std::filesystem::path full = p.is_absolute() ? p : (std::filesystem::path(cwd) / p);
    full = full.lexically_normal(); // убирает /./ и избыточные / и не обращается к файлу без знания о cwd
    bool looks_path = (arg.size() >= 2 && arg[1] == ':') || (!arg.empty() && (arg[0] == '/' || arg[0] == '.')) || std::filesystem::exists(full, ec);
    if (looks_path) return to_wsl_path(full.string());
    return arg;
}
static bool is_unix_utility(const std::string& name) {
    static const char* utils[] = {"ls","grep","cat","head","tail","wc","sort","uniq","find","sed","awk","tr","cut","paste","env","printenv","which","whereis","basename","dirname","mkdir","rmdir","touch","rm","cp","mv","ln","chmod","df","du","ps","tree","file","stat","date","uptime","uname","id","whoami","hostname","ping","curl","wget"};
    for (const char* u : utils) if (name == u) return true;
    return false;
}
#endif
}
class Log {
private:
    std::ofstream file;
    std::string filepath;
    Log() = default;
public:
    static Log& getInstance() {
        static Log instance;
        return instance;
    }
    Log(const Log&) = delete;
    Log& operator=(const Log&) = delete;
    static void raylib_log_callback(int logLevel, const char* text, va_list args) {
        char buffer[2048];
        vsnprintf(buffer, sizeof(buffer), text, args);
        std::string type;
        switch (logLevel) {
            case LOG_TRACE: type = "TRACE"; break;
            case LOG_DEBUG: type = "DEBUG"; break;
            case LOG_INFO: type = "INFO"; break;
            case LOG_WARNING: type = "WARNING"; break;
            case LOG_ERROR: type = "ERROR"; break;
            case LOG_FATAL: type = "FATAL"; break;
            default: type = "UNKNOWN"; break;
        }
        getInstance().add(std::string(buffer), type);
    }
    bool create(const std::string &path) {
        filepath = path;
        std::filesystem::path fsPath(path);
        if (fsPath.has_parent_path()) std::filesystem::create_directories(fsPath.parent_path());
        file.open(path, std::ios::out | std::ios::trunc);
        return file.is_open();
    }
    void add(const std::string &msg, const std::string &type) {
        if (file.is_open()) {
            file << "[" << type << "] " << msg << "\n";
            file.flush();
        }
    }
    void close() { if (file.is_open()) file.close(); }
};
class TextParser {
public:
    struct Event {
        enum class Type { Scene, Show, PlaySound };
        Type type;
        std::string value;
    };
private:
    struct Command {
        enum class Type { Text, Scene, Show, PlaySound, Label, Jump, Call, Return };
        Type type;
        std::string text;
        std::string target;
    };
    struct Frame { int return_index; };
    std::vector<Command> commands;
    std::unordered_map<std::string, int> labels;
    std::vector<Frame> call_stack;
    int pc = 0;
    int current_index = 0;
    bool has_current = false;
    bool has_error = false;
    std::string current_text;
    std::string error_message;
    static std::string trim(const std::string& value) {
        size_t begin = value.find_first_not_of(" \t\r\n\f\v");
        if (begin == std::string::npos) return "";
        size_t end = value.find_last_not_of(" \t\r\n\f\v");
        return value.substr(begin, end - begin + 1);
    }
    static std::string strip_quotes(const std::string& value) {
        if (value.size() >= 2 && value.front() == '"' && value.back() == '"') return trim(value.substr(1, value.size() - 2));
        return value;
    }
    // explicit basic_istringstream(const std::string& str, std::ios_base::openmode mode = std::ios_base::in); - принимает на вход строку, которую можно парсить/читать/писать как в поток std::cin/std::ifstream
    static std::string read_argument(std::istringstream& stream) {
        std::string rest;
        // std::getline(std::basic_istream<CharT, Traits>& input, std::basic_string<CharT, Traits, Allocator>& str) - считывает символы из входного потока в строку пока не встретит \n, строка очищается предварительно
        std::getline(stream, rest);
        return strip_quotes(trim(rest));
    }
    static std::string normalize_label(std::string value) {
        value = trim(value);
        if (!value.empty() && value.back() == ':') value.pop_back();
        return trim(value);
    }
    bool resolve_target(const std::string& target, int& index) {
        auto it = labels.find(target);
        if (it == labels.end()) {
            has_error = true;
            error_message = "Unknown label: " + target;
            return false;
        }
        index = it->second;
        return true;
    }
    bool run(std::vector<Event>& events) {
        events.clear();
        int guard = 0;
        while (pc >= 0 && pc < static_cast<int>(commands.size())) {
            if (++guard > INT32_MAX) {
                has_error = true;
                error_message = "Execution limit exceeded";
                has_current = false;
                return false;
            }
            Command cmd = commands[pc++];
            switch (cmd.type) {
                case Command::Type::Text:
                    current_text = cmd.text;
                    current_index = pc - 1;
                    has_current = true;
                    return true;
                case Command::Type::Scene:
                    events.push_back({Event::Type::Scene, cmd.text});
                    break;
                case Command::Type::Show:
                    events.push_back({Event::Type::Show, cmd.text});
                    break;
                case Command::Type::PlaySound:
                    events.push_back({Event::Type::PlaySound, cmd.text});
                    break;
                case Command::Type::Label:
                    break;
                case Command::Type::Jump: {
                    int next = 0;
                    if (!resolve_target(cmd.target, next)) {
                        has_current = false;
                        return false;
                    }
                    pc = next;
                    break;
                }
                case Command::Type::Call: {
                    int next = 0;
                    if (!resolve_target(cmd.target, next)) {
                        has_current = false;
                        return false;
                    }
                    call_stack.push_back({pc});
                    pc = next;
                    break;
                }
                case Command::Type::Return: {
                    if (call_stack.empty()) {
                        has_current = false;
                        return false;
                    }
                    pc = call_stack.back().return_index;
                    call_stack.pop_back();
                    break;
                }
            }
        }
        has_current = false;
        return false;
    }
public:
    TextParser() = default;
    bool LoadFromMemory(const char* data, size_t size) {
        commands.clear();
        labels.clear();
        call_stack.clear();
        pc = 0;
        current_index = 0;
        has_current = false;
        has_error = false;
        current_text.clear();
        error_message.clear();
        std::string content(data, size);
        std::istringstream stream(content);
        std::string raw;
        while (std::getline(stream, raw)) {
            std::string line = trim(raw);
            if (line.empty()) continue;
            if (line.size() >= 2 && line.front() == '"' && line.back() == '"') {
                commands.push_back({Command::Type::Text, strip_quotes(line), ""});
                continue;
            }
            std::istringstream command_stream(line);
            std::string first;
            command_stream >> first;
            if (first == "label") {
                std::string arg = normalize_label(read_argument(command_stream));
                if (!arg.empty()) {
                    labels[arg] = static_cast<int>(commands.size());
                    commands.push_back({Command::Type::Label, "", arg});
                } else {
                    commands.push_back({Command::Type::Text, line, ""});
                }
            } else if (first == "jump") {
                std::string arg = normalize_label(read_argument(command_stream));
                if (!arg.empty()) {
                    commands.push_back({Command::Type::Jump, "", arg});
                } else {
                    commands.push_back({Command::Type::Text, line, ""});
                }
            } else if (first == "call") {
                std::string arg = normalize_label(read_argument(command_stream));
                if (!arg.empty()) {
                    commands.push_back({Command::Type::Call, "", arg});
                } else {
                    commands.push_back({Command::Type::Text, line, ""});
                }
            } else if (first == "return") {
                commands.push_back({Command::Type::Return, "", ""});
            } else if (first == "scene") {
                std::string arg = read_argument(command_stream);
                if (!arg.empty()) commands.push_back({Command::Type::Scene, arg, ""});
            } else if (first == "show") {
                std::string arg = read_argument(command_stream);
                if (!arg.empty()) commands.push_back({Command::Type::Show, arg, ""});
            } else if (first == "play") {
                std::string second;
                command_stream >> second;
                if (second == "sound") {
                    std::string arg = read_argument(command_stream);
                    if (!arg.empty()) commands.push_back({Command::Type::PlaySound, arg, ""});
                } else {
                    commands.push_back({Command::Type::Text, line, ""});
                }
            } else {
                commands.push_back({Command::Type::Text, line, ""});
            }
        }
        return true;
    }
    bool Start(std::vector<Event>& events) {
        call_stack.clear();
        pc = 0;
        current_index = 0;
        has_current = false;
        has_error = false;
        current_text.clear();
        error_message.clear();
        auto it = labels.find("_start");
        if (it != labels.end()) pc = it->second;
        return run(events);
    }
    bool Advance(std::vector<Event>& events) { return run(events); }
    bool HasCurrentText() const { return has_current; }
    std::string GetText() const { return current_text; }
    bool HasError() const { return has_error; }
    std::string GetError() const { return error_message; }
    int GetPosition() const { return current_index; }
    int GetTotalLines() const { return static_cast<int>(commands.size()); }
    int GetCallDepth() const { return static_cast<int>(call_stack.size()); }
};
class ResourceManager {
private:
    Config& config;
    Log& log;
    std::unordered_map<std::string, Texture2D> texture_cache;
    std::unordered_map<std::string, Font> font_cache;
    std::unordered_map<std::string, Sound> sound_cache;
    float sfx_volume = 1.0f;
    std::string full_path(const std::string& path) { return config.gamedir + path; }
    static bool has_extension_ci(const std::string& value, const char* ext) {
        size_t len = value.size();
        size_t ext_len = strlen(ext);
        if (len < ext_len) return false;
        const char* tail = value.c_str() + len - ext_len;
        for (size_t i = 0; i < ext_len; i++) if (std::tolower(static_cast<unsigned char>(tail[i])) != std::tolower(static_cast<unsigned char>(ext[i]))) return false;
        return true;
    }
    static std::string replace_extension(const std::string& value, const std::string& ext) {
        std::filesystem::path p(value);
        p.replace_extension(ext);
        return p.string();
    }
    Texture2D LoadTextureFromAvif(const unsigned char* data, std::size_t size) {
        avifDecoder* decoder = avifDecoderCreate();
        if (!decoder) {
            log.add("avifDecoderCreate failed", config.err_type);
            return {0};
        }
        avifResult result = avifDecoderSetIOMemory(decoder, data, size);
        if (result != AVIF_RESULT_OK) {
            log.add(std::string("avifDecoderSetIOMemory: ") + avifResultToString(result), config.err_type);
            avifDecoderDestroy(decoder);
            return {0};
        }
        result = avifDecoderParse(decoder);
        if (result != AVIF_RESULT_OK) {
            log.add(std::string("avifDecoderParse: ") + avifResultToString(result), config.err_type);
            avifDecoderDestroy(decoder);
            return {0};
        }
        result = avifDecoderNextImage(decoder);
        if (result != AVIF_RESULT_OK) {
            log.add(std::string("avifDecoderNextImage: ") + avifResultToString(result), config.err_type);
            avifDecoderDestroy(decoder);
            return {0};
        }
        avifRGBImage rgb;
        avifRGBImageSetDefaults(&rgb, decoder->image);
        rgb.format = AVIF_RGB_FORMAT_RGBA;
        rgb.depth = 8;
        result = avifRGBImageAllocatePixels(&rgb);
        if (result != AVIF_RESULT_OK) {
            log.add(std::string("avifRGBImageAllocatePixels: ") + avifResultToString(result), config.err_type);
            avifDecoderDestroy(decoder);
            return {0};
        }
        result = avifImageYUVToRGB(decoder->image, &rgb);
        if (result != AVIF_RESULT_OK) {
            log.add(std::string("avifImageYUVToRGB: ") + avifResultToString(result), config.err_type);
            avifRGBImageFreePixels(&rgb);
            avifDecoderDestroy(decoder);
            return {0};
        }
        Image img{0};
        img.data = rgb.pixels;
        img.width = static_cast<int>(rgb.width);
        img.height = static_cast<int>(rgb.height);
        img.mipmaps = 1;
        img.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
        Texture2D tex = LoadTextureFromImage(img);
        avifRGBImageFreePixels(&rgb);
        avifDecoderDestroy(decoder);
        return tex;
    }
public:
    ResourceManager(Config& cfg) : config(cfg), log(Log::getInstance()) {}
    ~ResourceManager() { shutdown_all(); }
    static const ResourceInfo* find_resource(const char* path) {
        return ::get_resource(path);
    }
    static int* supported_codepoints(const unsigned char* data, int max_cp, int* out_count) {
        stbtt_fontinfo info;
        int offset = stbtt_GetFontOffsetForIndex(data, 0);
        if (offset < 0 || !stbtt_InitFont(&info, data, offset)) { *out_count = 0; return nullptr; }
        std::vector<int> found;
        for (int cp = 0x20; cp <= max_cp; cp++) {
            if (cp >= 0xD800 && cp <= 0xDFFF) continue;
            if (stbtt_FindGlyphIndex(&info, cp) != 0) found.push_back(cp);
        }
        *out_count = static_cast<int>(found.size());
        if (found.empty()) return nullptr;
        int* result = static_cast<int*>(malloc(found.size() * sizeof(int)));
        memcpy(result, found.data(), found.size() * sizeof(int));
        return result;
    }
    void shutdown_audio() {
        if (!IsAudioDeviceReady()) {
            sound_cache.clear();
            return;
        }
        for (auto& pair : sound_cache) {
            StopSound(pair.second);
            UnloadSound(pair.second);
        }
        sound_cache.clear();
    }
    void shutdown_all() {
        shutdown_audio();
        for (auto& pair : texture_cache) UnloadTexture(pair.second);
        texture_cache.clear();
        for (auto& pair : font_cache) UnloadFont(pair.second);
        font_cache.clear();
    }
    static const char* detect_image_format(const unsigned char* data, std::size_t size) {
        if (!data || size < 4) return nullptr;
        if (size >= 8 && data[0] == 0x89 && data[1] == 'P' && data[2] == 'N' && data[3] == 'G' && data[4] == 0x0D && data[5] == 0x0A && data[6] == 0x1A && data[7] == 0x0A) return ".png";
        if (data[0] == 0xFF && data[1] == 0xD8 && data[2] == 0xFF) return ".jpg";
        if (data[0] == 'B' && data[1] == 'M') return ".bmp";
        if (data[0] == 'G' && data[1] == 'I' && data[2] == 'F' && data[3] == '8') return ".gif";
        if (size >= 12 && std::memcmp(data, "qoif", 4) == 0) return ".qoi";
        if (size >= 12 && std::memcmp(data, "RIFF", 4) == 0 && std::memcmp(data + 8, "WEBP", 4) == 0) return ".webp";
        if (size >= 12 && std::memcmp(data + 4, "ftyp", 4) == 0) {
            std::size_t box_size = (static_cast<std::size_t>(data[0]) << 24) | (static_cast<std::size_t>(data[1]) << 16) | (static_cast<std::size_t>(data[2]) << 8) | static_cast<std::size_t>(data[3]);
            std::size_t limit = (box_size >= 16 && box_size <= size) ? box_size : size;
            for (std::size_t offset = 8; offset + 4 <= limit; offset += 4) if (std::memcmp(data + offset, "avif", 4) == 0 || std::memcmp(data + offset, "avis", 4) == 0) return ".avif";
        }
        return nullptr;
    }
    Texture2D LoadTextureFromWebp(const unsigned char* data, std::size_t size) {
        int width = 0;
        int height = 0;
        unsigned char* rgba = WebPDecodeRGBA(data, size, &width, &height);
        if (!rgba) {
            log.add("WebPDecodeRGBA failed", config.err_type);
            return {0};
        }
        Image img{0};
        img.data = rgba;
        img.width = width;
        img.height = height;
        img.mipmaps = 1;
        img.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
        Texture2D tex = LoadTextureFromImage(img);
        WebPFree(rgba);
        return tex;
    }
    Texture2D LoadTexture(const std::string& path) {
        std::string cache_key = full_path(path);
        auto it = texture_cache.find(cache_key);
        static const char* fallback_exts[] = {".avif", ".png", ".jpg", ".jpeg", ".webp", ".bmp", ".tga", ".gif"};
        if (it != texture_cache.end()) return it->second;
        std::string actual = cache_key;
        const ResourceInfo* res = find_resource(actual.c_str());
        for (size_t i = 0; i < sizeof(fallback_exts)/sizeof(fallback_exts[0]) && !res; i++) {
            std::string candidate = replace_extension(cache_key, fallback_exts[i]);
            if (candidate == cache_key) continue;
            res = find_resource(candidate.c_str());
            if (res) actual = candidate;
        }
        if (!res) {
            log.add("Resource not found: " + cache_key, config.err_type);
            return {0};
        }
        const char* detected = detect_image_format(res->data, res->size);
        Texture2D tex{0};
        if (detected && std::strcmp(detected, ".avif") == 0) tex = LoadTextureFromAvif(res->data, res->size);
        else if (detected && std::strcmp(detected, ".webp") == 0) tex = LoadTextureFromWebp(res->data, res->size);
        else {
            const char* ext = detected;
            if (!ext) {
                ext = strrchr(actual.c_str(), '.');
                if (!ext) ext = ".raw";
            }
            Image img = LoadImageFromMemory(ext, res->data, static_cast<int>(res->size));
            if (img.data) tex = LoadTextureFromImage(img);
            else log.add(std::string("Image decode failed: ") + actual + " (ext: " + ext + ", size: " + std::to_string(res->size) + ")", config.err_type);
            UnloadImage(img);
        }
        texture_cache[cache_key] = tex;
        return tex;
    }
    Font LoadFont(const std::string& path, int fontSize, int* fontChars, int glyphCount) {
        std::string full = full_path(path);
        auto it = font_cache.find(full);
        if (it != font_cache.end()) return it->second;
        const ResourceInfo* res = find_resource(full.c_str());
        if (!res) {
            log.add("Resource not found: " + full, config.err_type);
            return {0};
        }
        const char* ext = strrchr(full.c_str(), '.');
        if (!ext) ext = ".ttf";
        Font fnt = LoadFontFromMemory(ext, res->data, static_cast<int>(res->size), fontSize, fontChars, glyphCount);
        font_cache[full] = fnt;
        return fnt;
    }
    Music LoadMusic(const std::string& path) {
        std::string full = full_path(path);
        const ResourceInfo* res = find_resource(full.c_str());
        if (!res) {
            log.add("Resource not found: " + full, config.err_type);
            return Music{};
        }
        const char* ext = strrchr(full.c_str(), '.');
        if (!ext) ext = ".ogg";
        Music mus = LoadMusicStreamFromMemory(ext, res->data, static_cast<int>(res->size));
        if (!IsMusicValid(mus)) log.add("Could not load music file: " + full, config.err_type);
        return mus;
    }
    Sound LoadSound(const std::string& path) {
        std::string full = full_path(path);
        auto it = sound_cache.find(full);
        if (it != sound_cache.end()) return it->second;
        const ResourceInfo* res = find_resource(full.c_str());
        if (!res) {
            log.add("Resource not found: " + full, config.err_type);
            return Sound{};
        }
        const char* ext = strrchr(full.c_str(), '.');
        if (!ext) ext = ".ogg";
        Wave wave = LoadWaveFromMemory(ext, res->data, static_cast<int>(res->size));
        if (!IsWaveValid(wave)) {
            log.add("Could not load wave: " + full, config.err_type);
            return Sound{};
        }
        Sound snd = LoadSoundFromWave(wave);
        UnloadWave(wave);
        if (!IsSoundValid(snd)) {
            log.add("Could not load sound: " + full, config.err_type);
            return Sound{};
        }
        sound_cache[full] = snd;
        return snd;
    }
    void set_sfx_volume(float v) {
        if (v < 0.0f) v = 0.0f;
        if (v > 1.0f) v = 1.0f;
        sfx_volume = v;
    }
    void PlayScriptSound(const std::string& path) {
        Sound snd = LoadSound(path);
        if (IsSoundValid(snd)) {
            SetSoundVolume(snd, sfx_volume);
            ::PlaySound(snd);
        }
    }
    void stop_all_sounds() { for (auto& pair : sound_cache) StopSound(pair.second); }
    const ResourceInfo* LoadText(const std::string& path) {
        std::string full = full_path(path);
        const ResourceInfo* res = find_resource(full.c_str());
        if (!res) log.add("Resource not found: " + full, config.err_type);
        return res;
    }
};
class MusicController {
private:
    ResourceManager* resources;
    Config* config;
    Log* log;
    Music music;
    std::thread update_thread;
    // std::atomic<T> - обёртка над значением типа T, операции с которой атомарны относительно других потоков, т.е. один поток не может увидеть или изменить промежуточное состоянии операции, т.е. один поток  не может случайно поменять значение при взаимодействии с операцией, когда происходит взаимодействие в другом потоке.
    std::atomic<bool> loaded;
    std::atomic<bool> playing;
    std::atomic<bool> keep_running;
    bool load_attempted;
    float volume;
    int last_width;
    int last_height;
    void update_loop() {
        while (keep_running) {
            if (playing) UpdateMusicStream(music);
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
    }
public:
    MusicController(ResourceManager* res, Config* cfg, Log* l) : resources(res), config(cfg), log(l), music{}, loaded(false), playing(false), keep_running(false), load_attempted(false), volume(1.0f), last_width(-1), last_height(-1) {}
    ~MusicController() { shutdown(); }
    void load(const std::string& path) {
        if (loaded) return;
        music = resources->LoadMusic(path);
        if (IsMusicValid(music)) {
            loaded = true;
            SetMusicVolume(music, volume);
        }
    }
    void play() {
        if (!loaded || playing) return;
        PlayMusicStream(music);
        playing = true;
        keep_running = true;
        // std::thread - первый аргумент это функция/функтор/метод, остальные аргументы это те которые можно передать в саму функцию. this в данном контексте это указание на экземпляр объекта этого класса.
        update_thread = std::thread(&MusicController::update_loop, this);
    }
    void stop() {
        keep_running = false;
        if (update_thread.joinable()) update_thread.join();
        if (playing) {
            StopMusicStream(music);
            playing = false;
        }
    }
    void shutdown() {
        stop();
        if (loaded) {
            UnloadMusicStream(music);
            loaded = false;
        }
    }
    void set_volume(float v) {
        if (v < 0.0f) v = 0.0f;
        if (v > 1.0f) v = 1.0f;
        volume = v;
        if (loaded) SetMusicVolume(music, volume);
    }
    float get_volume() const { return volume; }
    void on_window_resize() {
        int current_width = GetScreenWidth();
        int current_height = GetScreenHeight();
        if (current_width == last_width && current_height == last_height) return;
        last_width = current_width;
        last_height = current_height;
        if (!playing && !load_attempted) {
            load_attempted = true;
            load("Audio/Music/Tambovskie_ogurchiki.ogg");
            play();
        }
    }
};
class DebugConsole {
public:
    static DebugConsole& instance() { // singleton: локальный static создаётся один раз при первом обращении и уничтожается при завершении программы
        static DebugConsole inst;
        return inst;
    }
    ~DebugConsole() { shutdown(); }
    void init(Config* cfg, ResourceManager* res = nullptr) {
        if (running) return;
        config = cfg;
        resources = res;
        {
            std::lock_guard<std::mutex> lk(state_mutex); // lock_guard захватывает мьютекс на время блока и отпускает при выходе
            if (state.cwd.empty()) {
                if (config) state.cwd = config->getCurrentDirectory();
                if (state.cwd.empty()) {
                    std::error_code ec;
                    state.cwd = std::filesystem::current_path(ec).string(); // current_path(ec) не бросает исключение, ec хранит ошибку
                    if (state.cwd.empty()) state.cwd = ".";
                }
            }
        }
        update_cwd_display();
        install_interrupt_handler();
        init_job_control();
        running = true;
        worker = std::thread([this]() { worker_loop(); }); // this нужна, чтобы лямбда вызвала метод (worker_loop()) конкретного объекта (DebugConsole)
    }
    void shutdown() {
        {
            std::lock_guard<std::mutex> locker(queue_mutex);
            running = false;
            queue.clear();
        }
        queue_cv.notify_all(); // notify_all будит worker_loop, иначе поток может остаться в cv.wait навсегда
    #if !defined(_WIN32) && !defined(PLATFORM_WEB)
        pid_t pid = static_cast<pid_t>(active_child_pid); // если worker сейчас в read() или waitpid(), join() ниже заблокировался бы навсегда
        if (pid > 0) kill(pid, SIGKILL); // SIGKILL, не SIGINT: при завершении приложения ждать реакции ребёнка незачем
    #endif
        if (worker.joinable()) worker.join(); // join ждёт завершения worker, чтобы деструктор не уничтожил std::thread с активным потоком
        {
            std::lock_guard<std::mutex> locker(threads_mutex);
            for (std::thread& t : bg_threads) if (t.joinable()) t.join(); // ожидание завершения всех прочих фонов тредов
        }
    }
    bool should_quit() const { return request_quit; }
    bool handle_input() {
        if (IsKeyPressed(KEY_RIGHT_SHIFT)) {
            visible = !visible;
            return true;
        }
        if (!visible) return false;
        if (IsKeyPressed(KEY_ENTER)) {
            std::string cmd = input;
            if (!cmd.empty()) {
                if (history.empty() || history.back() != cmd) {
                    history.push_back(cmd);
                }
                history_index = history.size();
            }
            input.clear();
            cursor = 0;
            append_line(DebugShell::rawname + "> " + cmd);
            enqueue(cmd); // пушим команду в массив тредов, которые ожидают выполнения
            return true;
        }
        if ((IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL)) && IsKeyPressed(KEY_C)) { // обработка сигнала ^C
            append_line(DebugShell::rawname + "> ^C");
            interrupt_handler(0);
            return true;
        }
        if (IsKeyPressed(KEY_LEFT)) {
            cursor = DebugShell::utf8_prev_boundary(input, cursor);
            return true;
        }
        if (IsKeyPressed(KEY_RIGHT)) {
            cursor = DebugShell::utf8_next_boundary(input, cursor);
            return true;
        }
        if (IsKeyPressed(KEY_UP)) {
            if (input.empty()) return true;
            size_t start = input.find_last_of(" \t");
            std::string prefix = (start == std::string::npos) ? input : input.substr(start + 1);
            std::string base = (start == std::string::npos) ? "" : input.substr(0, start + 1);
            if (prefix != dir_match_prefix) {
                dir_match_prefix = prefix;
                dir_matches.clear();
                dir_match_index = 0;
                std::error_code ec;
                std::filesystem::path dir(state.cwd);
                if (std::filesystem::is_directory(dir, ec)) {
                    for (const auto& entry : std::filesystem::directory_iterator(dir, ec)) {
                        std::string name = entry.path().filename().string();
                        if (name.find(prefix) == 0) dir_matches.push_back(name);
                    }
                }
            }
            if (!dir_matches.empty()) {
                if (dir_match_index == 0 && input == base + prefix) dir_match_index = dir_matches.size() - 1;
                else dir_match_index = (dir_match_index + dir_matches.size() - 1) % dir_matches.size();
                input = base + dir_matches[dir_match_index];
                cursor = input.size();
            }
            return true;
        }
        if (IsKeyPressed(KEY_DOWN)) {
            if (input.empty()) return true;
            size_t start = input.find_last_of(" \t");
            std::string prefix = (start == std::string::npos) ? input : input.substr(start + 1);
            std::string base = (start == std::string::npos) ? "" : input.substr(0, start + 1);
            if (prefix != dir_match_prefix) {
                dir_match_prefix = prefix;
                dir_matches.clear();
                dir_match_index = 0;
                std::error_code ec;
                std::filesystem::path dir(state.cwd);
                if (std::filesystem::is_directory(dir, ec)) {
                    for (const auto& entry : std::filesystem::directory_iterator(dir, ec)) {
                        std::string name = entry.path().filename().string();
                        if (name.find(prefix) == 0) dir_matches.push_back(name);
                    }
                }
            }
            if (!dir_matches.empty()) {
                dir_match_index = (dir_match_index + 1) % dir_matches.size();
                input = base + dir_matches[dir_match_index];
                cursor = input.size();
            }
            return true;
        }
        if (IsKeyPressed(KEY_TAB)) {
            if (input.empty()) return true;
            size_t start = input.find_last_of(" \t");
            std::string prefix = (start == std::string::npos) ? input : input.substr(start + 1);
            if (prefix.empty()) return true;
            std::vector<std::string> matches;
            if (start == std::string::npos) {
                const char* builtins[] = {"cd", "pwd", "cwd", "echo", "help", "exit", "jobs", "fg", "bg", "kill", "wait", "thread", "clear", "close", "quit", "restart", "reload", "exec", "eval", "pushd", "popd", "dirs", "trap", "export", "unset", "alias", "unalias", "source", "."};
                for (const char* b : builtins) {
                    std::string s(b);
                    if (s.find(prefix) == 0) matches.push_back(s);
                }
                if (prefix.find("config.") == 0) {
                    for (const auto& m : config_method_table()) {
                        std::string s = std::string("config.") + m.name + "()";
                        if (s.find(prefix) == 0) matches.push_back(s);
                    }
                }
            } else {
                std::error_code ec;
                std::filesystem::path dir(state.cwd);
                if (std::filesystem::is_directory(dir, ec)) {
                    for (const auto& entry : std::filesystem::directory_iterator(dir, ec)) {
                        std::string name = entry.path().filename().string();
                        if (name.find(prefix) == 0) matches.push_back(name);
                    }
                }
            }
            if (matches.size() == 1) {
                std::string completion = matches[0].substr(prefix.size());
                input.insert(cursor, completion);
                cursor += completion.size();
            } else if (matches.size() > 1) {
                std::string common = matches[0];
                for (size_t i = 1; i < matches.size(); ++i) {
                    size_t len = 0;
                    while (len < common.size() && len < matches[i].size() && common[len] == matches[i][len]) len++;
                    common = common.substr(0, len);
                }
                if (common.size() > prefix.size()) {
                    std::string completion = common.substr(prefix.size());
                    input.insert(cursor, completion);
                    cursor += completion.size();
                } else {
                    std::string list = "";
                    for (const auto& m : matches) list += m + " ";
                    append_line(list);
                }
            }
            return true;
        }
        if (IsKeyPressed(KEY_END)) {
            cursor = input.size();
            return true;
        }
        if (IsKeyPressed(KEY_BACKSPACE) || IsKeyPressedRepeat(KEY_BACKSPACE)) {
            size_t start = DebugShell::utf8_prev_boundary(input, cursor); // в UTF-8 байты вида 10xxxxxx это продолжения байта; шаг назад находит начало символа, чтобы можно было оперировать двух-трёх байтными символами
            if (start != cursor) {
                input.erase(start, cursor - start); // std::string.erase(i) удаляет хвост строки от начала символа
                cursor = start;
            }
            return true;
        }
        if (IsKeyPressed(KEY_DELETE)) { // KEY_DELETE == del на клаве
            size_t end = DebugShell::utf8_next_boundary(input, cursor); // конец символа справа от каретки
            if (end != cursor) input.erase(cursor, end - cursor); // каретка не меняется, символ под ней просто исчезает
            return true;
        }
        int cp = 0;
        while ((cp = GetCharPressed()) != 0) { // int GetCharPressed возвращает Unicode codepoint для обработки не-ASCII символов, call it multiple times for chars queued, returns 0 when the queue is empty (raylib.h)
            if (cp < 32) continue;
            std::string piece;
            DebugShell::append_utf8(piece, static_cast<unsigned int>(cp)); // собираем байты символа отдельно, чтобы знать их длину
            input.insert(cursor, piece); // std::string.insert(pos, str) вставляет в pos, а не в конец
            cursor += piece.size();
        }
        return true;
    }
private:
    int last_win_w = -1;
    int last_win_h = -1;
public:
    void draw() {
        if (!visible) return;
        float old_scale = ImGui::GetIO().FontGlobalScale;
        //ImGui::GetIO().FontGlobalScale = 1.0f; // сброс масштаба шрифта, чтобы консоль не зависела от глобального UI scale
        
        bool open = visible;
        int screenW = GetScreenWidth();
        int screenH = GetScreenHeight();
        
        bool screen_resized = (last_win_w != screenW || last_win_h != screenH) && (window_size.x != 0.0f && window_size.y != 0.0f);

        if (window_size.x == 0.0f && window_size.y == 0.0f) {
            window_size = ImVec2(screenW * 0.6f, screenH * 0.5f);
            window_pos = ImVec2((screenW - window_size.x) * 0.5f, (screenH - window_size.y) * 0.5f);
            last_win_w = screenW;
            last_win_h = screenH;
        } else if (screen_resized) {
            float rel_x = window_pos.x / static_cast<float>(last_win_w);
            float rel_y = window_pos.y / static_cast<float>(last_win_h);
            float rel_w = window_size.x / static_cast<float>(last_win_w);
            float rel_h = window_size.y / static_cast<float>(last_win_h);
            window_size = ImVec2(screenW * rel_w, screenH * rel_h);
            window_pos = ImVec2(screenW * rel_x, screenH * rel_y);
            last_win_w = screenW;
            last_win_h = screenH;
        }
        ImGuiCond cond = screen_resized ? ImGuiCond_Always : ImGuiCond_FirstUseEver;
        ImGui::SetNextWindowPos(window_pos, cond); // ImGuiCond_FirstUseEver применяет позицию только пока окно не двигали вручную, ImGuiCond_Always форсирует при ресайзе
        ImGui::SetNextWindowSize(window_size, cond);
        ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.0f, 0.0f, 0.0f, 0.95f));
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.2f, 1.0f, 0.2f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.3f, 0.3f, 0.3f, 0.8f));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.50f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, .50f);
        ImGui::Begin("Console", &open, ImGuiWindowFlags_NoCollapse); // &open позволяет ImGui закрыть окно крестиком
        if (!open) visible = false;
        float footer_height = ImGui::GetTextLineHeightWithSpacing();
        ImVec2 child_size = ImVec2(0.0f, -footer_height); // отрицательная высота означает отступ от нижнего края окна
        ImGui::BeginChild("##console_output", child_size, true, ImGuiWindowFlags_AlwaysVerticalScrollbar); // ## генерирует уникальный ID
        {
            std::lock_guard<std::mutex> locker(lines_mutex); // renderer в главном потоке читает lines, worker добавляет строки, поэтому нужно заблокировать эту часть для последовательного рендерера
            ImGui::PushTextWrapPos(0.0f);
            for (const std::string & line : lines) ImGui::TextUnformatted(line.c_str()); // TextUnformatted не парсит printf-форматирование
            if (scroll_request) {
                ImGui::SetScrollHereY(1.0f); // 1.0f прокручивает к нижнему краю
                scroll_request = false;
            }
            ImGui::PopTextWrapPos();
        }
        ImGui::EndChild();
        std::string prompt;
        {
            std::lock_guard<std::mutex> locker(cwd_mutex); // та же причина что и выше - чтение cwd не только рендерером
            prompt = cwd_display;
        }
        prompt += " > ";
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.0f, 0.0f, 1.0f));
        ImGui::TextUnformatted(prompt.c_str());
        ImGui::PopStyleColor();
        ImGui::SameLine(0.0f, 0.0f); // SameLine приклеивает следующий элемент к той же строке
        const char* head_begin = input.data();
        const char* head_end = input.data() + cursor; // голова строки: всё слева от каретки
        const char* tail_begin = input.data() + cursor;
        const char* tail_end = input.data() + input.size(); // хвост строки: всё справа от каретки
        if (head_begin != head_end) {
            ImGui::TextUnformatted(head_begin, head_end); // второй аргумент задаёт конец диапазона, копия строки не создаётся
            ImGui::SameLine(0.0f, 0.0f);
        }
        // double GetTime(void) - Get elapsed time in seconds since InitWindow() (raylib.h)
        bool blink = static_cast<int>(GetTime()) % 2 == 0; // мигающая каретка с частотой 1 Гц
        if (!blink) ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.75f, 1.0f, 0.75f, 0.0f));
        ImGui::TextUnformatted("|");
        if (!blink) ImGui::PopStyleColor();
        if (tail_begin != tail_end) {
            ImGui::SameLine(0.0f, 0.0f);
            ImGui::TextUnformatted(tail_begin, tail_end);
        }
        // ImVec2 GetWindowPos() get current window position in screen space; ImVec2 GetWindowSize() get current window size; (imgui.h)
        window_pos = ImGui::GetWindowPos();
        window_size = ImGui::GetWindowSize(); // позиция и размер сохраняются, чтобы окно не сбрасывалось каждый кадр
        ImGui::End();
        ImGui::PopStyleVar(2); // Pop должен соответствовать количеству Push, иначе стиль утечёт в другие окна
        ImGui::PopStyleColor(3);
        ImGui::GetIO().FontGlobalScale = old_scale;
    }
private:
    // mutex == mutual exclusion object; примитив обеспечивающий взаимоисключающий доступ к разделяемым данным
    std::mutex cwd_mutex;
    std::string cwd_display;
    std::mutex threads_mutex;
    std::vector<std::thread> bg_threads;
#if !defined(_WIN32) && !defined(PLATFORM_WEB)
    std::atomic<int> child_pid{-1};
#endif
    static inline volatile std::sig_atomic_t active_child_pid = 0;
    static inline volatile std::sig_atomic_t interrupt_state = 0;
    static void interrupt_handler(int) {
    #if !defined(_WIN32) && !defined(PLATFORM_WEB)
        pid_t pid = static_cast<pid_t>(active_child_pid);
        if (pid <= 0) return;
        if (interrupt_state == 0) {
            interrupt_state = 1;
            kill(pid, SIGINT);
        } else if (interrupt_state == 1) {
            interrupt_state = 2;
            kill(pid, SIGKILL);
        }
    #endif
    }
    static void install_interrupt_handler() {
    #if !defined(_WIN32) && !defined(PLATFORM_WEB)
        struct sigaction sa{}; //struct sigaction {void (*sa_handler)(int); void (*sa_sigaction)(int, siginfo_t *, void *); sigset_t sa_mask; int sa_flags; };
        sa.sa_handler = interrupt_handler;
        sigemptyset(&sa.sa_mask); // int sigemptyset(sigset_t *set); инициализирует набор сигналов (sigset_t) пустым значением, исключая из него абсолютно все сигналы. Вызов этой функции или sigfillset() обязателен перед любым дальнейшим использованием переменной типа sigset_t
        sa.sa_flags = 0;
        // int sigaction(int signum, const struct sigaction *act, struct sigaction *oldact); act (указатель на новую конфигурацию). Если этот параметр не равен NULL, система устанавливает новое действие для сигнала из переданной структуры. oldact (указатель на старую конфигурацию). Если параметр не равен NULL, сюда сохраняются предыдущие настройки обработчика для последующего восстановления.
        sigaction(SIGINT, &sa, nullptr); // системный вызов POSIX в языке C, предназначенный для безопасной и гибкой настройки реакции процесса на получение конкретного сигнала
    #endif
    }
    void update_cwd_display() {
        std::lock_guard<std::mutex> lk(cwd_mutex); // блокирование изменения cwd_display
        cwd_display = state.cwd;
    }
    void start_bg_thread(const std::string& message) {
        std::lock_guard<std::mutex> lk(threads_mutex);
        //.emplace_back() аналог push_back() но без создания объекта, а сразу передача аргументов конструктора в вектор
        bg_threads.emplace_back([this, message]() { // захват этого же метода start_bg_thread в лямбда-функции через this для работы с тредом и копия message для добавления
            for (int i = 1; i <= 5; ++i) {
                append_line("bg thread [" + std::to_string(i) + "/5]: " + message);
                std::this_thread::sleep_for(std::chrono::milliseconds(400));
            }
            append_line("bg thread finished");
        });
    }
    struct ConfigMethod {
        const char* name;
        std::function<std::string(Config&)> call; // std::function хранит вызываемый объект (функцию) с сигнатурой std::string(Config&)
    };
    static std::vector<ConfigMethod> build_config_method_table() { // TODO: реализовать самочитаемый бинарник (бинарник будет читать информацию о методах Config из файла исходников, ложить эту информацию в бинарник и потом вызывать функцию напрямую из Config не имея ручнозаполненной таблицы и не имея исходников рядом
        std::vector<ConfigMethod> table;
        std::ifstream file(__FILE__);
        std::vector<std::string> found_methods;
        if (file.is_open()) {
            std::string line;
            bool in_config = false;
            bool in_public = false;
            while (std::getline(file, line)) {
                if (line.find("class Config") != std::string::npos) in_config = true;
                if (in_config) {
                    if (line.find("public:") != std::string::npos) in_public = true;
                    else if (line.find("private:") != std::string::npos) in_public = false;
                    
                    if (in_public) {
                        size_t p1 = line.find("()");
                        if (p1 != std::string::npos) {
                            size_t p2 = line.find_last_of(" \t", p1);
                            if (p2 != std::string::npos) {
                                size_t p3 = line.find_last_of(" \t*", p2 - 1);
                                std::string name = line.substr(p3 + 1, p2 - p3 - 1);
                                if (name == "getpid" || name == "getuid" || name == "getgid" || name == "getppid" || 
                                    name == "getCPUarchitecture" || name == "getMonitorResolution" || 
                                    name == "getcurrentRAMb" || name == "getcurrentRAMMb" || 
                                    name == "getTotalRAMb" || name == "getTotalRAMMb" || 
                                    name == "getOSLanguage" || name == "isProcessElevated" || 
                                    name == "hasInternetConnection" || name == "getCurrentDirectory" || 
                                    name == "get_cpu_cycles" || name == "get_monotonic_time_ns" || 
                                    name == "save_path") {
                                    found_methods.push_back(name);
                                }
                            }
                        }
                    }
                }
            }
        }
        
        auto add = [&](const char* name, std::function<std::string(Config&)> fn) {
            if (found_methods.empty() || std::find(found_methods.begin(), found_methods.end(), name) != found_methods.end()) {
                table.push_back({name, fn});
            }
        };
        
        //пуши в таблицу пар строка: лямбда-функция, где функция в качестве аргумента принимает ссылку на конфиг, а возвращает строку
        add("getpid", [](Config& c) -> std::string { return std::to_string(c.getpid()); });
        add("getuid", [](Config& c) -> std::string { return std::to_string(c.getuid()); });
        add("getgid", [](Config& c) -> std::string { return std::to_string(c.getgid()); });
        add("getppid", [](Config& c) -> std::string { return std::to_string(c.getppid()); });
        add("getCPUarchitecture", [](Config& c) -> std::string { return c.getCPUarchitecture(); });
        add("getMonitorResolution", [](Config& c) -> std::string {
            Config::Resolution r = c.getMonitorResolution();
            return std::to_string(r.width) + " " + std::to_string(r.height);
        });
        add("getcurrentRAMb", [](Config& c) -> std::string { return std::to_string(c.getcurrentRAMb()); });
        add("getcurrentRAMMb", [](Config& c) -> std::string { return std::to_string(c.getcurrentRAMMb()); });
        add("getTotalRAMb", [](Config& c) -> std::string { return std::to_string(c.getTotalRAMb()); });
        add("getTotalRAMMb", [](Config& c) -> std::string { return std::to_string(c.getTotalRAMMb()); });
        add("getOSLanguage", [](Config& c) -> std::string { return c.getOSLanguage(); });
        add("isProcessElevated", [](Config& c) -> std::string { return c.isProcessElevated() ? "true" : "false"; });
        add("hasInternetConnection", [](Config& c) -> std::string { return c.hasInternetConnection() ? "true" : "false"; });
        add("getCurrentDirectory", [](Config& c) -> std::string { return c.getCurrentDirectory(); });
        add("get_cpu_cycles", [](Config& c) -> std::string { return std::to_string(c.get_cpu_cycles()); });
        add("get_monotonic_time_ns", [](Config& c) -> std::string { return std::to_string(c.get_monotonic_time_ns()); });
        add("save_path", [](Config& c) -> std::string { return c.save_path(); });
        
        return table;
    }
    static const std::vector<ConfigMethod>& config_method_table() {
        static const std::vector<ConfigMethod> table = build_config_method_table(); // статический local таблицы инициализируется один раз для всех потоков
        return table;
    }
    std::atomic<bool> visible{false}; // atomic потому что visible читается в главном потоке и меняется из worker/builtin без общего мьютекса, а значит, что нужна защита операций смены bool при взаимодействии между потоками.
    std::atomic<bool> scroll_request{false};
    std::atomic<bool> request_quit{false};
    std::string input;
    size_t cursor = 0; // позиция каретки в байтах input
    std::vector<std::string> lines;
    std::mutex lines_mutex; // защищает lines от гонки renderer/worker
    std::mutex state_mutex; // защищает state, current_line и config-вызовы от гонки worker/главного потока
    DebugShell::ShellState state;
    Config* config = nullptr; // конфиг передаётся главным потоком
    ResourceManager* resources = nullptr;
    std::vector<std::string> history;
    size_t history_index = 0;
    std::vector<std::string> dir_matches;
    size_t dir_match_index = 0;
    std::string dir_match_prefix = "";
    std::unordered_map<std::string, std::string> aliases;
    struct Trap { int signal; std::string command; };
    std::vector<Trap> traps;
    std::mutex queue_mutex; // защищает queue и running
    // std::condition_variable - позволяет засыпать некоторому потоку в мьютексе, пока другой поток не разбудит его, сообщив об изменении данных, пример:
/*
std::queue<int> data_queue;
std::mutex mtx;
std::condition_variable cv;
bool finished = false;
void producer() {
    for (int i = 0; i < 5; ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        {
            std::lock_guard<std::mutex> lock(mtx); // захват мьютекса
            data_queue.push(i);
            std::cout << std::format("Produced: {}", i);
        } // освобождение мьютекса
        cv.notify_one() // сообщение о получении данных другой функции
    }
    {
        std::lock_guard<std::mutex> lock(mtx);
        finished = true;
    }
    cv.notify_one(); // завершение работы
}
void consumer() {
    while (true) {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, []{ return !data_queue.empty() || finished; }); // ожидание пока очередь не пуста или работа закончена, лямбда вызывается каждый раз при пробуждении
        if (finished && data_queue.empty()) break;
        int val = data_queue.front();
        data_queue.pop();
        std::cout << std::format("Consumed: {}", val);
    }
}
int main() {
    std::thread t_prod(producer), t_cons(consumer);
    t_prod.join();
    t_cons.join();
}
*/
    std::condition_variable queue_cv; // queue_cv будит worker, когда в queue появляется команда
    // std::deque - аналог std::vector, отличие которого в том, что является массивом указателей, что позволяет динамический рост (O(1)) при пушах вперёд и назад структуры
    std::deque<std::string> queue; // очередь команд
    bool running = false;
    std::thread worker;
    ImVec2 window_pos{0.0f, 0.0f};
    ImVec2 window_size{0.0f, 0.0f}; // TODO: заменить на динамичные размеры в зависимости от размеров окна
    std::string current_line;
    void enqueue(const std::string& cmd) {
        std::lock_guard<std::mutex> lk(queue_mutex);
        if (!running) return;
        queue.push_back(cmd);
        queue_cv.notify_one(); // notify_one будит один ожидающий поток
    }
    void worker_loop() {
        while (true) {
            std::string cmd;
            {
                std::unique_lock<std::mutex> locker(queue_mutex); // unique_lock нужен, потому что condition_variable::wait не принимает lock_guard
                queue_cv.wait(locker, [this]() { return !running || !queue.empty(); }); // wait с предикатом сам проверяет условие и отпускает мьютекс во сне
                if (!running && queue.empty()) break;
                cmd = queue.front();
                queue.pop_front();
            }
            execute_command(cmd); // execute_command вызывается без queue_mutex, чтобы не блокировать enqueue надолго
        }
    }
    void push_line(const std::string& line) {
        std::lock_guard<std::mutex> lk(lines_mutex);
        lines.push_back(line);
        if (lines.size() > 5000) lines.erase(lines.begin(), lines.begin() + 1000); // удаление старых строк, чтобы консоль не росла бесконечно
        scroll_request = true;
    }
    void append_line(const std::string& text) { // обработка строк при Windows-печати
        std::string cur;
        for (char c : text) { // == для каждого символа в строке
            if (c == '\n') {
                if (!cur.empty() && cur.back() == '\r') cur.pop_back(); // CR перед LF убирается, чтобы Windows-переводы не оставляли лишние символы
                push_line(cur);
                cur.clear();
            } else cur.push_back(c);
        }
        if (!cur.empty()) {
            if (cur.back() == '\r') cur.pop_back();
            push_line(cur);
        }
    }
    void init_job_control() {
    #if !defined(_WIN32) && !defined(PLATFORM_WEB)
        install_interrupt_handler();
        if (isatty(STDIN_FILENO)) { // isatty проверяет, что stdin привязан к терминалу; без терминала job control не нужен
            setpgid(0, 0); // setpgid(0,0) делает текущий процесс лидером новой группы процессов
            tcsetpgrp(STDIN_FILENO, getpgrp()); // tcsetpgrp назначает группу владельцем терминала, чтобы Ctrl+C уходил дочерним процессам
            std::signal(SIGQUIT, SIG_IGN);
            std::signal(SIGTSTP, SIG_IGN);
            std::signal(SIGTTIN, SIG_IGN);
            std::signal(SIGTTOU, SIG_IGN);
        }
    #endif
    }
    std::string resolve_path(const std::string& p) { // построение абсолютного пути для строки
        std::filesystem::path path(p);
        std::error_code ec;
        if (path.is_absolute()) return path.lexically_normal().string();
        std::filesystem::path base(state.cwd);
        if (base.empty()) base = std::filesystem::current_path(ec);
        return (base / path).lexically_normal().string();
    }
    bool read_file(const std::string& path, std::string& data, std::string& err) {
        // std::ifstream - класс создающий поток чтения для входного файла
        std::ifstream file(path, std::ios::binary); // std::ios::binary режим не преобразует переводы строк, что надо
        if (!file.is_open()) {
            err = DebugShell::rawname + ": " + path + ": " + std::strerror(errno); // strerror превращает errno в текст ошибки C
            return false;
        }
        // std::ostringstream - класс потока вывода в строку с сохранением в буфере
        std::ostringstream ss;
        ss << file.rdbuf(); // std::ifstream.rdbuf() даёт чтение к буферу потока файла, << копирует всё содержимое
        data = ss.str(); // std::ostringstream.str() даёт строку из буфера класса
        return true;
    }
    bool is_builtin(const std::string& name) { return name == "cd" || name == "pwd" || name == "cwd" || name == "echo" || name == "help" || name == "exit" || name == "jobs" || name == "fg" || name == "bg" || name == "kill" || name == "wait" || name == "thread" || name == "clear" || name == "close" || name == "quit" || name == "restart" || name == "reload" || name == "exec" || name == "eval" || name == "pushd" || name == "popd" || name == "dirs" || name == "trap" || name == "export" || name == "unset" || name == "alias" || name == "unalias" || name == "source" || name == "."; }
    void record_job(const std::string& cmdline, int status) {
        int id = state.next_job_id++;
        DebugShell::Job job;
        job.id = id;
        job.cmdline = cmdline;
        job.pid = 0;
        job.running = false;
        job.stopped = false;
        job.status = status;
        state.jobs.push_back(job);
        if (state.current_job_id) state.previous_job_id = state.current_job_id; // previous_job_id это %- , current_job_id это %+
        state.current_job_id = id;
        append_line("[" + std::to_string(id) + "] " + std::to_string(id));
    }
    bool try_config_call(const std::string& line) {
        std::string t = DebugShell::trim_copy(line);
        if (t.rfind("config.", 0) != 0) return false; // rfind(prefix, 0) == 0 проверяет, что строка начинается с prefix
        if (t.size() < 8) return false;
        if (t.compare(t.size() - 2, 2, "()") != 0) return false; // compare(pos, len, str) проверяет последние два символа
        std::string method = t.substr(7, t.size() - 9);
        if (method.empty()) return false;
        if (!config) {
            append_line(DebugShell::rawname + ": config: no config");
            state.last_status = 1;
            return true;
        }
        for (const ConfigMethod& entry : config_method_table()) {
            if (method == entry.name) {
                std::string result = entry.call(*config);
                append_line(result);
                state.last_status = 0;
                return true;
            }
        }
        append_line(DebugShell::rawname + ": config: unknown method: " + method);
        state.last_status = DebugShell::SIG::COMMAND_NOT_FOUND;
        return true;
    }
    void execute_command(const std::string& cmd) {
        std::lock_guard<std::mutex> lk(state_mutex); // state_mutex сериализует изменение state.cwd, jobs и last_status
        current_line = DebugShell::trim_copy(cmd);
        if (current_line.empty()) return;
        if (try_config_call(current_line)) return; // конфиги не часть лексера
        
        std::string expanded = current_line;
        size_t first_space = current_line.find_first_of(" \t");
        std::string first_word = (first_space == std::string::npos) ? current_line : current_line.substr(0, first_space);
        auto alias_it = aliases.find(first_word);
        if (alias_it != aliases.end()) {
            expanded = alias_it->second;
            if (first_space != std::string::npos) expanded += current_line.substr(first_space);
        }
        
        std::vector<DebugShell::Token> tokens;
        std::string err;
        if (!DebugShell::lex(expanded, tokens, err)) { // если разбить лексером не удалось, то прекращение обработки
            append_line(DebugShell::rawname + ": " + err);
            state.last_status = 2;
            return;
        }
        DebugShell::Parser parser(std::move(tokens));
        DebugShell::NodePtr ast = parser.parse(); // создание синтаксического дерева
        if (!parser.error.empty()) {
            append_line(DebugShell::rawname + ": " + parser.error);
            state.last_status = 2;
            return;
        }
        std::string out;
        std::string serr;
        int st = exec_node(ast, "", out, serr); // передача дерева токенов и строк для интерпретации
        if (!out.empty()) append_line(out);
        if (!serr.empty()) append_line(serr);
        state.last_status = st;
        update_cwd_display();
    }
    int exec_node(const DebugShell::NodePtr& node, const std::string& in, std::string& out, std::string& err) {
        out.clear();
        err.clear();
        if (!node) return 0;
        switch (node->kind) { // размещение по виду AST узла
            case DebugShell::Node::List: return exec_list(node, in, out, err);
            case DebugShell::Node::AndOr: return exec_and_or(node, in, out, err);
            case DebugShell::Node::Pipeline: return exec_pipeline(node, in, out, err);
            case DebugShell::Node::Simple: return exec_simple(node, in, out, err);
            case DebugShell::Node::Subshell: return exec_subshell(node, in, out, err);
        }
        return 0;
    }
    int exec_list(const DebugShell::NodePtr& node, const std::string& in, std::string& out, std::string& err) {
        int status = 0;
        std::string all_out;
        std::string all_err;
        for (size_t i = 0; i < node->children.size(); ++i) {
            std::string cout, cerr;
            int st = exec_node(node->children[i], in, cout, cerr);
            all_out += cout;
            all_err += cerr;
            status = st;
            if (i < node->ops.size() && node->ops[i] == "&") record_job(current_line, st); // ops[i] относится к children[i]; запись в jobs происходит после синхронного выполнения, т.е. это учёт job
        }
        out = all_out;
        err = all_err;
        return status;
    }
    int exec_and_or(const DebugShell::NodePtr& node, const std::string& in, std::string& out, std::string& err) {
        if (node->children.empty()) return 0;
        std::string all_out;
        std::string all_err;
        std::string cout;
        std::string cerr;
        int status = exec_node(node->children[0], in, cout, cerr);
        all_out += cout;
        all_err += cerr;
        for (size_t i = 1; i < node->children.size(); ++i) {
            std::string op = (i - 1 < node->ops.size()) ? node->ops[i - 1] : "&&"; // ops[i-1] стоит перед children[i]
            if (op == "&&" && status != 0) break; // && выполняет правую часть только при успехе левой
            if (op == "||" && status == 0) break; // || выполняет правую часть только при ошибке левой
            status = exec_node(node->children[i], in, cout, cerr);
            all_out += cout;
            all_err += cerr;
        }
        out = all_out;
        err = all_err;
        return status;
    }
    int exec_pipeline(const DebugShell::NodePtr& node, const std::string& in, std::string& out, std::string& err) {
        if (node->children.empty()) return 0;
        DebugShell::ShellState saved = state; // saved нужен, чтобы стадии конвейера не меняли cwd/jobs глобально
        std::string cur_in = in;
        std::string all_err;
        std::string stage_out;
        std::string stage_err;
        int status = 0;
        for (size_t i = 0; i < node->children.size(); ++i) {
            status = exec_node(node->children[i], cur_in, stage_out, stage_err);
            all_err += stage_err;
            if (i + 1 < node->children.size()) cur_in = stage_out; // stdout предыдущей стадии становится stdin следующей
            else out = stage_out;
        }
        err = all_err;
        state = saved;
        return status;
    }
    int exec_simple(const DebugShell::NodePtr& node, const std::string& in, std::string& out, std::string& err) {
        if (node->words.empty()) return 0;
        std::string input = in;
        std::string out_file;
        bool append = false;
        bool has_out = false;
        for (const DebugShell::Redirect& red : node->redirects) { // редиректы применяются до запуска команды
            if (red.file.empty()) {
                err = DebugShell::rawname + ": missing file name\n";
                return 1;
            }
            std::string path = resolve_path(red.file);
            if (red.op == "<") {
                std::string data;
                std::string rerr;
                if (!read_file(path, data, rerr)) {
                    err = rerr + "\n";
                    return 1;
                }
                input = data; // < заменяет входной поток команды
            } else {
                out_file = path;
                append = (red.op == ">>");
                has_out = true; // > или >> перенаправляют stdout команды в файл
            }
        }
        std::unique_ptr<std::ofstream> ofs;
        if (has_out) {
            std::ios::openmode mode = std::ios::out | std::ios::binary;
            mode |= append ? std::ios::app : std::ios::trunc; // trunc затирает файл, app дописывает в конец
            ofs = std::make_unique<std::ofstream>(out_file, mode);
            if (!ofs->is_open()) {
                err = DebugShell::rawname + ": " + out_file + ": " + std::strerror(errno) + "\n";
                return 1;
            }
        }
        std::string cout;
        std::string cerr;
        int st = 0;
        if (is_builtin(node->words[0])) st = run_builtin(node->words, input, cout, cerr);
        else st = run_external(node->words, input, cout, cerr);
        if (has_out) {
            ofs->write(cout.data(), static_cast<std::streamsize>(cout.size()));
            if (!ofs->good()) {
                err += DebugShell::rawname + ": " + out_file + ": write failed\n";
                st = 1;
            }
        } else out = cout;
        err += cerr;
        return st;
    }
    int exec_subshell(const DebugShell::NodePtr& node, const std::string& in, std::string& out, std::string& err) {
        std::string input = in;
        std::string out_file;
        bool append = false;
        bool has_out = false;
        for (const DebugShell::Redirect& red : node->redirects) {
            if (red.file.empty()) {
                err = DebugShell::rawname + ": missing file name\n";
                return 1;
            }
            std::string path = resolve_path(red.file);
            if (red.op == "<") {
                std::string data;
                std::string rerr;
                if (!read_file(path, data, rerr)) {
                    err = rerr + "\n";
                    return 1;
                }
                input = data;
            } else {
                out_file = path;
                append = (red.op == ">>");
                has_out = true;
            }
        }
        std::unique_ptr<std::ofstream> ofs;
        if (has_out) {
            std::ios::openmode mode = std::ios::out | std::ios::binary;
            mode |= append ? std::ios::app : std::ios::trunc;
            ofs = std::make_unique<std::ofstream>(out_file, mode);
            if (!ofs->is_open()) {
                err = DebugShell::rawname + ": " + out_file + ": " + std::strerror(errno) + "\n";
                return 1;
            }
        }
        DebugShell::ShellState saved = state; // subshell изолирует изменение state.cwd и jobs
        ++state.subshell_depth;
        std::string cout;
        std::string cerr;
        int st = exec_node(node->children.empty() ? nullptr : node->children[0], input, cout, cerr);
        state = saved;
        if (has_out) {
            ofs->write(cout.data(), static_cast<std::streamsize>(cout.size()));
            if (!ofs->good()) {
                err = DebugShell::rawname + ": " + out_file + ": write failed\n";
                st = 1;
            }
        } else out = cout;
        err += cerr;
        return st;
    }
    int run_builtin(const std::vector<std::string>& words, const std::string& in, std::string& out, std::string& err) {
        out.clear();
        err.clear();
        const std::string& name = words[0];
        if (name == "cd") {
            if (words.size() > 2) {
                err = DebugShell::rawname + ": cd: too many arguments\n";
                return 1;
            }
            std::string target;
            if (words.size() == 2) target = words[1];
            else {
                const char* home = std::getenv("HOME"); // HOME домашняя директория POSIX; на Windows fallback USERPROFILE
            #ifdef _WIN32
                if (!home || !home[0]) home = std::getenv("USERPROFILE");
            #endif
                if (!home || !home[0]) {
                    err = DebugShell::rawname + ": cd: HOME not set\n";
                    return 1;
                }
                target = home;
            }
            if (target.empty()) {
                err = DebugShell::rawname + ": cd: empty path\n";
                return 1;
            }
            std::string path = resolve_path(target);
            std::error_code ec;
            auto st = std::filesystem::status(path, ec); // std::filesystem::status проверяет тип файла без исключения, ec ловит ошибку
            if (ec || !std::filesystem::is_directory(st)) {
                err = DebugShell::rawname + ": cd: " + path + ": " + (ec ? ec.message() : std::string("not a directory")) + "\n";
                return 1;
            }
            std::error_code ec2;
            std::filesystem::path canon = std::filesystem::weakly_canonical(path, ec2); // std::filesystem::weakly_canonical нормализует путь даже если часть пути ещё не существует
            state.cwd = ec2 ? path : canon.string();
            return 0;
        }
        if (name == "pwd" || name == "cwd") {
            out = state.cwd + "\n";
            return 0;
        }
        if (name == "echo") {
            bool nl = true;
            size_t start = 1;
            if (words.size() > 1 && words[1] == "-n") {
                nl = false;
                start = 2;
            }
            for (size_t i = start; i < words.size(); ++i) {
                if (i > start) out.push_back(' ');
                out += words[i];
            }
            if (nl) out.push_back('\n');
            return 0;
        }
        if (name == "help") {
            out = "cd [dir]\npwd\ncwd\nclear\necho [-n] [args]\nhelp\nexit [code]\nclose [code]\njobs\nfg [%n]\nbg [%n]\nkill [-s SIG | -SIG] target...\nwait [pid|%n]\nquit\nrestart\nreload\nexec command\neval command\npushd [dir]\npopd\ndirs\ntrap command signal\nexport name=value\nunset name\nalias name=value\nunalias name\nsource file\n";
            return 0;
        }
        if (name == "clear") {
            std::lock_guard<std::mutex> lk(lines_mutex);
            std::string kept = DebugShell::rawname + " > clear";
            lines.clear();
            lines.push_back(kept); // написание в lines напрямую, потому что append_line внутри захваченного lines_mutex умер бы от повторного захвата
            return 0;
        }
        if (name == "exit" || name == "close") {
            if (state.subshell_depth > 0) return 0; // exit внутри subshell не закрывает консоль, а только возвращает управление внешнему уровню
            visible = false;
            return 0;
        }
        if (name == "quit") {
            if (state.subshell_depth > 0) return 0;
            request_quit = true;
            visible = false;
            return 0;
        }
        if (name == "restart" || name == "reload") { // TODO: добавить горячую перезагрузку
            if (state.subshell_depth > 0) return 0;
            out = "reloading not implemented yet\n";
            return 0;
        }
        if (name == "jobs") {
            if (state.jobs.empty()) {
                out = "no jobs\n";
                return 0;
            }
            for (const DebugShell::Job& job : state.jobs) {
                std::string marker = " ";
                if (job.id == state.current_job_id) marker = "+";
                else if (job.id == state.previous_job_id) marker = "-";
                std::string status = job.running ? "Running" : (job.stopped ? "Stopped" : "Done");
                out += "[" + std::to_string(job.id) + "]" + marker + "  " + status + "                 " + job.cmdline + "\n";
            }
            return 0;
        }
        if (name == "fg" || name == "bg") {
            if (state.jobs.empty()) {
                err = DebugShell::rawname + ": " + name + ": no such job\n";
                return 1;
            }
            int id = state.current_job_id;
            if (words.size() > 1) {
                std::string spec = words[1];
                if (spec == "%+") id = state.current_job_id; // %+ текущий job
                else if (spec == "%-") id = state.previous_job_id; // %- предыдущий job
                else if (!spec.empty() && spec[0] == '%') id = static_cast<int>(std::strtol(spec.c_str() + 1, nullptr, 10)); // %N job по id
                else id = static_cast<int>(std::strtol(spec.c_str(), nullptr, 10));
            }
            DebugShell::Job* job = nullptr;
            for (DebugShell::Job& j : state.jobs) if (j.id == id) { job = &j; break; }
            if (!job) {
                err = DebugShell::rawname + ": " + name + ": no such job: %" + std::to_string(id) + "\n";
                return 1;
            }
            out = job->cmdline + "\n";
            if (state.previous_job_id != state.current_job_id) state.previous_job_id = state.current_job_id;
            state.current_job_id = job->id;
            return job->status;
        }
        if (name == "kill") {
            int sig = DebugShell::SIG::TERM; // сигнал завершения
            size_t i = 1;
            if (i < words.size() && words[i] == "-s") {
                ++i;
                if (i >= words.size()) {
                    err = DebugShell::rawname + ": kill: signal expected\n";
                    return 1;
                }
                sig = parse_signal(words[i], err);
                if (sig <= 0) return 1;
                ++i;
            } else if (i < words.size() && !words[i].empty() && words[i][0] == '-' && words[i] != "-") {
                sig = parse_signal(words[i].substr(1), err); // форма -SIG без -s
                if (sig <= 0) return 1;
                ++i;
            }
            if (i >= words.size()) {
                err = DebugShell::rawname + ": kill: usage: kill [-s sigspec | -sigspec] pid | jobspec ...\n";
                return 1;
            }
            int status = 0;
            for (; i < words.size(); ++i) {
                int pid = 0;
                const std::string& target = words[i];
                if (!target.empty() && target[0] == '%') { // %N, %+ или %- означают job, а не pid
                    int id = 0;
                    if (target == "%+") id = state.current_job_id;
                    else if (target == "%-") id = state.previous_job_id;
                    else id = static_cast<int>(std::strtol(target.c_str() + 1, nullptr, 10));
                    bool found = false;
                    for (const DebugShell::Job& job : state.jobs) if (job.id == id) { pid = job.pid; found = true; break; }
                    if (!found || pid <= 0) {
                        err += DebugShell::rawname + ": kill: no such job: " + target + "\n";
                        status = 1;
                        continue;
                    }
                } else {
                    pid = static_cast<int>(std::strtol(target.c_str(), nullptr, 10));
                    if (pid <= 0) {
                        err += DebugShell::rawname + ": kill: invalid pid: " + target + "\n";
                        status = 1;
                        continue;
                    }
                }
                if (!send_signal(pid, sig, err)) status = 1;
            }
            return status;
        }
        if (name == "wait") {
            if (words.size() == 1) {
                for (DebugShell::Job& job : state.jobs) job.running = false;
                return 0;
            }
            const std::string& spec = words[1];
            if (!spec.empty() && spec[0] == '%') {
                int id = 0;
                if (spec == "%+") id = state.current_job_id;
                else if (spec == "%-") id = state.previous_job_id;
                else id = static_cast<int>(std::strtol(spec.c_str() + 1, nullptr, 10));
                for (const DebugShell::Job& job : state.jobs) if (job.id == id) return job.status;
                err = DebugShell::rawname + ": wait: no such job: " + spec + "\n";
                return 1;
            }
            int pid = static_cast<int>(std::strtol(spec.c_str(), nullptr, 10));
            for (const DebugShell::Job& job : state.jobs) if (job.pid == pid) return job.status;
            return 0;
        }
        if (name == "thread") {
            std::string message;
            for (size_t i = 1; i < words.size(); ++i) {
                if (i > 1) message.push_back(' ');
                message += words[i];
            }
            if (message.empty()) message = "hello";
            start_bg_thread(message);
            out = "thread started\n";
            return 0;
        }
        if (name == "exec") {
            if (words.size() < 2) {
                err = DebugShell::rawname + ": exec: command expected\n";
                return 1;
            }
            // exec заменяет текущий процесс, поэтому после выполнения команды выходим
            std::vector<std::string> cmd(words.begin() + 1, words.end());
            std::string exec_out, exec_err;
            int st = run_external(cmd, in, exec_out, exec_err);
            out = exec_out;
            err = exec_err;
            if (st == 0) {
                request_quit = true;
                visible = false;
            }
            return st;
        }
        if (name == "eval") {
            if (words.size() < 2) {
                err = DebugShell::rawname + ": eval: command expected\n";
                return 1;
            }
            std::string cmd = "";
            for (size_t i = 1; i < words.size(); ++i) {
                if (i > 1) cmd += " ";
                cmd += words[i];
            }
            if (cmd.empty()) return 0;
            // Рекурсивное выполнение команды с ограничением глубины
            if (state.subshell_depth > 100) {
                err = DebugShell::rawname + ": eval: recursion too deep\n";
                return 1;
            }
            ++state.subshell_depth;
            execute_command(cmd);
            --state.subshell_depth;
            return state.last_status;
        }
        if (name == "pushd") {
            if (words.size() > 2) {
                err = DebugShell::rawname + ": pushd: too many arguments\n";
                return 1;
            }
            std::string old_cwd = state.cwd;
            std::string target = (words.size() == 2) ? words[1] : ".";
            
            // Выполняем cd
            std::string path = resolve_path(target);
            std::error_code ec;
            auto st = std::filesystem::status(path, ec);
            if (ec || !std::filesystem::is_directory(st)) {
                err = DebugShell::rawname + ": pushd: " + path + ": " + (ec ? ec.message() : std::string("not a directory")) + "\n";
                return 1;
            }
            std::error_code ec2;
            std::filesystem::path canon = std::filesystem::weakly_canonical(path, ec2);
            state.dir_stack.push_back(old_cwd);
            state.cwd = ec2 ? path : canon.string();
            out = state.cwd + "\n";
            return 0;
        }
        if (name == "popd") {
            if (state.dir_stack.empty()) {
                err = DebugShell::rawname + ": popd: directory stack empty\n";
                return 1;
            }
            state.cwd = state.dir_stack.back();
            state.dir_stack.pop_back();
            out = state.cwd + "\n";
            return 0;
        }
        if (name == "dirs") {
            if (state.dir_stack.empty()) {
                out = state.cwd + "\n";
            } else {
                for (int i = static_cast<int>(state.dir_stack.size()) - 1; i >= 0; --i) {
                    out += state.dir_stack[i] + "\n";
                }
                out += state.cwd + "\n";
            }
            return 0;
        }
        if (name == "trap") {
            if (words.size() < 3) {
                err = DebugShell::rawname + ": trap: usage: trap command signal\n";
                return 1;
            }
            std::string cmd = words[1];
            std::string signame = words[2];
            std::string trap_err;
            int sig = parse_signal(signame, trap_err);
            if (sig <= 0) {
                err = DebugShell::rawname + ": trap: " + trap_err;
                return 1;
            }
            // Проверяем, существует ли уже ловушка для этого сигнала
            for (auto& t : traps) {
                if (t.signal == sig) {
                    t.command = cmd;
                    return 0;
                }
            }
            traps.push_back({sig, cmd});
            return 0;
        }
        if (name == "export") {
            if (words.size() < 2) {
                err = DebugShell::rawname + ": export: usage: export name=value\n";
                return 1;
            }
            for (size_t i = 1; i < words.size(); ++i) {
                const std::string& arg = words[i];
                size_t eq_pos = arg.find('=');
                if (eq_pos == std::string::npos) {
                    err = DebugShell::rawname + ": export: " + arg + ": not a valid assignment\n";
                    return 1;
                }
                std::string name = arg.substr(0, eq_pos);
                std::string value = arg.substr(eq_pos + 1);
            #ifdef _WIN32
                // int _putenv_s(const char *name, const char *value); - устанавливает переменную окружения в Windows, возвращает 0 при успехе (stdlib.h)
                if (_putenv_s(name.c_str(), value.c_str()) != 0) {
                    err = DebugShell::rawname + ": export: failed to set " + name + "\n";
                    return 1;
                }
            #else
                // int setenv(const char *name, const char *value, int overwrite); - устанавливает переменную окружения, возвращает 0 при успехе или -1 при ошибке (stdlib.h)
                if (setenv(name.c_str(), value.c_str(), 1) != 0) {
                    err = DebugShell::rawname + ": export: failed to set " + name + "\n";
                    return 1;
                }
            #endif
            }
            return 0;
        }
        if (name == "unset") {
            if (words.size() < 2) {
                err = DebugShell::rawname + ": unset: usage: unset name\n";
                return 1;
            }
            for (size_t i = 1; i < words.size(); ++i) {
            #ifdef _WIN32
                // int _putenv_s(const char *name, const char *value); - для удаления переменной в Windows можно установить пустое значение
                if (_putenv_s(words[i].c_str(), "") != 0) {
                    err = DebugShell::rawname + ": unset: failed to unset " + words[i] + "\n";
                    return 1;
                }
            #else
                // int unsetenv(const char *name); - удаляет переменную окружения, возвращает 0 при успехе или -1 при ошибке (stdlib.h)
                if (unsetenv(words[i].c_str()) != 0) {
                    err = DebugShell::rawname + ": unset: failed to unset " + words[i] + "\n";
                    return 1;
                }
            #endif
            }
            return 0;
        }
        if (name == "alias") {
            if (words.size() < 2) {
                // Вывести все алиасы
                for (const auto& pair : aliases) {
                    out += "alias " + pair.first + "='" + pair.second + "'\n";
                }
                return 0;
            }
            for (size_t i = 1; i < words.size(); ++i) {
                const std::string& arg = words[i];
                size_t eq_pos = arg.find('=');
                if (eq_pos == std::string::npos) {
                    err = DebugShell::rawname + ": alias: " + arg + ": not a valid assignment\n";
                    return 1;
                }
                std::string name = arg.substr(0, eq_pos);
                std::string value = arg.substr(eq_pos + 1);
                // Убираем кавычки, если есть
                if (value.size() >= 2 && ((value.front() == '\'' && value.back() == '\'') || (value.front() == '"' && value.back() == '"'))) {
                    value = value.substr(1, value.size() - 2);
                }
                aliases[name] = value;
            }
            return 0;
        }
        if (name == "unalias") {
            if (words.size() < 2) {
                err = DebugShell::rawname + ": unalias: usage: unalias name\n";
                return 1;
            }
            for (size_t i = 1; i < words.size(); ++i) {
                aliases.erase(words[i]);
            }
            return 0;
        }
        if (name == "source" || name == ".") {
            if (words.size() < 2) {
                err = DebugShell::rawname + ": " + name + ": usage: " + name + " file\n";
                return 1;
            }
            std::string path = resolve_path(words[1]);
            std::string content, rerr;
            if (!read_file(path, content, rerr)) {
                err = rerr + "\n";
                return 1;
            }
            if (state.subshell_depth > 100) {
                err = DebugShell::rawname + ": " + name + ": recursion too deep\n";
                return 1;
            }
            ++state.subshell_depth;
            std::istringstream stream(content);
            std::string line;
            while (std::getline(stream, line)) {
                std::string trimmed = DebugShell::trim_copy(line);
                if (trimmed.empty() || trimmed[0] == '#') continue;
                execute_command(trimmed);
            }
            --state.subshell_depth;
            return state.last_status;
        }
        err = DebugShell::rawname + ": " + name + ": builtin not implemented\n";
        return DebugShell::SIG::COMMAND_NOT_FOUND;
    }
    int parse_signal(const std::string& value, std::string& err) {
        if (value.empty()) {
            err = DebugShell::rawname + ": kill: empty signal\n";
            return -1;
        }
        bool numeric = true;
        for (char c : value) if (!std::isdigit(static_cast<unsigned char>(c))) { // int isdigit(int ch) - ch это символ для классификации, нужно его конвертировать в unsigned char
            numeric = false;
            break;
        }
        if (numeric) return static_cast<int>(std::strtol(value.c_str(), nullptr, 10)); // long strtol(const char* str, char** str_end, int base) - интерпретирует целочисленное значение в байтовой строке, на которую указывает str, где base система счисления, str_end указатель на указатель, куда сохраняется адрес символа после последнего разобранного символа
        std::string u = value;
        for (char& c : u) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c))); // int toupper(int ch) - ch это символ для увеличения, нужно его конвертировать в unsigned char
        if (u.rfind("SIG", 0) == 0) u = u.substr(3); // взятие последних трёх символов, если найден сигнал, т.е. разрешены формы INT, SIGINT и sigint
        if (u == "HUP") return DebugShell::SIG::HUP;
        if (u == "INT") return DebugShell::SIG::INT;
        if (u == "QUIT") return DebugShell::SIG::QUIT;
        if (u == "KILL") return DebugShell::SIG::KILL;
        if (u == "TERM") return DebugShell::SIG::TERM;
        if (u == "CONT") return DebugShell::SIG::CONT;
        if (u == "STOP") return DebugShell::SIG::STOP;
        if (u == "TSTP") return DebugShell::SIG::TSTP;
        err = DebugShell::rawname + ": kill: unknown signal: " + value + "\n";
        return -1;
    }
    bool send_signal(int pid, int sig, std::string& err) {
    #ifdef _WIN32
        HANDLE h = OpenProcess(PROCESS_TERMINATE, FALSE, static_cast<DWORD>(pid)); // OpenProcess открывает существующий процесс по pid с нужными правами
        // DWORD WINAPI GetLastError(void) - возвращает код последней ошибки вызывающего потока
        if (!h) {
            err += DebugShell::rawname + ": kill: " + std::to_string(pid) + ": " + DebugShell::win_error_message(GetLastError()) + "\n";
            return false;
        }
        // BOOL WINAPI TerminateProcess(_In_ HANDLE hProcess, _In_ UINT uExitCode) - безусловно завершает переданный хендл если у него права PROCESS_TERMINATE. Может упасть.
        BOOL ok = TerminateProcess(h, static_cast<UINT>(DebugShell::SIG::EXIT_BASE + sig)); // на винде нет типичных сигналов => kill ~ TerminateProcess с кодом 128+sig
        DWORD gle = GetLastError();
        CloseHandle(h);
        if (!ok) {
            err += DebugShell::rawname + ": kill: " + std::to_string(pid) + ": " + DebugShell::win_error_message(gle) + "\n";
            return false;
        }
        return true;
    #elif defined(PLATFORM_WEB)
        err += DebugShell::rawname + ": kill: not supported\n";
        return false;
    #else
        if (kill(static_cast<pid_t>(pid), sig) != 0) { // kill(pid, sig) отправляет POSIX сигнал процессу
            err += DebugShell::rawname + ": kill: " + std::to_string(pid) + ": " + std::strerror(errno) + "\n";
            return false;
        }
        return true;
    #endif
    }
    int run_external(const std::vector<std::string>& argv, const std::string& input, std::string& out, std::string& err) {
        out.clear();
        err.clear();
        if (argv.empty() || argv[0].empty()) {
            err = DebugShell::rawname + ": empty command\n";
            return DebugShell::SIG::COMMAND_NOT_FOUND;
        }
    #ifdef _WIN32
        return run_external_windows(argv, input, out, err);
    #elif defined(PLATFORM_WEB)
        err = DebugShell::rawname + ": " + argv[0] + ": external execution is not supported in web\n";
        return DebugShell::SIG::COMMAND_NOT_FOUND;
    #else
        int pipefd[2];
        if (pipe(pipefd) != 0) { // pipe создаёт два дескриптора: pipefd[0] для чтения, pipefd[1] для записи
            err = DebugShell::rawname + ": pipe: " + std::string(std::strerror(errno)) + "\n";
            return 1;
        }
        std::string in_path;
        int in_fd = -1;
        if (!input.empty()) {
            std::error_code ec;
            std::filesystem::path tmpdir = std::filesystem::temp_directory_path(ec);
            if (ec || tmpdir.empty()) tmpdir = "/tmp";
            std::filesystem::path tmpl = tmpdir / (DebugShell::rawname + "_XXXXXX"); // XXXXXX шаблон для mkstemp
            std::string tmpl_s = tmpl.string();
            std::vector<char> buf(tmpl_s.begin(), tmpl_s.end());
            buf.push_back('\0');
            int fd = mkstemp(buf.data()); // mkstemp заменяет XXXXXX на уникальное имя и открывает файл для чтения/записи
            if (fd < 0) {
                close(pipefd[0]);
                close(pipefd[1]);
                err = DebugShell::rawname + ": mkstemp: " + std::string(std::strerror(errno)) + "\n";
                return 1;
            }
            in_path = buf.data();
            const char* ptr = input.data();
            size_t left = input.size();
            while (left) {
                ssize_t w = write(fd, ptr, left); // write возвращает количество записанных байт, поэтому цикл дозаписывает остаток
                if (w < 0) {
                    if (errno == EINTR) continue; // EINTR - целочисленный макрос, обозначающий прерывание сигналом системного вызова в POSIX (errno.h), операцию можно повторить
                    close(fd);
                    unlink(in_path.c_str());
                    close(pipefd[0]);
                    close(pipefd[1]);
                    err = DebugShell::rawname + ": write: " + std::string(std::strerror(errno)) + "\n";
                    return 1;
                }
                ptr += w;
                left -= static_cast<size_t>(w);
            }
            close(fd);
            in_fd = open(in_path.c_str(), O_RDONLY); // отдельный open нужен, чтобы child читал stdin из файла
            if (in_fd < 0) {
                unlink(in_path.c_str());
                close(pipefd[0]);
                close(pipefd[1]);
                err = DebugShell::rawname + ": open: " + std::string(std::strerror(errno)) + "\n";
                return 1;
            }
        }
        pid_t pid = fork(); // fork возвращает 0 в дочернем процессе и pid ребёнка в родительском
        if (pid < 0) {
            if (in_fd >= 0) close(in_fd);
            if (!in_path.empty()) unlink(in_path.c_str());
            close(pipefd[0]);
            close(pipefd[1]);
            err = DebugShell::rawname + ": fork: " + std::string(std::strerror(errno)) + "\n";
            return 1;
        }
        if (pid == 0) {
            if (in_fd >= 0) {
                dup2(in_fd, 0); // dup2 делает in_fd дескриптором 0, то есть stdin
                close(in_fd);
            } else {
                int dev = open("/dev/null", O_RDONLY); // /dev/null даёт пустой stdin, если input не передан
                if (dev >= 0) {
                    dup2(dev, 0);
                    close(dev);
                }
            }
            dup2(pipefd[1], 1); // stdout child идёт в pipe
            dup2(pipefd[1], 2); // stderr child тоже идёт в pipe, чтобы err собирался вместе
            close(pipefd[0]); // child не читает из pipe
            close(pipefd[1]); // после dup2 исходный write дескриптор можно закрыть
            std::signal(SIGINT, SIG_DFL); // SIG_DFL восстанавливает поведение по умолчанию, иначе child унаследовал бы SIG_IGN от init_job_control
            std::signal(SIGQUIT, SIG_DFL);
            std::signal(SIGTSTP, SIG_DFL);
            std::signal(SIGTTIN, SIG_DFL);
            std::signal(SIGTTOU, SIG_DFL);
            std::signal(SIGCHLD, SIG_DFL);
            if (!state.cwd.empty() && chdir(state.cwd.c_str()) != 0) _exit(DebugShell::SIG::PERMISSION_DENIED_OR_INVALID_EXECUTABLE); // chdir меняет рабочий каталог child перед exec
            std::vector<char*> cargv;
            cargv.reserve(argv.size() + 1);
            for (const std::string& a : argv) cargv.push_back(const_cast<char*>(a.c_str())); // execvp требует char**, хотя не модифицирует аргументы
            cargv.push_back(nullptr); // список аргументов завершается nullptr
            execvp(cargv[0], cargv.data()); // execvp ищет программу в PATH и заменяет образ процесса; если функция вернулась, произошла ошибка
            int e = errno;
            std::string msg = DebugShell::rawname + ": " + argv[0] + ": " + (e == ENOENT ? "command not found" : "cannot execute") + "\n";
            ssize_t ignored = write(2, msg.data(), msg.size()); // write в fd 2 пишет ошибку в pipe до выхода child
            (void)ignored;
            _exit(e == ENOENT ? DebugShell::SIG::COMMAND_NOT_FOUND : DebugShell::SIG::PERMISSION_DENIED_OR_INVALID_EXECUTABLE); // _exit не вызывает flush C++ потоков, чтобы не дублировать вывод
        }
        active_child_pid = static_cast<std::sig_atomic_t>(pid); // родитель запомнил пид сразу после форка
        interrupt_state = 0; // сброс счётчика нажатий
        close(pipefd[1]); // родитель закрывает write end, иначе read не получит EOF
        if (in_fd >= 0) close(in_fd);
        if (!in_path.empty()) unlink(in_path.c_str()); // unlink удаляет временный файл входных данных
        char buf[4096];
        while (true) {
            ssize_t r = read(pipefd[0], buf, sizeof(buf));
            if (r > 0) {
                out.append(buf, static_cast<size_t>(r));
                continue;
            }
            if (r == 0) break; // 0 означает EOF, child закрыл stdout
            if (errno == EINTR) continue;
            break;
        }
        close(pipefd[0]);
        int wstatus = 0;
        while (waitpid(pid, &wstatus, 0) < 0 && errno == EINTR) {} // waitpid ждёт завершения child и заполняет wstatus
        active_child_pid = 0; // сброс пида ребёнка чтобы при следующем запуске подпроцесса не убить случайного ребёнка
        interrupt_state = 0;
        if (WIFEXITED(wstatus)) return WEXITSTATUS(wstatus); // WIFEXITED проверяет нормальный выход, WEXITSTATUS достаёт код выхода
        if (WIFSIGNALED(wstatus)) return DebugShell::SIG::EXIT_BASE + WTERMSIG(wstatus); // WIFSIGNALED проверяет смерть от сигнала, WTERMSIG достаёт номер сигнала
        return 1;
#endif
    }
#ifdef _WIN32
    int run_external_windows(const std::vector<std::string>& argv, const std::string& input, std::string& out, std::string& err) {
        out.clear();
        err.clear();
        std::wstring argv0_w = DebugShell::utf8_to_wide(argv[0]);
        std::wstring cwd_w = DebugShell::utf8_to_wide(state.cwd);
        const wchar_t* search_dir = cwd_w.empty() ? nullptr : cwd_w.c_str();
        std::wstring found;
        bool local = false;
        // DWORD SearchPathW(LPCWSTR lpPath, LPCWSTR lpFileName, LPCWSTR lpExtension, DWORD nBufferLength, LPWSTR lpBuffer, LPWSTR* lpFilePart);
        DWORD need = SearchPathW(search_dir, argv0_w.c_str(), nullptr, 0, nullptr, nullptr); // первый вызов с nullptr спрашивает нужный размер
        if (need > 0) {
            found.resize(need);
            DWORD got = SearchPathW(search_dir, argv0_w.c_str(), nullptr, need, &found[0], nullptr);
            if (got > 0 && got <= need) {
                found.resize(got - 1); // got включает завершающий null, поэтому убирается один символ
                local = true;
            } else found.clear();
        }
        std::wstring cmdline;
        if (local) {
            cmdline = DebugShell::quote_win(found.empty() ? argv0_w : found);
            for (size_t i = 1; i < argv.size(); ++i) cmdline += L" " + DebugShell::quote_win(DebugShell::utf8_to_wide(argv[i]));
        } else if (DebugShell::is_unix_utility(argv[0])) {
            std::string wsl_cwd = DebugShell::to_wsl_path(state.cwd);
            cmdline = L"wsl.exe --cd " + DebugShell::quote_win(DebugShell::utf8_to_wide(wsl_cwd)) + L" -- " + DebugShell::quote_win(argv0_w);
            for (size_t i = 1; i < argv.size(); ++i) {
                std::string tr = DebugShell::translate_wsl_arg(argv[i], state.cwd);
                cmdline += L" " + DebugShell::quote_win(DebugShell::utf8_to_wide(tr));
            }
        } else {
            err = DebugShell::rawname + ": " + argv[0] + ": command not found\n";
            return DebugShell::SIG::COMMAND_NOT_FOUND;
        }
        // SECURITY_ATTRIBUTES - структура описывающая права владения
        SECURITY_ATTRIBUTES sa{};
        sa.nLength = sizeof(sa);
        sa.bInheritHandle = TRUE; // bInheritHandle TRUE разрешает наследовать handles дочернему процессу
        sa.lpSecurityDescriptor = nullptr; // указатель на SECURITY_DESCRIPTOR - какие права на чтение/запись/выполнение у процесса; при nullptr - права текущего пользователя
        HANDLE in_read = nullptr, in_write = nullptr, out_read = nullptr, out_write = nullptr;
        std::wstring in_path;
        auto cleanup = [&]() {
            if (out_write) CloseHandle(out_write);
            if (out_read) CloseHandle(out_read);
            if (in_read) CloseHandle(in_read);
            if (in_write) CloseHandle(in_write);
            if (!in_path.empty()) DeleteFileW(in_path.c_str());
        };
        if (!input.empty()) {
            wchar_t tmpdir[MAX_PATH];
            DWORD tn = GetTempPathW(MAX_PATH, tmpdir);
            if (tn == 0) {
                err = DebugShell::rawname + ": GetTempPathW failed\n";
                return 1;
            }
            std::wstring tmp(tmpdir);
            if (!tmp.empty() && tmp.back() != L'\\') tmp.push_back(L'\\');
            in_path = tmp + DebugShell::rawname_wstring + L"_" + std::to_wstring(GetTickCount()) + L"_" + std::to_wstring(reinterpret_cast<uintptr_t>(this)) + L".in"; // GetTickCount и this помогают сделать имя временного файла уникальным
            HANDLE h = CreateFileW(in_path.c_str(), GENERIC_WRITE, FILE_SHARE_READ, &sa, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
            if (h == INVALID_HANDLE_VALUE) {
                err = DebugShell::rawname + ": CreateFileW: " + DebugShell::win_error_message(GetLastError()) + "\n";
                return 1;
            }
            const char* ptr = input.data();
            size_t left = input.size();
            while (left) {
                DWORD chunk = static_cast<DWORD>(left > static_cast<size_t>(0xFFFFFFFF) ? 0xFFFFFFFF : left); // WriteFile принимает DWORD, поэтому большой input пишется чанками
                DWORD written = 0;
                if (!WriteFile(h, ptr, chunk, &written, nullptr) || written == 0) {
                    CloseHandle(h);
                    DeleteFileW(in_path.c_str());
                    err = DebugShell::rawname + ": WriteFile: " + DebugShell::win_error_message(GetLastError()) + "\n";
                    return 1;
                }
                ptr += written;
                left -= written;
            }
            CloseHandle(h);
            in_read = CreateFileW(in_path.c_str(), GENERIC_READ, FILE_SHARE_READ, &sa, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
            if (in_read == INVALID_HANDLE_VALUE) {
                DeleteFileW(in_path.c_str());
                err = DebugShell::rawname + ": CreateFileW: " + DebugShell::win_error_message(GetLastError()) + "\n";
                return 1;
            }
        } else {
            if (!CreatePipe(&in_read, &in_write, &sa, 0)) { // BOOL CreatePipe(PHANDLE hReadPipe, PHANDLE hWritePipe, LPSECURITY_ATTRIBUTES lpPipeAttributes, DWORD nSize); создаёт анонимный pipe
                err = DebugShell::rawname + ": CreatePipe: " + DebugShell::win_error_message(GetLastError()) + "\n";
                return 1;
            }
            CloseHandle(in_write); // родитель закрывает write end stdin, чтобы child не ждал данные от родителя
            in_write = nullptr;
        }
        if (!CreatePipe(&out_read, &out_write, &sa, 0)) {
            cleanup();
            err = DebugShell::rawname + ": CreatePipe: " + DebugShell::win_error_message(GetLastError()) + "\n";
            return 1;
        }
        SetHandleInformation(out_read, HANDLE_FLAG_INHERIT, 0); // read end родителя не должен наследоваться child
        STARTUPINFOW si{};
        si.cb = sizeof(si);
        si.dwFlags = STARTF_USESTDHANDLES; // STARTF_USESTDHANDLES говорит CreateProcessW использовать hStdInput/hStdOutput/hStdError из si
        si.hStdInput = in_read;
        si.hStdOutput = out_write;
        si.hStdError = out_write;
        PROCESS_INFORMATION pi{};
        std::vector<wchar_t> cmdbuf(cmdline.begin(), cmdline.end());
        cmdbuf.push_back(L'\0');
        BOOL ok = CreateProcessW(nullptr, cmdbuf.data(), nullptr, nullptr, TRUE, CREATE_NO_WINDOW, nullptr, cwd_w.empty() ? nullptr : cwd_w.c_str(), &si, &pi); // BOOL CreateProcessW(LPCWSTR lpApplicationName, LPWSTR lpCommandLine, LPSECURITY_ATTRIBUTES lpProcessAttributes, LPSECURITY_ATTRIBUTES lpThreadAttributes, BOOL bInheritHandles, DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory, LPSTARTUPINFOW lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation); lpCommandLine должен быть модифицируемым
        if (!ok) {
            DWORD gle = GetLastError();
            cleanup();
            if (gle == ERROR_FILE_NOT_FOUND || gle == ERROR_PATH_NOT_FOUND) {
                err = DebugShell::rawname + ": " + argv[0] + ": command not found\n";
                return DebugShell::SIG::COMMAND_NOT_FOUND;
            }
            err = DebugShell::rawname + ": " + argv[0] + ": " + DebugShell::win_error_message(gle) + "\n";
            return DebugShell::SIG::PERMISSION_DENIED_OR_INVALID_EXECUTABLE;
        }
        CloseHandle(out_write); // родитель закрывает write end stdout, иначе ReadFile не получит EOF
        out_write = nullptr;
        CloseHandle(in_read); // in_read больше не нужен родителю после старта child
        in_read = nullptr;
        if (in_write) {
            CloseHandle(in_write); // если использовался pipe для stdin, write end тоже закрывается
            in_write = nullptr;
        }
        CloseHandle(pi.hThread); // hThread не нужен, потому что ожидается только завершение процесса
        char buf[4096];
        DWORD read_bytes = 0;
        while (ReadFile(out_read, buf, sizeof(buf), &read_bytes, nullptr) && read_bytes > 0) { // ReadFile читает сырые байты из pipe; FALSE при EOF или ошибке
            out.append(buf, static_cast<size_t>(read_bytes));
        }
        WaitForSingleObject(pi.hProcess, INFINITE); // WaitForSingleObject блокирует поток до завершения процесса
        DWORD exit_code = 1;
        GetExitCodeProcess(pi.hProcess, &exit_code); // GetExitCodeProcess читает код завершения процесса
        CloseHandle(pi.hProcess);
        CloseHandle(out_read);
        out_read = nullptr;
        if (!in_path.empty()) DeleteFileW(in_path.c_str());
        return static_cast<int>(exit_code);
    }
#endif
};
class State {
public:
    // virtual - квалификатор виртуальной функции, суть которого в том, что такую функцию можно переопределить при наследовании. При использовании необходимо создать деструктор класса.
    virtual ~State() = default;
    virtual void handle_input() = 0;
    virtual void update(float dt) = 0;
    virtual void render() = 0;
    virtual void on_enter() {}
    virtual void on_exit() {}
};
class StateManager {
private:
    std::vector<std::unique_ptr<State>> stack;
    std::unique_ptr<State> pending_state;
    bool pending_push = false;
    bool pending_pop = false;
public:
    void push(std::unique_ptr<State> state) {
        if (!stack.empty()) stack.back()->on_exit();
        stack.push_back(std::move(state));
        if (!stack.empty()) stack.back()->on_enter();
    }
    void switch_to(std::unique_ptr<State> state) {
        pending_state = std::move(state);
        pending_push = true;
        pending_pop = false;
    }
    void pop() {
        pending_pop = true;
        pending_push = false;
        pending_state.reset();
    }
    void process_pending() {
        while (pending_push || pending_pop) {
            if (pending_push) {
                pending_push = false;
                if (pending_state) {
                    if (!stack.empty()) stack.back()->on_exit();
                    stack.push_back(std::move(pending_state));
                    if (!stack.empty()) stack.back()->on_enter();
                }
            } else if (pending_pop) {
                pending_pop = false;
                if (!stack.empty()) {
                    stack.back()->on_exit();
                    stack.pop_back();
                    if (!stack.empty()) stack.back()->on_enter();
                }
            }
        }
    }
    void handle_input() {
        if (DebugConsole::instance().handle_input()) return;
        if (!stack.empty()) stack.back()->handle_input();
    }
    void update(float dt) { if (!stack.empty()) stack.back()->update(dt); }
    void render() { if (!stack.empty()) stack.back()->render(); }
    bool empty() const { return stack.empty(); }
};
class DialogueState : public State {
private:
    StateManager* manager;
    ResourceManager* resources;
    Config* config;
    Log* log;
    TextParser parser;
    Font font{};
    int* fontChars;
    int glyphCount;
    std::string progress;
    std::string rndtext;
    std::random_device rd;
    std::string hwnd_pointer;
    Texture2D scene_texture{};
    Texture2D show_texture{};
    static std::string resolve_resource_path(const std::string& base, const std::string& name, const std::string& default_ext) {
        if (name.empty()) return "";
        std::string result;
        if (name.starts_with(base)) result = name;
        else if (name.front() == '/') result = name.substr(1);
        else result = base + name;
        if (!std::filesystem::path(result).has_extension()) result += default_ext;
        return result;
    }
    std::string resolve_image_path(const std::string& name) const { return resolve_resource_path("Pic/Bg/", name, ".png"); }
    std::string resolve_sound_path(const std::string& name) const { return resolve_resource_path("Audio/Sound/", name, ".ogg"); }
    void apply_events(const std::vector<TextParser::Event>& events) {
        for (const auto& event : events) {
            if (event.type == TextParser::Event::Type::Scene) {
                std::string path = resolve_image_path(event.value);
                if (!path.empty()) scene_texture = resources->LoadTexture(path);
            } else if (event.type == TextParser::Event::Type::Show) {
                std::string path = resolve_image_path(event.value);
                if (!path.empty()) show_texture = resources->LoadTexture(path);
            } else {
                std::string path = resolve_sound_path(event.value);
                if (!path.empty()) resources->PlayScriptSound(path);
            }
        }
    }
    void report_parser_error() { if (parser.HasError()) log->add(parser.GetError(), config->err_type); }
public:
    DialogueState(StateManager* mgr, ResourceManager* res, Config* cfg, Log* l) : manager(mgr), resources(res), config(cfg), log(l), fontChars(nullptr), glyphCount(0) {}
    ~DialogueState() { if (fontChars) free(fontChars); }
    void on_enter() override {
        const ResourceInfo* dialogue_res = resources->LoadText("scenario/dialogue.txt");
        if (dialogue_res) parser.LoadFromMemory((const char*)dialogue_res->data, dialogue_res->size);
        else log->add("Failed to load script", config->err_type);
        const ResourceInfo* font_res = ResourceManager::find_resource("game/Font/DOS.ttf");
        if (font_res) {
            fontChars = ResourceManager::supported_codepoints(font_res->data, 0x04FF, &glyphCount);
            font = resources->LoadFont("Font/DOS.ttf", 32, fontChars, glyphCount);
        }
        progress = "";
        scene_texture = Texture2D{};
        show_texture = Texture2D{};
        std::vector<TextParser::Event> events;
        bool started = parser.Start(events);
        apply_events(events);
        report_parser_error();
        if (!started) manager->pop();
    }
    void on_exit() override {
        if (resources) resources->stop_all_sounds();
        scene_texture = Texture2D{};
        show_texture = Texture2D{};
    }
    void handle_input() override {
        if (IsKeyPressed(KEY_SPACE)) {
            std::vector<TextParser::Event> events;
            bool more = parser.Advance(events);
            apply_events(events);
            report_parser_error();
            if (!more) manager->pop();
        }
        if (IsKeyPressed(KEY_Q)) {
            progress = "PC " + std::to_string(parser.GetPosition() + 1) + " of " + std::to_string(parser.GetTotalLines()) + " depth " + std::to_string(parser.GetCallDepth()) + std::format("\nPID: {}, UID: {}, GID: {}", config->getpid(), config->getuid(), config->getgid());
            std::mt19937 gen(rd());
            std::uniform_int_distribution<> distrub(1, 100);
            rndtext = std::format("Random number: {}", distrub(gen));
        #ifdef _WIN32
            hwnd_pointer = std::format("Pointer to the window: 0x{:x}", reinterpret_cast<uintptr_t>(config->hwnd));
        #else
            hwnd_pointer = std::format("Pointer to the window: 0x{:x}", reinterpret_cast<uintptr_t>(config->x11_window));
        #endif
        
        }
        if (IsKeyPressed(KEY_W)) {
            progress = "";
            rndtext = "";
            hwnd_pointer = "";
        }
        if (IsKeyPressed(KEY_ESCAPE)) manager->pop();
        if (IsKeyPressed(KEY_L)) raise(SIGTERM);
    }
    void update(float dt) override {}
    void render() override {
        BeginDrawing();
        ClearBackground(GRAY);
        int currentScreenWidth = GetScreenWidth();
        int currentScreenHeight = GetScreenHeight();
        if (scene_texture.id != 0) {
            Rectangle source{0.0f, 0.0f, static_cast<float>(scene_texture.width), static_cast<float>(scene_texture.height)};
            Rectangle dest{0.0f, 0.0f, static_cast<float>(currentScreenWidth), static_cast<float>(currentScreenHeight)};
            DrawTexturePro(scene_texture, source, dest, Vector2{0.0f, 0.0f}, 0.0f, WHITE);
        }
        if (show_texture.id != 0) {
            float showX = (currentScreenWidth - show_texture.width) / 2.0f;
            float showY = (currentScreenHeight - show_texture.height) / 2.0f;
            Rectangle source{0.0f, 0.0f, static_cast<float>(show_texture.width), static_cast<float>(show_texture.height)};
            Rectangle dest{showX, showY, static_cast<float>(show_texture.width), static_cast<float>(show_texture.height)};
            DrawTexturePro(show_texture, source, dest, Vector2{0.0f, 0.0f}, 0.0f, WHITE);
        }
        float rectWidth = currentScreenWidth * 3.0f / 4.0f;
        float rectHeight = currentScreenHeight / 6.0f;
        float rectX = (currentScreenWidth - rectWidth) / 2.0f;
        float rectY = currentScreenHeight - rectHeight - 50.0f;
        ImGui::GetIO().FontGlobalScale = (currentScreenHeight / 25.0f) / 32.0f;
        rlImGuiBegin();
        ImGui::SetNextWindowPos(ImVec2(rectX, rectY));
        ImGui::SetNextWindowSize(ImVec2(rectWidth, rectHeight));
        ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.784f, 0.784f, 0.784f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.313f, 0.313f, 0.313f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.0f, 0.0f, 0.0f, 1.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
        ImGui::Begin("##dialog", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoBringToFrontOnFocus);
        if (parser.HasCurrentText()) {
            std::string currentText = parser.GetText();
            ImVec2 textSize = ImGui::CalcTextSize(currentText.c_str());
            ImVec2 winSize = ImGui::GetWindowSize();
            ImGui::SetCursorPos(ImVec2((winSize.x - textSize.x) * 0.5f, (winSize.y - textSize.y) * 0.5f));
            ImGui::TextUnformatted(currentText.c_str());
        }
        ImGui::End();
        ImGui::PopStyleVar(3);
        ImGui::PopStyleColor(3);
        DebugConsole::instance().draw();
        rlImGuiEnd();
        DrawText(progress.c_str(), 10, 10, 20, DARKGRAY);
        DrawText(rndtext.c_str(), 10, 50, 30, BLUE);
        DrawText(hwnd_pointer.c_str(), 10, 80, 20, RED);
        EndDrawing();
    }
};
struct GameSettings {
    float music_volume = 1.0f;
    float sfx_volume = 1.0f;
    static constexpr const char* filename = "settings.json";
    static float clamp(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }
    static std::string file_path(Config& config) {
        std::string base = config.save_path();
        if (base.empty()) return "";
        return base + Config::path_separator + filename;
    }
    static GameSettings load(Config& config, Log& log) {
        GameSettings s;
        std::string path = file_path(config);
        if (path.empty()) return s;
        std::ifstream f(path);
        if (!f.is_open()) return s;
        nlohmann::json j = nlohmann::json::parse(f, nullptr, false);
        if (j.is_discarded() || !j.is_object()) {
            log.add("settings.json is corrupted, using defaults", config.err_type);
            return s;
        }
        if (j.contains("music_volume") && j["music_volume"].is_number()) s.music_volume = j["music_volume"].get<float>();
        if (j.contains("sfx_volume") && j["sfx_volume"].is_number()) s.sfx_volume = j["sfx_volume"].get<float>();
        s.music_volume = clamp(s.music_volume, 0.0f, 1.0f);
        s.sfx_volume = clamp(s.sfx_volume, 0.0f, 1.0f);
        return s;
    }
    static bool save(Config& config, Log& log, const GameSettings& s) {
        std::string path = file_path(config);
        if (path.empty()) return false;
        std::filesystem::path fp(path);
        if (fp.has_parent_path()) std::filesystem::create_directories(fp.parent_path());
        nlohmann::json j;
        j["music_volume"] = s.music_volume;
        j["sfx_volume"] = s.sfx_volume;
        std::ofstream f(path, std::ios::out | std::ios::trunc);
        if (!f.is_open()) {
            log.add("Failed to open settings.json for writing", config.err_type);
            return false;
        }
        f << j.dump(2);
        if (!f.good()) {
            log.add("Failed to write settings.json", config.err_type);
            return false;
        }
        return true;
    }
};
class ShaderCache {
private:
    struct KnownUniform {
        std::string name;
        int loc;
    };
    Shader shader{};
    std::vector<KnownUniform> locations;
    Log* log = nullptr;
    Config* config = nullptr;
    void note_inactive(const std::string& name) { if (log && config) log->add(std::format("Shader uniform '{}' is inactive and will be skipped", name), config->info_type); }
    int get_location(const std::string& name) {
        for (auto& item : locations) if (item.name == name) return item.loc;
        int loc = -1;
        bool has_program = shader.id != 0;
        if (has_program) loc = GetShaderLocation(shader, name.c_str());
        locations.push_back({name, loc});
        if (has_program && loc < 0) note_inactive(name);
        return loc;
    }
public:
    ShaderCache() = default;
    ShaderCache(const ShaderCache&) = delete;
    ShaderCache& operator=(const ShaderCache&) = delete;
    bool load(const char* vs, const char* fs, Log* log_, Config* config_, const std::vector<std::string>& wanted) {
        unload();
        log = log_;
        config = config_;
        std::string vs_with_ver = config->shader_number_string + std::string(vs);
        std::string fs_with_ver = config->shader_number_string + std::string(fs);
        shader = LoadShaderFromMemory(vs_with_ver.c_str(), fs_with_ver.c_str());
        if (shader.id == 0) {
            if (log && config) log->add("Shader failed to compile or link, using fallback", config->err_type);
            log = nullptr;
            config = nullptr;
            return false;
        }
        for (const std::string& name : wanted) get_location(name);
        return true;
    }
    void unload() {
        if (shader.id != 0) {
            UnloadShader(shader);
            shader = Shader{};
        }
        locations.clear();
        log = nullptr;
        config = nullptr;
    }
    bool valid() const { return shader.id != 0; }
    bool begin() {
        if (shader.id == 0) return false;
        BeginShaderMode(shader);
        return true;
    }
    void end() { if (shader.id != 0) EndShaderMode(); }
    bool set_float(const std::string& name, float value) {
        int loc = get_location(name);
        if (loc < 0) return false;
        SetShaderValue(shader, loc, &value, SHADER_UNIFORM_FLOAT);
        return true;
    }
    bool set_vec2(const std::string& name, float x, float y) {
        int loc = get_location(name);
        if (loc < 0) return false;
        float value[2] = {x, y};
        SetShaderValue(shader, loc, value, SHADER_UNIFORM_VEC2);
        return true;
    }
    bool is_active(const std::string& name) { return get_location(name) >= 0; }
};
class MainMenuState : public State {
private:
    StateManager* manager;
    ResourceManager* resources;
    Config* config;
    Log* log;
    MusicController* music;
    GameSettings settings;
    bool show_audio;
    bool dirty;
    double appear_time;
    double saved_time;
    std::string status;
    ShaderCache bg_shader;
    const char* main_BGVS = R"(
#if __VERSION__ >= 130
    #define IN in
    #define OUT out
#else
    #define IN attribute
    #define OUT varying
#endif
#if defined(GL_ES)
    precision mediump float;
#endif
IN vec3 v_position;
IN vec2 v_tex_coord;
IN vec4 v_tex_color;
OUT vec2 fragCoord;
uniform mat4 mvp;
void main() {
    fragCoord = v_tex_coord;
    gl_Position = mvp * vec4(v_position, 1.0);
})";
    const char* stars_BGFS = R"(
#if __VERSION__ >= 130
    #define IN in
    out vec4 out_fragColor;
    #define FRAG_COLOR out_fragColor
#else
    #define IN varying
    #define FRAG_COLOR gl_FragColor
#endif
#if defined(GL_ES)
    precision mediump float;
#endif
IN vec2 fragCoord;
uniform float time;
uniform vec2 resolution;
// float f(vec3 p) { return dot(p*p, p*p) - 1.0; }
// vec3 grad(vec3 p) { return 4.0 * p * p * p; }
// float newtonIntersect(vec3 ro, vec3 rd) {
    // float t = 1.5;
    // for(int i = 0; i < 16; i++) {
        // vec3 p = ro + t * rd;
        // float val = f(p);
        // float der = dot(grad(p), rd);
        // if(abs(der) < 0.0001) break;
        // t -= val / der;
    // }
    // return t;
// }
float rand(vec2 co) { return fract(sin(dot(co.xy ,vec2(12.9898,78.233))) * 43758.5453); }
void main() {
    float size = 15.0;
    float prob = 0.95;
    vec2 pos = floor(1.0 / size * fragCoord.xy);
    float color = 0.0;
    float starValue = rand(pos);
    if (starValue > prob) {
        vec2 center = size * pos + vec2(size, size) * 0.5;
        float t = 0.9 + 0.2 * sin(time + (starValue - prob) / (1.0 - prob) * 45.0);
        color = 1.0 - distance(fragCoord.xy, center) / (0.5 * size);
        color = color * t / (abs(fragCoord.y - center.y)) * t / (abs(fragCoord.x - center.x));
    } else if (rand(fragCoord.xy / resolution.xy) > 0.996) {
        float r = rand(fragCoord.xy);
        color = r * (0.25 * sin(time * (r * 5.0) + 720.0 * r) + 0.75);
    }
    // vec3 ro = vec3(10.0, 0.0, 0.0);
    // vec3 ta = vec3(0.0);
    // vec3 ww = normalize(ta - ro);
    // vec3 uu = normalize(cross(ww, vec3(.0, 1.0, .0)));
    // vec3 vv = cross(uu, ww);
    // vec2 uv = fragCoord.xy * 2. - 1.;
    // vec3 rd = normalize(uv.x * uu + uv.y * vv + 0.5 * ww);
    // float t = newtonIntersect(ro, rd);
    // vec3 col = vec3(0.1);
    // if (t > 0.0 && t < time) {
        // vec3 pos = ro + t * rd;
        // vec3 nor = normalize(grad(pos));
        // vec3 lig = normalize(vec3(1.0, 1.0, -1.0));
        // float dif = max(dot(nor, lig), 0.0);
        // col = vec3(dif);
    // }
    vec3 finalcolor = vec3(color);// + col; // блять что я написал тут нахуй
    FRAG_COLOR = vec4(finalcolor, 1.0);
})";
    const char* fire_BGFS = R"(
#if __VERSION__ >= 130
    #define IN in
    out vec4 out_fragColor;
    #define FRAG_COLOR out_fragColor
#else
    #define IN varying
    #define FRAG_COLOR gl_FragColor
#endif
#if defined(GL_ES)
    precision mediump float;
#endif
IN vec2 fragCoord;
uniform float time;
uniform vec2 resolution;
vec3 firePalette(float i){
    float T = 1400. + 1300.*i; // Temperature range (in Kelvin).
    vec3 L = vec3(7.4, 5.6, 4.4); // Red, green, blue wavelengths (in hundreds of nanometers).
    L = pow(L,vec3(5)) * (exp(1.43876719683e5/(T*L)) - 1.);
    return 1. - exp(-5e8/L); // Exposure level. Set to "50." For "70," change the "5" to a "7," etc.
}
// Hash function. This particular one probably doesn't disperse things quite as nicely as some 
// of the others around, but it's compact, and seems to work.
vec3 hash33(vec3 p){ return fract(vec3(2097152, 262144, 32768) * sin(dot(p, vec3(7, 157, 113)))); }
// 3D Voronoi: Obviously, this is just a rehash of IQ's original.
float voronoi(vec3 p) {
    vec3 b, r, g = floor(p);
    p = fract(p);
    float d = 1.; 
    for(int j = -1; j <= 1; j++) {
        for(int i = -1; i <= 1; i++) {
            b = vec3(i, j, -1);
            r = b - p + hash33(g+b);
            d = min(d, dot(r,r));
            b.z = 0.0;
            r = b - p + hash33(g+b);
            d = min(d, dot(r,r));
            b.z = 1.;
            r = b - p + hash33(g+b);
            d = min(d, dot(r,r));
        }
    }
    return d; // Range: [0, 1]
}
// Standard fBm function with some time dialation to give a parallax 
// kind of effect. In other words, the position and time frequencies 
// are changed at different rates from layer to layer.
float noiseLayers(in vec3 p) {
    // Normally, you'd just add a time vector to "p," and be done with 
    // it. However, in this instance, time is added seperately so that 
    // its frequency can be changed at a different rate. "p.z" is thrown 
    // in there just to distort things a little more.
    vec3 t = vec3(0., 0., p.z + time*1.5);
    const int iter = 5; // Just five layers is enough.
    float tot = 0., sum = 0., amp = 1.; // Total, sum, amplitude.
    for (int i = 0; i < iter; i++) {
        tot += voronoi(p + t) * amp; // Add the layer to the total.
        p *= 2.; // Position multiplied by two.
        t *= 1.5; // Time multiplied by less than two.
        sum += amp; // Sum of amplitudes.
        amp *= .5; // Decrease successive layer amplitude, as normal.
    }
    return tot/sum; // Range: [0, 1].
}
void main() {
    // Screen coordinates.
    //vec2 uv = (fragCoord - iResolution.xy*.5) / iResolution.y;
    vec2 uv = fragCoord;
    // Shifting the central position around, just a little, to simulate a 
    // moving camera, albeit a pretty lame one.
    uv += vec2(sin(time*.5)*.25, cos(time*.5)*.125);
    // Constructing the unit ray. 
    vec3 rd = normalize(vec3(uv.x, uv.y, 3.1415926535898/8.));
    // Rotating the ray about the XY plane, to simulate a rolling camera.
    float cs = cos(time*.25), si = sin(time*.25);
    // Apparently "r *= rM" can break in some older browsers.
    rd.xy = rd.xy*mat2(cs, -si, si, cs); 
    // Passing a unit ray multiple into the Voronoi layer function, which 
    // is nothing more than an fBm setup with some time dialation.
    float c = noiseLayers(rd*2.);
    // Optional: Adding a bit of random noise for a subtle dust effect. 
    c = max(c + dot(hash33(rd)*2. - 1., vec3(.015)), 0.);
    // Coloring:
    // Nebula.
    c *= sqrt(c)*1.5; // Contrast.
    vec3 col = firePalette(c); // Palettization.
    //col = mix(col, col.zyx*.1+ c*.9, clamp((1.+rd.x+rd.y)*0.45, 0., 1.)); // Color dispersion.
    col = mix(col, col.zyx*.15 + c*.85, min(pow(dot(rd.xy, rd.xy)*1.2, 1.5), 1.)); // Color dispersion.
    col = pow(col, vec3(1.25)); // Tweaking the contrast a little.
    // The fire palette on its own. Perhaps a little too much fire color.
    //c = pow(c*1.33, 1.25);
    //vec3 col =  firePalette(c);
    // Black and white, just to keep the art students happy. :)
    c *= c*1.5;
    col = vec3(c);
    // Rough gamma correction, and done.
    FRAG_COLOR = vec4(sqrt(clamp(col, 0., 1.)), 1);
})";
    const char* main_menu_BGFS = R"(
#if __VERSION__ >= 130
    #define IN in
    out vec4 out_fragColor;
    #define FRAG_COLOR out_fragColor
#else
    #define IN varying
    #define FRAG_COLOR gl_FragColor
#endif
#if defined(GL_ES)
    precision mediump float;
#endif
IN vec2 fragCoord;
uniform float time;
uniform vec2 resolution;
// in vec2 gl_FragCoord;
// out vec4 gl_FragColor;
vec3 bgColor = vec3(0.01, 0.16, 0.42);
vec3 rectColor = vec3(0.01, 0.26, 0.57);
const float noiseIntensity = 2.8;
const float noiseDefinition = 0.6;
const vec2 glowPos = vec2(-2., 0.);
const float total = 60.; //number of rectangles
const float minSize = 0.03; //rectangle min size
const float maxSize = 0.08- minSize; //rectangle max size
const float yDistribution = 0.5;
float random(vec2 co){ return fract(sin(dot(co.xy ,vec2(12.9898,78.233))) * 43758.5453); }
float noise(in vec2 p) {
    p*=noiseIntensity;
    vec2 i = floor( p );
    vec2 f = fract( p );
    vec2 u = f*f*(3.0-2.0*f);
    return mix( mix( random( i + vec2(0.0,0.0) ), random( i + vec2(1.0,0.0) ), u.x), mix( random( i + vec2(0.0,1.0) ), random( i + vec2(1.0,1.0) ), u.x), u.y);
}
float fbm(in vec2 uv) {
    uv *= 5.0;
    mat2 m = mat2( 1.6,  1.2, -1.2,  1.6 );
    float f  = 0.5000*noise( uv ); uv = m*uv;
    f += 0.2500*noise( uv ); uv = m*uv;
    f += 0.1250*noise( uv ); uv = m*uv;
    f += 0.0625*noise( uv ); uv = m*uv;
    f = 0.5 + 0.5*f;
    return f;
}
vec3 bg(vec2 uv) {
    float velocity = time/1.6;
    float intensity = sin(uv.x*3.+velocity*2.)*1.1+1.5;
    uv.y -= 2.;
    vec2 bp = uv+glowPos;
    uv *= noiseDefinition;
    float rb = fbm(vec2(uv.x*.5-velocity*.03, uv.y))*.1;
    uv += rb;
    float rz = fbm(uv*.9+vec2(velocity*.35, 0.0));
    rz *= dot(bp*intensity,bp)+1.2;
    //rz *= sin(uv.x*.5+velocity*.8);
    vec3 col = bgColor/(.1-rz);
    return sqrt(abs(col));
}
float rectangle(vec2 uv, vec2 pos, float width, float height, float blur) {
    pos = (vec2(width, height) + .01)/2. - abs(uv - pos);
    pos = smoothstep(0., blur , pos);
    return pos.x * pos.y;
}
mat2 rotate2d(float _angle){ return mat2(cos(_angle),-sin(_angle), sin(_angle),cos(_angle)); }
void main() {
    vec2 uv = fragCoord.xy * 2. - 1.;
    uv.x *= resolution.x/resolution.y;
    vec3 color = bg(uv)*(2.-abs(uv.y*2.));
    float velX = -time / 8.;
    float velY = time / 10.;
    for (float i = 0.0; i < total; i++) {
        float index = i/total;
        float rnd = random(vec2(index));
        vec3 pos = vec3(0, 0., 0.);
        pos.x = fract(velX*rnd+index)*4.-2.0;
        pos.y = sin(index*rnd*1000.+velY) * yDistribution;
        pos.z = maxSize*rnd+minSize;
        vec2 uvRot = uv - pos.xy + pos.z/2.;
        uvRot = rotate2d( i+time/2. ) * uvRot;
        uvRot += pos.xy+pos.z/2.;
        float rect = rectangle(uvRot, pos.xy, pos.z, pos.z, (maxSize+minSize-pos.z)/2.);
        color += rectColor * rect * pos.z/maxSize;
    }
    FRAG_COLOR = vec4(color, 1.0);
})";
    void save_dirty() {
        if (!dirty) return;
        if (GameSettings::save(*config, *log, settings)) {
            status = "Сохранено";
            saved_time = GetTime();
        }
        dirty = false;
    }
public:
    MainMenuState(StateManager* mgr, ResourceManager* res, Config* cfg, Log* l, MusicController* mus) : manager(mgr), resources(res), config(cfg), log(l), music(mus), show_audio(false), dirty(false), appear_time(0.0), saved_time(0.0) {}
    void on_enter() override {
        settings = GameSettings::load(*config, *log);
        if (music) music->set_volume(settings.music_volume);
        if (resources) resources->set_sfx_volume(settings.sfx_volume);
        config->shader_number_string = config->shader_version();
        bg_shader.load(main_BGVS, fire_BGFS, log, config, {"time", "resolution"});
        appear_time = GetTime();
        show_audio = false;
        dirty = false;
        status = "";
        if (!config->window_exists_in_memory()) config->get_hwnd();
    }
    void on_exit() override {
        save_dirty();
        bg_shader.unload();
    }
    void handle_input() override { if (IsKeyPressed(KEY_ESCAPE)) manager->pop(); }
    void update(float dt) override {}
    void render() override {
        BeginDrawing();
        ClearBackground(BLACK);
        float dispX = (float)GetScreenWidth();
        float dispY = (float)GetScreenHeight();
        if (bg_shader.begin()) {
            float elapsed = (float)GetTime();
            bg_shader.set_float("time", elapsed);
            bg_shader.set_vec2("resolution", dispX, dispY);
            rlBegin(RL_TRIANGLES);
            rlColor4f(1.0f, 1.0f, 1.0f, 1.0f);
            rlTexCoord2f(0.0f, 0.0f);
            rlVertex2f(0.0f, 0.0f);
            rlTexCoord2f(0.0f, 1.0f);
            rlVertex2f(0.0f, dispY);
            rlTexCoord2f(1.0f, 1.0f);
            rlVertex2f(dispX, dispY);
            rlTexCoord2f(0.0f, 0.0f);
            rlVertex2f(0.0f, 0.0f);
            rlTexCoord2f(1.0f, 1.0f);
            rlVertex2f(dispX, dispY);
            rlTexCoord2f(1.0f, 0.0f);
            rlVertex2f(dispX, 0.0f);
            rlEnd();
            bg_shader.end();
        } else {
            Rectangle bg{0.0f, 0.0f, dispX, dispY};
            Color gTL{18, 24, 41, 255};
            Color gBL{5, 6, 13, 255};
            Color gTR{11, 16, 30, 255};
            Color gBR{3, 4, 9, 255};
            DrawRectangleGradientEx(bg, gTL, gBL, gTR, gBR);
        }
        float estH = show_audio ? 400.0f : 250.0f;
        float sx = dispX / 1280.0f;
        float sy = dispY / (estH * 1.7f);
        float scale = GameSettings::clamp(sx < sy ? sx : sy, 0.55f, 1.75f);
        float pw = 560.0f * scale;
        float cap = dispX * 0.92f;
        if (cap < pw) pw = cap;
        float pad = 28.0f * scale;
        float raw = GameSettings::clamp((float)(GetTime() - appear_time) / 0.45f, 0.0f, 1.0f);
        float fade = raw * raw * (3.0f - 2.0f * raw);
        rlImGuiBegin();
        ImGuiIO& io = ImGui::GetIO();
        io.FontGlobalScale = scale;
        ImGui::PushStyleVar(ImGuiStyleVar_Alpha, fade);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(pad, pad * 0.9f));
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(pad * 0.5f, 10.0f * scale));
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(14.0f * scale, 11.0f * scale));
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 9.0f * scale);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 16.0f * scale);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.0f);
        ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.055f, 0.075f, 0.12f, 0.95f));
        ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.28f, 0.55f, 0.85f, 0.45f));
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.93f, 0.95f, 0.98f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_Separator, ImVec4(0.30f, 0.45f, 0.65f, 0.55f));
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.11f, 0.15f, 0.23f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.19f, 0.44f, 0.74f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.28f, 0.60f, 0.93f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.09f, 0.12f, 0.19f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ImVec4(0.13f, 0.18f, 0.28f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_FrameBgActive, ImVec4(0.16f, 0.22f, 0.34f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_SliderGrab, ImVec4(0.35f, 0.62f, 0.90f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_SliderGrabActive, ImVec4(0.48f, 0.74f, 0.97f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_CheckMark, ImVec4(0.40f, 0.70f, 0.95f, 1.0f));
        ImGui::SetNextWindowPos(ImVec2(dispX * 0.5f, dispY * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
        ImGui::SetNextWindowSize(ImVec2(pw, 0.0f));
        ImGui::Begin("##menu_panel", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoSavedSettings);
        float avail = ImGui::GetContentRegionAvail().x;
        io.FontGlobalScale = scale * 1.30f;
        const char* title = "ПРИКОЛЬЧИК";
        float tw = ImGui::CalcTextSize(title).x;
        ImGui::SetCursorPosX((pw - tw) * 0.5f);
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.97f, 0.98f, 1.0f, 1.0f));
        ImGui::TextUnformatted(title);
        ImGui::PopStyleColor();
        io.FontGlobalScale = scale;
        ImGui::Dummy(ImVec2(0.0f, 5.0f * scale));
        ImGui::Separator();
        ImGui::Dummy(ImVec2(0.0f, 12.0f * scale));
        if (ImGui::Button("Начать", ImVec2(avail, 0.0f))) manager->switch_to(std::make_unique<DialogueState>(manager, resources, config, log));
        ImGui::Dummy(ImVec2(0.0f, 7.0f * scale));
        if (ImGui::Button(show_audio ? "Скрыть настройки" : "Настройки звука", ImVec2(avail, 0.0f))) show_audio = !show_audio;
        if (show_audio) {
            ImGui::Dummy(ImVec2(0.0f, 14.0f * scale));
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.70f, 0.78f, 0.90f, 1.0f));
            ImGui::TextUnformatted("Громкость музыки");
            ImGui::PopStyleColor();
            ImGui::PushItemWidth(avail);
            float mp = settings.music_volume * 100.0f;
            if (ImGui::SliderFloat("##music_vol", &mp, 0.0f, 100.0f, "%.0f%%", ImGuiSliderFlags_AlwaysClamp)) {
                settings.music_volume = mp / 100.0f;
                if (music) music->set_volume(settings.music_volume);
                dirty = true;
            }
            if (ImGui::IsItemDeactivatedAfterEdit()) save_dirty();
            ImGui::Dummy(ImVec2(0.0f, 6.0f * scale));
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.70f, 0.78f, 0.90f, 1.0f));
            ImGui::TextUnformatted("Громкость звуков");
            ImGui::PopStyleColor();
            float sp = settings.sfx_volume * 100.0f;
            if (ImGui::SliderFloat("##sfx_vol", &sp, 0.0f, 100.0f, "%.0f%%", ImGuiSliderFlags_AlwaysClamp)) {
                settings.sfx_volume = sp / 100.0f;
                if (resources) resources->set_sfx_volume(settings.sfx_volume);
                dirty = true;
            }
            if (ImGui::IsItemDeactivatedAfterEdit()) save_dirty();
            ImGui::PopItemWidth();
        }
        ImGui::Dummy(ImVec2(0.0f, 16.0f * scale));
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.24f, 0.09f, 0.11f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.52f, 0.15f, 0.19f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.68f, 0.21f, 0.25f, 1.0f));
        if (ImGui::Button("Выход", ImVec2(avail, 0.0f))) manager->pop();
        ImGui::PopStyleColor(3);
        if (!status.empty() && GetTime() - saved_time > 2.0) status = "";
        if (!status.empty()) {
            ImGui::Dummy(ImVec2(0.0f, 10.0f * scale));
            float sw = ImGui::CalcTextSize(status.c_str()).x;
            ImGui::SetCursorPosX((pw - sw) * 0.5f);
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.55f, 0.85f, 0.62f, 1.0f));
            ImGui::TextUnformatted(status.c_str());
            ImGui::PopStyleColor();
        }
        ImGui::End();
        ImGui::PopStyleColor(13);
        ImGui::PopStyleVar(7);
        DebugConsole::instance().draw();
        rlImGuiEnd();
        EndDrawing();
    }
};
class App {
private:
    static inline volatile std::sig_atomic_t signal_received = 0;
#if defined(PLATFORM_WEB)
    static inline Config* config_instance = nullptr;
    static inline Log* log_instance = nullptr;
    static inline ResourceManager* resources_instance = nullptr;
    static inline MusicController* music_instance = nullptr;
    static inline StateManager* states_instance = nullptr;
#endif
    static void signal_handler(int signum) { signal_received = signum; }
    static void handle_signal(int sig, Config& config, Log& log) {
        switch (sig) {
            case SIGINT: log.add("SIGINT", config.info_type); break;
            case SIGTERM: log.add("SIGTERM", config.info_type); break;
            case SIGABRT: log.add("SIGABRT", config.err_type); break;
            case SIGFPE: log.add("Division by zero", config.err_type); break;
            case SIGILL: log.add("SIGILL", config.err_type); break;
            case SIGSEGV: log.add("SIGSEGV", config.err_type); break;
            default: log.add(std::format("Some signal: {}", sig), config.err_type); break;
        }
    }
    static void process_frame(StateManager& states, MusicController& music, Config& config, Log& log) {
        if (DebugConsole::instance().should_quit()) {
            while (!states.empty()) {
                states.pop();
                states.process_pending();
            }
            return;
        }
        if (signal_received != 0) {
            int sig = signal_received;
            signal_received = 0;
            handle_signal(sig, config, log);
            return;
        }
        states.handle_input();
        states.process_pending();
        states.update(GetFrameTime());
        states.render();
        states.process_pending();
        music.on_window_resize();
    }
#if defined(PLATFORM_WEB)
    static void frame_callback() { if (states_instance && music_instance && config_instance && log_instance) process_frame(*states_instance, *music_instance, *config_instance, *log_instance); }
#endif
public:
    static int run() {
        static Config config;
        Log& log = Log::getInstance();
        log.create("log.txt");
        SetTraceLogCallback(Log::raylib_log_callback);
        SetTraceLogLevel(LOG_ALL);
        SetConfigFlags(FLAG_WINDOW_RESIZABLE);
        std::signal(SIGINT, signal_handler);
        std::signal(SIGTERM, signal_handler);
        const std::vector<int> res = config.getMonitorResolution();
        InitWindow(res[0] / 2, res[1] / 2, Config::window_title.c_str());
        InitAudioDevice();
        rlImGuiBeginInitImGui();
        ImGuiIO& imgui_io = ImGui::GetIO();
        const ResourceInfo* base_font = ResourceManager::find_resource("game/Font/DOS.ttf");
        if (base_font) {
            int cp_count = 0;
            int* cps = ResourceManager::supported_codepoints(base_font->data, 0x04FF, &cp_count);
            ImFontConfig font_cfg;
            font_cfg.FontDataOwnedByAtlas = false;
            ImFont* dos_font = nullptr;
            if (cps) {
                ImFontGlyphRangesBuilder builder;
                for (int i = 0; i < cp_count; i++) builder.AddChar(static_cast<ImWchar>(cps[i]));
                ImVector<ImWchar> ranges;
                builder.BuildRanges(&ranges);
                dos_font = imgui_io.Fonts->AddFontFromMemoryTTF((void*)base_font->data, (int)base_font->size, 32.0f, &font_cfg, ranges.Data);
                free(cps);
            }
            if (!dos_font) dos_font = imgui_io.Fonts->AddFontFromMemoryTTF((void*)base_font->data, (int)base_font->size, 32.0f, &font_cfg, imgui_io.Fonts->GetGlyphRangesCyrillic());
            if (dos_font) imgui_io.FontDefault = dos_font;
        }
        rlImGuiEndInitImGui();
        static ResourceManager resources(config);
        Texture2D icon_texture = resources.LoadTexture("Pic/Gui/window_icon.png");
        if (icon_texture.id != 0) {
            Image icon = LoadImageFromTexture(icon_texture);
            if (icon.format != PIXELFORMAT_UNCOMPRESSED_R8G8B8A8) ImageFormat(&icon, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
            SetWindowIcon(icon);
            UnloadImage(icon);
        }
        static MusicController music(&resources, &config, &log);
        static StateManager states;
    #ifndef PLATFORM_WEB
        DebugConsole::instance().init(&config, &resources);
    #endif
        states.push(std::make_unique<MainMenuState>(&states, &resources, &config, &log, &music));
    #if defined(PLATFORM_WEB)
        config_instance = &config;
        log_instance = &log;
        resources_instance = &resources;
        music_instance = &music;
        states_instance = &states;
        emscripten_set_main_loop(frame_callback, Config::framerate, 1);
        return 0;
    #else
        while (!WindowShouldClose() && !states.empty()) { process_frame(states, music, config, log); }
    #ifndef PLATFORM_WEB
        DebugConsole::instance().shutdown();
    #endif
        music.shutdown();
        resources.shutdown_all();
        SetTraceLogCallback(nullptr);
        rlImGuiShutdown();
        log.close();
        CloseAudioDevice();
        CloseWindow();
        return 0;
    #endif
    }
};
int main() { return App::run(); }
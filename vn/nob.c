
#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#ifndef _DEFAULT_SOURCE
#define _DEFAULT_SOURCE
#endif
#define NOB_IMPLEMENTATION
#include "nob.h"
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <sys/stat.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <ctype.h>
#ifdef _WIN32
#include <windows.h>
#include <direct.h>
#include <io.h>
#define HOST_POPEN _popen
#define HOST_PCLOSE _pclose
#define HOST_GETCWD _getcwd
#define HOST_SLEEP_1S() Sleep(1000)
#else
#include <dirent.h>
#include <unistd.h>
#define HOST_POPEN popen
#define HOST_PCLOSE pclose
#define HOST_GETCWD getcwd
#define HOST_SLEEP_1S() sleep(1)
#endif
#undef NOB_REBUILD_URSELF
#ifdef _WIN32
#define NOB_REBUILD_URSELF(binary_path, source_path) "gcc", "-x", "c", "-o", binary_path, source_path, "-lshell32"
#else
#define NOB_REBUILD_URSELF(binary_path, source_path) "cc", "-x", "c", "-o", binary_path, source_path
#endif
#ifdef _WIN32
#define HOST_STDERR_NULL "2>NUL"
#else
#define HOST_STDERR_NULL "2>/dev/null"
#endif
#define MAX_EXTRA_FLAGS 256
#define EXTRA_BUFFER_SIZE 65536
#define PC_MAX_VARS 32
#define PC_MAX_FIELDS 24
#define PC_NAME_LEN 64
#define PC_KEY_LEN 48
#define PC_VAL_LEN 2048
#define PC_MAX_DIRS 16
#define PC_MAX_VISITED 32
#define MAX_PROBE_NAMES 64
#define PATH_BUF 1024
typedef struct {
    char** paths;
    size_t count;
    size_t capacity;
} FileList;
typedef struct {
    char buffer[EXTRA_BUFFER_SIZE];
    size_t buffer_used;
    const char* args[MAX_EXTRA_FLAGS];
    size_t count;
} FlagSet;
typedef struct {
    char name[PC_NAME_LEN];
    char value[PC_VAL_LEN];
} PcVar;
typedef struct {
    char key[PC_KEY_LEN];
    char value[PC_VAL_LEN];
} PcField;
typedef struct {
    PcVar vars[PC_MAX_VARS];
    size_t vars_count;
    PcField fields[PC_MAX_FIELDS];
    size_t fields_count;
} PcFile;
typedef struct {
    const char* dirs[PC_MAX_DIRS];
    size_t dirs_count;
    const char* root;
} PcContext;
typedef struct {
    FlagSet cflags;
    FlagSet libs;
} PkgFlags;
void file_list_append(FileList* list, const char* path) {
    if (list->count >= list->capacity) {
        list->capacity = list->capacity == 0 ? 16 : list->capacity * 2;
        list->paths = (char**)realloc(list->paths, list->capacity * sizeof(char*));
    }
    size_t len = strlen(path) + 1;
    list->paths[list->count] = (char*)malloc(len);
    memcpy(list->paths[list->count], path, len);
    list->count++;
}
void file_list_free(FileList* list) {
    for (size_t i = 0; i < list->count; i++) free(list->paths[i]);
    free(list->paths);
    list->paths = NULL;
    list->count = 0;
    list->capacity = 0;
}
const char* allowed_extensions[] = {
    ".png", ".jpg", ".jpeg", ".bmp", ".avif", ".webp",
    ".mp3", ".wav", ".ogg",
    ".ttf", ".otf",
    ".mp4", ".webm",
    ".txt"
};
int num_allowed_extensions = sizeof(allowed_extensions) / sizeof(allowed_extensions[0]);
int nocase_strcmp(const char* a, const char* b) {
    while (*a && *b) {
        int ca = tolower((unsigned char)*a);
        int cb = tolower((unsigned char)*b);
        if (ca != cb) return ca - cb;
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}
bool has_extension(const char* filename, const char* ext) {
    size_t len = strlen(filename);
    size_t ext_len = strlen(ext);
    if (len < ext_len) return false;
    const char* tail = filename + len - ext_len;
    for (size_t i = 0; i < ext_len; i++) {
        if (tolower((unsigned char)tail[i]) != tolower((unsigned char)ext[i])) return false;
    }
    return true;
}
bool has_allowed_extension(const char* filename) {
    for (int i = 0; i < num_allowed_extensions; i++) {
        if (has_extension(filename, allowed_extensions[i])) return true;
    }
    return false;
}
void scan_directory(const char* dir_path, FileList* list) {
#ifdef _WIN32
    char search_path[512];
    snprintf(search_path, sizeof(search_path), "%s\\*", dir_path);
    WIN32_FIND_DATAA find_data;
    HANDLE hFind = FindFirstFileA(search_path, &find_data);
    if (hFind != INVALID_HANDLE_VALUE) {
        do {
            if (strcmp(find_data.cFileName, ".") == 0 || strcmp(find_data.cFileName, "..") == 0) continue;
            char full_path[512];
            snprintf(full_path, sizeof(full_path), "%s\\%s", dir_path, find_data.cFileName);
            if (find_data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                scan_directory(full_path, list);
            } else {
                if (has_allowed_extension(find_data.cFileName)) {
                    file_list_append(list, full_path);
                }
            }
        } while (FindNextFileA(hFind, &find_data));
        FindClose(hFind);
    }
#else
    DIR* dir = opendir(dir_path);
    if (dir) {
        struct dirent* entry;
        while ((entry = readdir(dir)) != NULL) {
            if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) continue;
            char full_path[512];
            snprintf(full_path, sizeof(full_path), "%s/%s", dir_path, entry->d_name);
            struct stat st;
            if (stat(full_path, &st) == 0) {
                if (S_ISDIR(st.st_mode)) {
                    scan_directory(full_path, list);
                } else if (S_ISREG(st.st_mode)) {
                    if (has_allowed_extension(entry->d_name)) {
                        file_list_append(list, full_path);
                    }
                }
            }
        }
        closedir(dir);
    }
#endif
}
void normalize_path(const char* input, char* output, size_t max_len) {
    size_t i;
    for (i = 0; input[i] != '\0' && i < max_len - 1; i++) output[i] = (input[i] == '\\') ? '/' : input[i];
    output[i] = '\0';
}
void strip_trailing_slashes(char* path) {
    size_t len = strlen(path);
    while (len > 0 && (path[len - 1] == '/' || path[len - 1] == '\\')) {
        path[len - 1] = '\0';
        len--;
    }
}
void sanitize_to_c_ident(const char* input, char* output, size_t max_len) {
    size_t j = 0;
    for (size_t i = 0; input[i] != '\0' && j < max_len - 1; i++) {
        unsigned char c = (unsigned char)input[i];
        if (isalnum(c) || c == '_') output[j++] = (char)c;
        else output[j++] = '_';
    }
    output[j] = '\0';
}
#ifdef _WIN32
void sanitize_to_c_ident_objcopy(const char* utf8_path, char* output, size_t max_len) {
    wchar_t wide[PATH_BUF];
    int wide_len = MultiByteToWideChar(CP_UTF8, 0, utf8_path, -1, wide, PATH_BUF);
    if (wide_len <= 0) {
        sanitize_to_c_ident(utf8_path, output, max_len);
        return;
    }
    char ansi[PATH_BUF];
    int ansi_len = WideCharToMultiByte(CP_ACP, 0, wide, -1, ansi, PATH_BUF, NULL, NULL);
    if (ansi_len <= 0) {
        sanitize_to_c_ident(utf8_path, output, max_len);
        return;
    }
    char normalized[PATH_BUF];
    normalize_path(ansi, normalized, sizeof(normalized));
    sanitize_to_c_ident(normalized, output, max_len);
}
#else
void sanitize_to_c_ident_objcopy(const char* utf8_path, char* output, size_t max_len) {
    char normalized[PATH_BUF];
    normalize_path(utf8_path, normalized, sizeof(normalized));
    sanitize_to_c_ident(normalized, output, max_len);
}
#endif
void convert_to_wsl_path(const char* win_path, char* wsl_path, size_t max_len, const char* append) {
    size_t written = 0;
    if (win_path[0] != '\0' && win_path[1] == ':') {
        char drive = tolower((unsigned char)win_path[0]);
        if (written < max_len - 6) {
            wsl_path[written++] = '/';
            wsl_path[written++] = 'm';
            wsl_path[written++] = 'n';
            wsl_path[written++] = 't';
            wsl_path[written++] = '/';
            wsl_path[written++] = drive;
        }
        win_path += 2;
    } else if (written < max_len - 1) wsl_path[written++] = '/';
    while (*win_path && written < max_len - 1) {
        wsl_path[written++] = (*win_path == '\\') ? '/' : *win_path;
        win_path++;
    }
    if (append && *append) {
        if (written == 0) {
            if (written < max_len - 1) wsl_path[written++] = '/';
        } else if (written < max_len - 1 && wsl_path[written - 1] != '/') {
            wsl_path[written++] = '/';
        }
        while (*append && written < max_len - 1) {
            wsl_path[written++] = (*append == '\\') ? '/' : *append;
            append++;
        }
    }
    wsl_path[written] = '\0';
}
const char* env_or_default(const char* name, const char* fallback) {
    const char* value = getenv(name);
    if (value && *value) return value;
    return fallback;
}
bool path_exists(const char* path) {
    struct stat st;
    return stat(path, &st) == 0;
}
bool run_capture(const char* shell_command, char* out, size_t out_size) {
    FILE* pipe = HOST_POPEN(shell_command, "r");
    if (!pipe) return false;
    size_t used = 0;
    int c;
    while ((c = fgetc(pipe)) != EOF) {
        if (used + 1 < out_size) out[used++] = (char)c;
    }
    out[used] = '\0';
    int status = HOST_PCLOSE(pipe);
    if (status != 0) return false;
    while (used > 0 && (out[used - 1] == '\n' || out[used - 1] == '\r' || out[used - 1] == ' ' || out[used - 1] == '\t')) {
        out[--used] = '\0';
    }
    return used > 0;
}
#ifndef _WIN32
static bool wine_win_enabled = true;
static bool wine_win_checked = false;
static char wine_bin_dir[PATH_BUF] = "";
const char* wine_program(void) {
    return env_or_default("WINE", "wine");
}
bool wine_windows_enabled(void) {
    if (!wine_win_checked) {
        wine_win_checked = true;
        const char* value = getenv("BUILD_WINDOWS");
        if (value && (*value == '0' || nocase_strcmp(value, "off") == 0 || nocase_strcmp(value, "no") == 0)) {
            wine_win_enabled = false;
            nob_log(NOB_INFO, "Windows build via wine is disabled by BUILD_WINDOWS");
        }
    }
    return wine_win_enabled;
}
void wine_windows_disable(const char* reason) {
    if (!wine_win_enabled) return;
    wine_win_enabled = false;
    nob_log(NOB_WARNING, "Windows build via wine is skipped: %s", reason);
}
bool wine_drive_root(char drive, char* out, size_t out_size) {
    char env_name[32];
    snprintf(env_name, sizeof(env_name), "WIN_DRIVE_%c", (char)toupper((unsigned char)drive));
    const char* override_root = getenv(env_name);
    if (override_root && *override_root) {
        snprintf(out, out_size, "%s", override_root);
        return true;
    }
    char prefix[PATH_BUF];
    const char* wine_prefix = getenv("WINEPREFIX");
    if (wine_prefix && *wine_prefix) snprintf(prefix, sizeof(prefix), "%s", wine_prefix);
    else {
        const char* home = getenv("HOME");
        if (!home || !*home) return false;
        snprintf(prefix, sizeof(prefix), "%s/.wine", home);
    }
    char link_path[PATH_BUF];
    snprintf(link_path, sizeof(link_path), "%s/dosdevices/%c:", prefix, tolower((unsigned char)drive));
    char target[PATH_BUF];
    ssize_t len = readlink(link_path, target, sizeof(target) - 1);
    if (len <= 0) return false;
    target[len] = '\0';
    if (target[0] == '/') snprintf(out, out_size, "%s", target);
    else snprintf(out, out_size, "%s/dosdevices/%s", prefix, target);
    return true;
}
void convert_from_win_path(const char* win_path, char* host_path, size_t max_len) {
    if (win_path[0] != '\0' && win_path[1] == ':' && isalpha((unsigned char)win_path[0])) {
        char root[PATH_BUF];
        if (wine_drive_root(win_path[0], root, sizeof(root))) {
            strip_trailing_slashes(root);
            char joined[PATH_BUF * 2];
            snprintf(joined, sizeof(joined), "%s%s", root, win_path + 2);
            normalize_path(joined, host_path, max_len);
            return;
        }
    }
    normalize_path(win_path, host_path, max_len);
}
bool wine_bin_dir_probe(const char* dir, const char* name, char* out, size_t out_size) {
    if (!dir || !*dir) return false;
    char candidate[PATH_BUF * 2];
    snprintf(candidate, sizeof(candidate), "%s/%s.exe", dir, name);
    if (!path_exists(candidate)) return false;
    snprintf(out, out_size, "%s", dir);
    return true;
}
void wine_export_bin_dir(const char* dir) {
    char cmd[PATH_BUF * 2];
    char win_dir[PATH_BUF];
    snprintf(cmd, sizeof(cmd), "winepath -w \"%s\" %s", dir, HOST_STDERR_NULL);
    if (!run_capture(cmd, win_dir, sizeof(win_dir))) {
        char root[PATH_BUF];
        if (!wine_drive_root('z', root, sizeof(root)) || strcmp(root, "/") != 0) return;
        size_t used = 0;
        win_dir[used++] = 'Z';
        win_dir[used++] = ':';
        for (size_t i = 0; dir[i] != '\0' && used < sizeof(win_dir) - 1; i++) {
            win_dir[used++] = (dir[i] == '/') ? '\\' : dir[i];
        }
        win_dir[used] = '\0';
    }
    char value[PATH_BUF * 2];
    const char* old_value = getenv("WINEPATH");
    if (old_value && *old_value) snprintf(value, sizeof(value), "%s;%s", win_dir, old_value);
    else snprintf(value, sizeof(value), "%s", win_dir);
    setenv("WINEPATH", value, 1);
    nob_log(NOB_INFO, "WINEPATH=%s", value);
}
bool wine_bin_dir_detect(const char* name, char* out, size_t out_size) {
    const char* env_bin = getenv("WIN_TOOLCHAIN_BIN");
    if (env_bin && *env_bin) {
        if (wine_bin_dir_probe(env_bin, name, out, out_size)) return true;
        nob_log(NOB_WARNING, "%s.exe was not found in WIN_TOOLCHAIN_BIN: %s", name, env_bin);
    }
    const char* env_root = getenv("WIN_TOOLCHAIN_ROOT");
    if (env_root && *env_root) {
        char dir[PATH_BUF];
        snprintf(dir, sizeof(dir), "%s/bin", env_root);
        if (wine_bin_dir_probe(dir, name, out, out_size)) return true;
    }
    const char* path_env = getenv("PATH");
    if (path_env && *path_env) {
        char list[8192];
        snprintf(list, sizeof(list), "%s", path_env);
        char* cursor = list;
        while (*cursor) {
            char* sep = strchr(cursor, ':');
            if (sep) *sep = '\0';
            if (wine_bin_dir_probe(cursor, name, out, out_size)) return true;
            if (!sep) break;
            cursor = sep + 1;
        }
    }
    const char* subdirs[] = {"mingw64/bin", "ucrt64/bin", "clang64/bin", "mingw32/bin", "bin"};
    int subdirs_count = sizeof(subdirs) / sizeof(subdirs[0]);
    char base[PATH_BUF];
    base[0] = '\0';
    HOST_GETCWD(base, sizeof(base));
    for (int level = 0; level < 6 && base[0] != '\0'; level++) {
        for (int i = 0; i < subdirs_count; i++) {
            char dir[PATH_BUF * 2];
            snprintf(dir, sizeof(dir), "%s/%s", base, subdirs[i]);
            if (wine_bin_dir_probe(dir, name, out, out_size)) return true;
        }
        if (strcmp(base, "/") == 0) break;
        char* slash = strrchr(base, '/');
        if (!slash) break;
        if (slash == base) base[1] = '\0';
        else *slash = '\0';
    }
    char drive_c[PATH_BUF];
    if (wine_drive_root('c', drive_c, sizeof(drive_c))) {
        const char* prefix_subdirs[] = {"mingw64/bin", "MinGW64/bin", "msys64/mingw64/bin", "msys64/ucrt64/bin"};
        int prefix_subdirs_count = sizeof(prefix_subdirs) / sizeof(prefix_subdirs[0]);
        for (int i = 0; i < prefix_subdirs_count; i++) {
            char dir[PATH_BUF * 2];
            snprintf(dir, sizeof(dir), "%s/%s", drive_c, prefix_subdirs[i]);
            if (wine_bin_dir_probe(dir, name, out, out_size)) return true;
        }
    }
    return false;
}
bool wine_tool_path(const char* name, char* out, size_t out_size) {
    if (wine_bin_dir[0] != '\0') {
        char candidate[PATH_BUF * 2];
        snprintf(candidate, sizeof(candidate), "%s/%s.exe", wine_bin_dir, name);
        if (path_exists(candidate)) {
            snprintf(out, out_size, "%s", candidate);
            return true;
        }
    }
    char dir[PATH_BUF];
    if (!wine_bin_dir_detect(name, dir, sizeof(dir))) {
        nob_log(NOB_WARNING, "%s.exe was not found, set WIN_TOOLCHAIN_BIN to the toolchain bin directory", name);
        snprintf(out, out_size, "%s.exe", name);
        return false;
    }
    snprintf(wine_bin_dir, sizeof(wine_bin_dir), "%s", dir);
    nob_log(NOB_INFO, "Windows toolchain bin: %s", wine_bin_dir);
    wine_export_bin_dir(wine_bin_dir);
    snprintf(out, out_size, "%s/%s.exe", wine_bin_dir, name);
    return true;
}
bool wine_toolchain_ready(void) {
    static int cached = -1;
    if (cached >= 0) return cached != 0;
    cached = 0;
    char cmd[PATH_BUF * 2];
    char raw[512];
    snprintf(cmd, sizeof(cmd), "%s --version %s", wine_program(), HOST_STDERR_NULL);
    if (!run_capture(cmd, raw, sizeof(raw))) {
        nob_log(NOB_WARNING, "wine is not available: %s", wine_program());
        return false;
    }
    char gxx[PATH_BUF];
    if (!wine_tool_path("g++", gxx, sizeof(gxx))) return false;
    snprintf(cmd, sizeof(cmd), "%s \"%s\" -dumpversion %s", wine_program(), gxx, HOST_STDERR_NULL);
    if (!run_capture(cmd, raw, sizeof(raw))) {
        nob_log(NOB_WARNING, "Windows g++ was not started via wine: %s", gxx);
        return false;
    }
    nob_log(NOB_INFO, "Windows toolchain via wine: %s (g++ %s)", gxx, raw);
    cached = 1;
    return true;
}
#endif
#ifdef _WIN32
bool derive_toolchain_root(char* out, size_t out_size) {
    char cmd[256];
    char raw[PATH_BUF];
    snprintf(cmd, sizeof(cmd), "g++ -print-sysroot 2>NUL");
    if (run_capture(cmd, raw, sizeof(raw))) {
        char normalized[PATH_BUF];
        normalize_path(raw, normalized, sizeof(normalized));
        strip_trailing_slashes(normalized);
        if (normalized[0] != '\0' && path_exists(normalized)) {
            snprintf(out, out_size, "%s", normalized);
            return true;
        }
    }
    snprintf(cmd, sizeof(cmd), "g++ -print-search-dirs 2>NUL");
    if (!run_capture(cmd, raw, sizeof(raw))) return false;
    char* line = raw;
    while (*line) {
        char* eol = strchr(line, '\n');
        size_t line_len = eol ? (size_t)(eol - line) : strlen(line);
        if (line_len > 8 && strncmp(line, "install: ", 9) == 0) {
            char value[PATH_BUF];
            if (line_len - 9 >= sizeof(value)) line_len = sizeof(value) + 8;
            memcpy(value, line + 9, line_len - 9);
            value[line_len - 9] = '\0';
            char normalized[PATH_BUF];
            normalize_path(value, normalized, sizeof(normalized));
            strip_trailing_slashes(normalized);
            char* marker = strstr(normalized, "/lib/gcc/");
            if (marker) *marker = '\0';
            if (normalized[0] != '\0' && path_exists(normalized)) {
                snprintf(out, out_size, "%s", normalized);
                return true;
            }
        }
        if (!eol) break;
        line = eol + 1;
    }
    return false;
}
#else
bool derive_toolchain_root(char* out, size_t out_size) {
    if (!wine_windows_enabled() || !wine_toolchain_ready()) return false;
    char gxx[PATH_BUF];
    wine_tool_path("g++", gxx, sizeof(gxx));
    char cmd[PATH_BUF * 2];
    char raw[PATH_BUF];
    snprintf(cmd, sizeof(cmd), "%s \"%s\" -print-sysroot %s", wine_program(), gxx, HOST_STDERR_NULL);
    if (run_capture(cmd, raw, sizeof(raw))) {
        char host_root[PATH_BUF];
        convert_from_win_path(raw, host_root, sizeof(host_root));
        strip_trailing_slashes(host_root);
        if (host_root[0] != '\0' && path_exists(host_root)) {
            snprintf(out, out_size, "%s", host_root);
            return true;
        }
    }
    snprintf(cmd, sizeof(cmd), "%s \"%s\" -print-search-dirs %s", wine_program(), gxx, HOST_STDERR_NULL);
    if (!run_capture(cmd, raw, sizeof(raw))) return false;
    char* line = raw;
    while (*line) {
        char* eol = strchr(line, '\n');
        size_t line_len = eol ? (size_t)(eol - line) : strlen(line);
        while (line_len > 0 && line[line_len - 1] == '\r') line_len--;
        if (line_len > 8 && strncmp(line, "install: ", 9) == 0) {
            char value[PATH_BUF];
            if (line_len - 9 >= sizeof(value)) line_len = sizeof(value) + 8;
            memcpy(value, line + 9, line_len - 9);
            value[line_len - 9] = '\0';
            char host_root[PATH_BUF];
            convert_from_win_path(value, host_root, sizeof(host_root));
            strip_trailing_slashes(host_root);
            char* marker = strstr(host_root, "/lib/gcc/");
            if (marker) *marker = '\0';
            if (host_root[0] != '\0' && path_exists(host_root)) {
                snprintf(out, out_size, "%s", host_root);
                return true;
            }
        }
        if (!eol) break;
        line = eol + 1;
    }
    return false;
}
#endif
void flagset_reset(FlagSet* fs) {
    fs->buffer_used = 0;
    fs->count = 0;
}
bool flagset_push(FlagSet* fs, const char* token, size_t len) {
    if (len == 0) return true;
    if (fs->count >= MAX_EXTRA_FLAGS) return false;
    if (fs->buffer_used + len + 1 > sizeof(fs->buffer)) return false;
    char* dst = fs->buffer + fs->buffer_used;
    memcpy(dst, token, len);
    dst[len] = '\0';
    fs->buffer_used += len + 1;
    fs->args[fs->count++] = dst;
    return true;
}
bool flagset_append_tokens(FlagSet* fs, const char* data, size_t size) {
    const char* start = NULL;
    for (size_t i = 0; i <= size; i++) {
        char c = (i < size) ? data[i] : '\0';
        bool separator = (c == '\0') || isspace((unsigned char)c);
        if (!separator) {
            if (!start) start = data + i;
        } else if (start) {
            if (!flagset_push(fs, start, (size_t)((data + i) - start))) return false;
            start = NULL;
        }
    }
    return true;
}
bool flagset_tokenize(FlagSet* fs, const char* data, size_t size) {
    flagset_reset(fs);
    if (!flagset_append_tokens(fs, data, size)) return false;
    return fs->count > 0;
}
void flagset_drop_token(FlagSet* fs, const char* token) {
    size_t w = 0;
    for (size_t i = 0; i < fs->count; i++) {
        if (strcmp(fs->args[i], token) == 0) continue;
        fs->args[w++] = fs->args[i];
    }
    fs->count = w;
}
bool flagset_has(const FlagSet* fs, const char* token) {
    for (size_t i = 0; i < fs->count; i++) if (strcmp(fs->args[i], token) == 0) return true;
    return false;
}
bool flagset_add(FlagSet* fs, const char* fmt, const char* value) {
    char tmp[PATH_BUF];
    snprintf(tmp, sizeof(tmp), fmt, value);
    return flagset_push(fs, tmp, strlen(tmp));
}
const char* flagset_describe(const FlagSet* fs) {
    static char description[EXTRA_BUFFER_SIZE];
    size_t used = 0;
    description[0] = '\0';
    for (size_t i = 0; i < fs->count; i++) {
        size_t len = strlen(fs->args[i]);
        if (used + len + 2 > sizeof(description)) break;
        memcpy(description + used, fs->args[i], len);
        used += len;
        description[used++] = ' ';
        description[used] = '\0';
    }
    if (used > 0) description[used - 1] = '\0';
    return description;
}
bool lib_token_name(const char* tok, char* out, size_t out_size) {
    if (tok[0] != '-' || tok[1] != 'l' || tok[2] == '\0') return false;
    size_t len = strlen(tok + 2);
    if (len == 0 || len >= out_size) return false;
    for (size_t i = 0; i < len; i++) {
        unsigned char c = (unsigned char) tok[2 + i];
        if (!(isalnum(c) || c == '_' || c == '+' || c == '.')) return false;
    }
    memcpy(out, tok + 2, len);
    out[len] = '\0';
    return true;
}
bool forced_dynamic_lib(const char* name) {
    const char* names[] = {"m", "pthread", "dl", "rt", "c", "stdc++", "gcc", "gcc_s", "GL", "EGL", "GLESv2", "asound"};
    int names_count = sizeof(names) / sizeof(names[0]);
    for (int i = 0; i < names_count; i++) if (strcmp(name, names[i]) == 0) return true;
    return false;
}
bool parse_pkg_config_output(const char* raw, FlagSet* cflags, FlagSet* libs) {
    const char* start = NULL;
    size_t size = strlen(raw);
    for (size_t i = 0; i <= size; i++) {
        char c = (i < size) ? raw[i] : '\0';
        bool separator = (c == '\0') || isspace((unsigned char)c);
        if (!separator) {
            if (!start) start = raw + i;
        } else if (start) {
            size_t len = (size_t)((raw + i) - start);
            if (len > 0) {
                FlagSet* target = libs;
                if (start[0] == '-' && len > 1) {
                    if (start[1] == 'I' || start[1] == 'D' || start[1] == 'U') target = cflags;
                    else if (start[1] == 'l' || start[1] == 'L' || start[1] == 'W') target = libs;
                    else if (len == 8 && strncmp(start, "-pthread", 8) == 0) target = libs;
                    else target = cflags;
                }
                if (!flagset_push(target, start, len)) return false;
            }
            start = NULL;
        }
    }
    return cflags->count > 0 || libs->count > 0;
}
bool query_pkg_config_static(const char* packages, FlagSet* cflags, FlagSet* libs) {
    char cmd[PATH_BUF];
    char raw[8192];
    flagset_reset(cflags);
    flagset_reset(libs);
#ifdef _WIN32
    snprintf(cmd, sizeof(cmd), "wsl env PKG_CONFIG_PATH=/usr/local/lib/pkgconfig pkg-config --static --cflags --libs %s %s", packages, HOST_STDERR_NULL);
#else
    snprintf(cmd, sizeof(cmd), "env PKG_CONFIG_PATH=\"/usr/local/lib/pkgconfig${PKG_CONFIG_PATH:+:$PKG_CONFIG_PATH}\" pkg-config --static --cflags --libs %s %s", packages, HOST_STDERR_NULL);
#endif
    if (!run_capture(cmd, raw, sizeof(raw))) return false;
    if (!parse_pkg_config_output(raw, cflags, libs)) return false;
    return libs->count > 0;
}
bool write_static_probe_script(const char* path) {
    FILE* f = fopen(path, "wb");
    if (!f) return false;
    fputs("#!/bin/sh\nD=\"\"\nwhile [ \"$1\" != \"--\" ]; do D=\"$D $1\"; shift; done\nshift\nfor l in \"$@\"; do\n  for d in $D; do\n    if [ -f \"$d/lib$l.a\" ]; then echo \"$l\"; break; fi\n  done\ndone\n", f);
    fclose(f);
    return true;
}
bool probe_static_libs(const char* names, size_t names_count, size_t stride, const FlagSet* dirs, FlagSet* available) {
    flagset_reset(available);
    if (names_count == 0) return true;
    if (!write_static_probe_script("static_probe.sh")) return false;
    char cmd[8192];
    size_t used = 0;
    int n;
#ifdef _WIN32
    char cwd[PATH_BUF];
    cwd[0] = '\0';
    HOST_GETCWD(cwd, sizeof(cwd));
    char wsl_script[PATH_BUF];
    convert_to_wsl_path(cwd, wsl_script, sizeof(wsl_script), "static_probe.sh");
    n = snprintf(cmd + used, sizeof(cmd) - used, "wsl sh \"%s\"", wsl_script);
#else
    n = snprintf(cmd + used, sizeof(cmd) - used, "sh \"./static_probe.sh\"");
#endif
    if (n < 0 || (size_t) n >= sizeof(cmd) - used) return false;
    used += (size_t) n;
    for (size_t i = 0; i < dirs->count; i++) {
        const char* tok = dirs->args[i];
        const char* dir = (tok[0] == '-' && tok[1] == 'L') ? tok + 2 : tok;
        n = snprintf(cmd + used, sizeof(cmd) - used, " \"%s\"", dir);
        if (n < 0 || (size_t) n >= sizeof(cmd) - used) return false;
        used += (size_t) n;
    }
    n = snprintf(cmd + used, sizeof(cmd) - used, " --");
    if (n < 0 || (size_t) n >= sizeof(cmd) - used) return false;
    used += (size_t) n;
    for (size_t i = 0; i < names_count; i++) {
        n = snprintf(cmd + used, sizeof(cmd) - used, " %.*s", (int) (PC_NAME_LEN - 1), names + i * stride);
        if (n < 0 || (size_t) n >= sizeof(cmd) - used) return false;
        used += (size_t) n;
    }
    n = snprintf(cmd + used, sizeof(cmd) - used, " %s", HOST_STDERR_NULL);
    char raw[8192];
    if (!run_capture(cmd, raw, sizeof(raw))) return false;
    return flagset_append_tokens(available, raw, strlen(raw));
}
bool collect_probe_names(const FlagSet* group, char names[][PC_NAME_LEN], size_t* names_count) {
    for (size_t i = 0; i < group->count; i++) {
        char name[PC_NAME_LEN];
        if (!lib_token_name(group->args[i], name, sizeof(name))) continue;
        if (forced_dynamic_lib(name)) continue;
        bool dup = false;
        for (size_t k = 0; k < *names_count; k++) {
            if (strcmp(names[k], name) == 0) { dup = true; break; }
        }
        if (dup) continue;
        if (*names_count >= MAX_PROBE_NAMES) return false;
        snprintf(names[*names_count], PC_NAME_LEN, "%s", name);
        (*names_count)++;
    }
    return true;
}
bool group_can_be_static(const FlagSet* group, const FlagSet* available) {
    for (size_t i = 0; i < group->count; i++) {
        char name[PC_NAME_LEN];
        if (!lib_token_name(group->args[i], name, sizeof(name))) continue;
        if (forced_dynamic_lib(name)) continue;
        if (!flagset_has(available, name)) return false;
    }
    return true;
}
bool collect_search_dirs(const FlagSet* groups[], int groups_count, FlagSet* dirs) {
    if (!flagset_add(dirs, "-L%s", "/usr/local/lib")) return false;
    if (!flagset_add(dirs, "-L%s", "/usr/lib/x86_64-linux-gnu")) return false;
    for (int g = 0; g < groups_count; g++) {
        const FlagSet* group = groups[g];
        for (size_t i = 0; i < group->count; i++) {
            const char* tok = group->args[i];
            if (!(tok[0] == '-' && tok[1] == 'L' && tok[2] != '\0')) continue;
            if (!flagset_has(dirs, tok)) if (!flagset_push(dirs, tok, strlen(tok))) return false;
        }
    }
    return true;
}
bool append_libs_to_sets(const FlagSet* source, bool allow_static, FlagSet* paths, FlagSet* static_libs, FlagSet* dynamic_libs) {
    for (size_t i = 0; i < source->count; i++) {
        const char* token = source->args[i];
        if (!token || !*token) continue;
        char name[PC_NAME_LEN];
        if (lib_token_name(token, name, sizeof(name))) {
            FlagSet* target = (allow_static && !forced_dynamic_lib(name)) ? static_libs : dynamic_libs;
            if (!flagset_has(target, token)) if (!flagset_push(target, token, strlen(token))) return false;
        } else if (token[0] == '-' && token[1] == 'L') {
            if (!flagset_has(paths, token)) if (!flagset_push(paths, token, strlen(token))) return false;
        } else if (strcmp(token, "-Wl,--start-group") == 0 || strcmp(token, "-Wl,--end-group") == 0) {
            continue;
        } else if (token[0] == '-' && token[1] == 'W' && token[2] == 'l') {
            if (strstr(token, "-Bstatic") || strstr(token, "-Bdynamic")) continue;
            if (!flagset_has(dynamic_libs, token)) if (!flagset_push(dynamic_libs, token, strlen(token))) return false;
        } else {
            if (!flagset_has(dynamic_libs, token)) if (!flagset_push(dynamic_libs, token, strlen(token))) return false;
        }
    }
    return true;
}
bool ensure_dynamic_core(FlagSet* dynamic_libs) {
    const char* core[] = {"-lGL", "-lasound", "-lm", "-lpthread", "-ldl", "-lrt"};
    int core_count = sizeof(core) / sizeof(core[0]);
    for (int i = 0; i < core_count; i++) {
        if (!flagset_has(dynamic_libs, core[i])) {
            if (!flagset_push(dynamic_libs, core[i], strlen(core[i]))) return false;
        }
    }
    return true;
}
bool merge_cflags(const FlagSet* source, FlagSet* dest) {
    for (size_t i = 0; i < source->count; i++) {
        if (!flagset_has(dest, source->args[i])) {
            if (!flagset_push(dest, source->args[i], strlen(source->args[i]))) return false;
        }
    }
    return true;
}
bool assemble_linux_flags(FlagSet* cflags, FlagSet* paths, FlagSet* static_libs, FlagSet* dynamic_libs) {
    static PkgFlags avif;
    static PkgFlags webp;
    static PkgFlags x11;
    static FlagSet available;
    FlagSet raylib_libs = {0};
    FlagSet dirs = {0};
    char names[MAX_PROBE_NAMES][PC_NAME_LEN];
    size_t names_count = 0;
    if (!flagset_push(&raylib_libs, "-lraylib", strlen("-lraylib"))) return false;
    bool avif_ok = query_pkg_config_static("libavif", &avif.cflags, &avif.libs);
    bool webp_ok = query_pkg_config_static("libwebp", &webp.cflags, &webp.libs);
    bool x11_ok = query_pkg_config_static("x11 xrandr xi xcursor xinerama xxf86vm", &x11.cflags, &x11.libs);
    if (!avif_ok) {
        nob_log(NOB_WARNING, "pkg-config --static libavif failed, using explicit -lavif -ldav1d");
        flagset_reset(&avif.libs);
        if (!flagset_append_tokens(&avif.libs, "-lavif -ldav1d", strlen("-lavif -ldav1d"))) return false;
    }
    if (!webp_ok) {
        nob_log(NOB_WARNING, "pkg-config --static libwebp failed, using explicit -lwebp");
        flagset_reset(&webp.libs);
        if (!flagset_append_tokens(&webp.libs, "-lwebp", strlen("-lwebp"))) return false;
    }
    if (!x11_ok) {
        nob_log(NOB_WARNING, "pkg-config --static x11 failed, using explicit X11 link list");
        flagset_reset(&x11.libs);
        const char* fb = "-lX11 -lXrandr -lXi -lXcursor -lXinerama -lXxf86vm";
        if (!flagset_append_tokens(&x11.libs, fb, strlen(fb))) return false;
    }
    flagset_drop_token(&avif.cflags, "-DAVIF_DLL");
    flagset_drop_token(&avif.cflags, "-DAVIF_DLL=1");
    if (!collect_probe_names(&raylib_libs, names, &names_count)) return false;
    if (!collect_probe_names(&avif.libs, names, &names_count)) return false;
    if (!collect_probe_names(&webp.libs, names, &names_count)) return false;
    if (!collect_probe_names(&x11.libs, names, &names_count)) return false;
    const FlagSet* groups[4] = {&raylib_libs, &avif.libs, &webp.libs, &x11.libs};
    if (!collect_search_dirs(groups, 4, &dirs)) return false;
    if (!probe_static_libs((const char*) names, names_count, PC_NAME_LEN, &dirs, &available)) {
        nob_log(NOB_WARNING, "static archive probe failed, non-core libraries will be linked dynamically");
    }
    for (size_t i = 0; i < dirs.count; i++) {
        if (!flagset_has(paths, dirs.args[i])) if (!flagset_push(paths, dirs.args[i], strlen(dirs.args[i]))) return false;
    }
    if (!merge_cflags(&avif.cflags, cflags)) return false;
    if (!merge_cflags(&webp.cflags, cflags)) return false;
    if (!merge_cflags(&x11.cflags, cflags)) return false;
    const char* groups_names[4] = {"raylib", "libavif", "libwebp", "x11"};
    for (int g = 0; g < 4; g++) {
        bool is_static = group_can_be_static(groups[g], &available);
        if (!is_static) nob_log(NOB_WARNING, "%s: static archives are not all available, linking this group dynamically", groups_names[g]);
        if (!append_libs_to_sets(groups[g], is_static, paths, static_libs, dynamic_libs)) return false;
    }
    if (!ensure_dynamic_core(dynamic_libs)) return false;
    return true;
}
void pc_context_init(PcContext* ctx, const char* root) {
    ctx->dirs_count = 0;
    ctx->root = root;
}
void pc_add_dir(PcContext* ctx, const char* dir) {
    if (ctx->dirs_count >= PC_MAX_DIRS) return;
    if (!dir || !*dir) return;
    if (!path_exists(dir)) return;
    ctx->dirs[ctx->dirs_count++] = dir;
}
void pc_add_dir_copy(PcContext* ctx, char store[][PATH_BUF], size_t* store_count, const char* dir) {
    if (ctx->dirs_count >= PC_MAX_DIRS) return;
    if (*store_count >= PC_MAX_DIRS) return;
    if (!dir || !*dir) return;
    if (!path_exists(dir)) return;
    snprintf(store[*store_count], PATH_BUF, "%s", dir);
    ctx->dirs[ctx->dirs_count++] = store[*store_count];
    (*store_count)++;
}
bool pc_locate(const PcContext* ctx, const char* name, char* out, size_t out_size) {
    for (size_t i = 0; i < ctx->dirs_count; i++) {
        snprintf(out, out_size, "%s/%s.pc", ctx->dirs[i], name);
        if (path_exists(out)) return true;
    }
    return false;
}
void pc_map_prefix(const PcContext* ctx, char* str, size_t str_size) {
    if (!ctx->root || !*ctx->root) return;
    const char* aliases[] = {"/ucrt64", "/mingw64", "/clang64", "/msys64"};
    int aliases_count = sizeof(aliases) / sizeof(aliases[0]);
    for (int i = 0; i < aliases_count; i++) {
        char* hit = strstr(str, aliases[i]);
        if (!hit) continue;
        size_t alias_len = strlen(aliases[i]);
        if (alias_len > 0 && hit[alias_len] != '/' && hit[alias_len] != '\0') continue;
        size_t head = (size_t)(hit - str);
        size_t tail_len = strlen(hit + alias_len);
        size_t root_len = strlen(ctx->root);
        if (head + root_len + tail_len + 1 > str_size) return;
        memmove(str + head + root_len, hit + alias_len, tail_len + 1);
        memcpy(str + head, ctx->root, root_len);
        return;
    }
}
const char* pc_get_var(const PcFile* pc, const char* name, size_t name_len) {
    for (size_t i = 0; i < pc->vars_count; i++) {
        if (strlen(pc->vars[i].name) == name_len && strncmp(pc->vars[i].name, name, name_len) == 0) {
            return pc->vars[i].value;
        }
    }
    return NULL;
}
bool pc_expand_impl(const PcFile* pc, const char* src, char* dst, size_t dst_size, int depth) {
    if (depth > 8) return false;
    size_t used = 0;
    const char* p = src;
    while (*p) {
        if (p[0] == '$' && p[1] == '{') {
            const char* close = strchr(p + 2, '}');
            if (!close) {
                if (used + 1 >= dst_size) return false;
                dst[used++] = *p++;
                continue;
            }
            const char* var = pc_get_var(pc, p + 2, (size_t)(close - (p + 2)));
            if (!var) {
                size_t lit_len = (size_t)((close + 1) - p);
                if (used + lit_len >= dst_size) return false;
                memcpy(dst + used, p, lit_len);
                used += lit_len;
                p = close + 1;
                continue;
            }
            char inner[PC_VAL_LEN];
            if (!pc_expand_impl(pc, var, inner, sizeof(inner), depth + 1)) return false;
            size_t inner_len = strlen(inner);
            if (used + inner_len >= dst_size) return false;
            memcpy(dst + used, inner, inner_len);
            used += inner_len;
            p = close + 1;
            continue;
        }
        if (used + 1 >= dst_size) return false;
        dst[used++] = *p++;
    }
    dst[used] = '\0';
    return true;
}
bool pc_expand(const PcContext* ctx, const PcFile* pc, const char* src, char* dst, size_t dst_size) {
    if (!pc_expand_impl(pc, src, dst, dst_size, 0)) return false;
    pc_map_prefix(ctx, dst, dst_size);
    return true;
}
bool pc_parse(const char* path, PcFile* pc) {
    Nob_String_Builder sb = {0};
    if (!nob_read_entire_file(path, &sb)) return false;
    memset(pc, 0, sizeof(*pc));
    const char* cursor = sb.items;
    const char* end = sb.items + sb.count;
    while (cursor < end) {
        const char* line_end = cursor;
        while (line_end < end && *line_end != '\n' && *line_end != '\r') line_end++;
        const char* cont_end = line_end;
        while (cont_end + 1 < end && cont_end[0] == '\\') {
            cont_end++;
            while (cont_end < end && *cont_end != '\n' && *cont_end != '\r') cont_end++;
            line_end = cont_end;
        }
        size_t line_len = (size_t)(line_end - cursor);
        char raw[PC_VAL_LEN * 2];
        if (line_len >= sizeof(raw)) line_len = sizeof(raw) - 1;
        memcpy(raw, cursor, line_len);
        raw[line_len] = '\0';
        cursor = (line_end < end) ? line_end + 1 : end;
        {
            char* w = raw;
            for (char* r = raw; *r; r++) {
                if (*r == '\\' && (r[1] == '\n' || r[1] == '\r')) { r++; continue; }
                *w++ = *r;
            }
            *w = '\0';
        }
        char* eq = strchr(raw, '=');
        char* colon = strchr(raw, ':');
        if (eq && (!colon || eq < colon)) {
            *eq = '\0';
            char* name = raw;
            char* value = eq + 1;
            while (*name == ' ' || *name == '\t') name++;
            char* ne = name + strlen(name);
            while (ne > name && (ne[-1] == ' ' || ne[-1] == '\t')) ne--;
            *ne = '\0';
            while (*value == ' ' || *value == '\t') value++;
            char* ve = value + strlen(value);
            while (ve > value && (ve[-1] == ' ' || ve[-1] == '\t' || ve[-1] == '\r')) ve--;
            *ve = '\0';
            if (pc->vars_count < PC_MAX_VARS && strlen(name) < PC_NAME_LEN) {
                snprintf(pc->vars[pc->vars_count].name, PC_NAME_LEN, "%s", name);
                snprintf(pc->vars[pc->vars_count].value, PC_VAL_LEN, "%s", value);
                pc->vars_count++;
            }
        } else if (colon) {
            *colon = '\0';
            char* key = raw;
            char* value = colon + 1;
            while (*key == ' ' || *key == '\t') key++;
            char* ke = key + strlen(key);
            while (ke > key && (ke[-1] == ' ' || ke[-1] == '\t')) ke--;
            *ke = '\0';
            while (*value == ' ' || *value == '\t') value++;
            char* ve = value + strlen(value);
            while (ve > value && (ve[-1] == ' ' || ve[-1] == '\t' || ve[-1] == '\r')) ve--;
            *ve = '\0';
            if (pc->fields_count < PC_MAX_FIELDS && strlen(key) < PC_KEY_LEN) {
                snprintf(pc->fields[pc->fields_count].key, PC_KEY_LEN, "%s", key);
                snprintf(pc->fields[pc->fields_count].value, PC_VAL_LEN, "%s", value);
                pc->fields_count++;
            }
        }
    }
    nob_sb_free(sb);
    return true;
}
const char* pc_get_field(const PcFile* pc, const char* key) {
    for (size_t i = 0; i < pc->fields_count; i++) {
        if (nocase_strcmp(pc->fields[i].key, key) == 0) return pc->fields[i].value;
    }
    return NULL;
}
bool pc_collect(const char* name, const PcContext* ctx, char visited[][PC_NAME_LEN], size_t* visited_count, FlagSet* cflags, FlagSet* libs);
bool pc_collect_list(const char* list_value, const PcContext* ctx, char visited[][PC_NAME_LEN], size_t* visited_count, FlagSet* cflags, FlagSet* libs) {
    const char* p = list_value;
    while (*p) {
        while (*p == ' ' || *p == '\t' || *p == ',') p++;
        if (!*p) break;
        const char* start = p;
        while (*p && *p != ' ' && *p != '\t' && *p != ',') p++;
        size_t len = (size_t)(p - start);
        char dep[PC_NAME_LEN];
        if (len >= sizeof(dep)) len = sizeof(dep) - 1;
        memcpy(dep, start, len);
        dep[len] = '\0';
        char* cut = dep;
        while (*cut && *cut != ' ' && *cut != '\t' && *cut != '<' && *cut != '>' && *cut != '=') cut++;
        *cut = '\0';
        if (!*dep) continue;
        if (!pc_collect(dep, ctx, visited, visited_count, cflags, libs)) return false;
    }
    return true;
}
bool pc_collect(const char* name, const PcContext* ctx, char visited[][PC_NAME_LEN], size_t* visited_count, FlagSet* cflags, FlagSet* libs) {
    for (size_t i = 0; i < *visited_count; i++) {
        if (strcmp(visited[i], name) == 0) return true;
    }
    if (*visited_count >= PC_MAX_VISITED) return false;
    snprintf(visited[*visited_count], PC_NAME_LEN, "%s", name);
    (*visited_count)++;
    char pc_path[PATH_BUF];
    if (!pc_locate(ctx, name, pc_path, sizeof(pc_path))) {
        nob_log(NOB_WARNING, "pkg-config file not found for %s", name);
        return true;
    }
    PcFile pc;
    if (!pc_parse(pc_path, &pc)) {
        nob_log(NOB_WARNING, "failed to parse %s", pc_path);
        return true;
    }
    const char* requires = pc_get_field(&pc, "Requires");
    const char* requires_private = pc_get_field(&pc, "Requires.private");
    if (requires && *requires) {
        char expanded[PC_VAL_LEN];
        if (pc_expand(ctx, &pc, requires, expanded, sizeof(expanded))) {
            if (!pc_collect_list(expanded, ctx, visited, visited_count, cflags, libs)) return false;
        }
    }
    if (requires_private && *requires_private) {
        char expanded[PC_VAL_LEN];
        if (pc_expand(ctx, &pc, requires_private, expanded, sizeof(expanded))) {
            if (!pc_collect_list(expanded, ctx, visited, visited_count, cflags, libs)) return false;
        }
    }
    const char* field_names[] = {"Cflags", "Libs", "Libs.private"};
    for (int f = 0; f < 3; f++) {
        const char* raw_value = pc_get_field(&pc, field_names[f]);
        if (!raw_value || !*raw_value) continue;
        char expanded[PC_VAL_LEN];
        if (!pc_expand(ctx, &pc, raw_value, expanded, sizeof(expanded))) continue;
        FlagSet* target = (f == 0) ? cflags : libs;
        if (!flagset_append_tokens(target, expanded, strlen(expanded))) return false;
    }
    return true;
}
bool finalize_libs(FlagSet* libs) {
    if (!flagset_has(libs, "-Wl,--start-group")) {
        size_t insert_at = 0;
        while (insert_at < libs->count && libs->args[insert_at][0] == '-' && libs->args[insert_at][1] == 'L') insert_at++;
        FlagSet rebuilt = {0};
        for (size_t i = 0; i < insert_at; i++) {
            if (!flagset_push(&rebuilt, libs->args[i], strlen(libs->args[i]))) return false;
        }
        if (!flagset_push(&rebuilt, "-Wl,--start-group", strlen("-Wl,--start-group"))) return false;
        FlagSet dedup = {0};
        for (size_t i = insert_at; i < libs->count; i++) {
            const char* tok = libs->args[i];
            if (tok[0] == '-' && tok[1] == 'l') {
                if (flagset_has(&dedup, tok)) continue;
                if (!flagset_push(&dedup, tok, strlen(tok))) return false;
            }
        }
        for (size_t i = insert_at; i < libs->count; i++) {
            const char* tok = libs->args[i];
            if (tok[0] == '-' && tok[1] == 'l') continue;
            if (!flagset_push(&rebuilt, tok, strlen(tok))) return false;
        }
        for (size_t i = 0; i < dedup.count; i++) {
            if (!flagset_push(&rebuilt, dedup.args[i], strlen(dedup.args[i]))) return false;
        }
        if (!flagset_push(&rebuilt, "-Wl,--end-group", strlen("-Wl,--end-group"))) return false;
        *libs = rebuilt;
    }
    const char* runtime[] = {"-lwinpthread", "-lm"};
    for (int i = 0; i < 2; i++) {
        if (!flagset_has(libs, runtime[i])) {
            if (!flagset_push(libs, runtime[i], strlen(runtime[i]))) return false;
        }
    }
    return true;
}
bool avif_lib_present(const FlagSet* libs, const char* root) {
    for (size_t i = 0; i < libs->count; i++) {
        const char* tok = libs->args[i];
        if (!(tok[0] == '-' && tok[1] == 'L')) continue;
        char dir[PATH_BUF];
        snprintf(dir, sizeof(dir), "%s", tok + 2);
        char probe[PATH_BUF];
        snprintf(probe, sizeof(probe), "%s/libavif.a", dir);
        if (path_exists(probe)) return true;
        if (root && *root) {
            snprintf(probe, sizeof(probe), "%s%s", dir, root);
            if (path_exists(probe)) return true;
        }
    }
    return false;
}
bool apply_fallback_win(FlagSet* cflags, FlagSet* libs, const char* root, const char* inc_dir, const char* lib_dir) {
    const char* override_libs = getenv("AVIF_LIBS");
    const char* override_cflags = getenv("AVIF_CFLAGS");
    if (override_libs && *override_libs) {
        flagset_reset(libs);
        if (!flagset_append_tokens(libs, override_libs, strlen(override_libs))) return false;
    }
    if (override_cflags && *override_cflags) {
        flagset_reset(cflags);
        if (!flagset_append_tokens(cflags, override_cflags, strlen(override_cflags))) return false;
    }
    if (override_libs && *override_libs) return true;
    char candidate[PATH_BUF];
    const char* found_dir = NULL;
    if (lib_dir && *lib_dir) {
        snprintf(candidate, sizeof(candidate), "%s/libavif.a", lib_dir);
        if (path_exists(candidate)) found_dir = lib_dir;
    }
    const char* probes[] = {"D:/A/avif/lib", "C:/A/avif/lib", "C:/A/MinGW64/lib", "D:/A/mingw64/lib"};
    for (int i = 0; i < 4 && !found_dir; i++) {
        snprintf(candidate, sizeof(candidate), "%s/libavif.a", probes[i]);
        if (path_exists(candidate)) found_dir = probes[i];
    }
    if (root && *root) {
        snprintf(candidate, sizeof(candidate), "%s/lib/libavif.a", root);
        if (path_exists(candidate)) found_dir = candidate;
    }
    flagset_reset(libs);
    if (found_dir) {
        char dir_copy[PATH_BUF];
        snprintf(dir_copy, sizeof(dir_copy), "%s", found_dir);
        char* slash = strrchr(dir_copy, '/');
        if (slash) *slash = '\0';
        if (!flagset_add(libs, "-L%s", dir_copy)) return false;
    } else {
        nob_log(NOB_ERROR, "libavif.a was not found; set AVIF_ROOT or AVIF_LIBS");
    }
    if (!flagset_push(libs, "-lavif", strlen("-lavif"))) return false;
    const char* extra = env_or_default("AVIF_LIBS_EXTRA", "-ldav1d -lwinpthread -lm");
    if (!flagset_append_tokens(libs, extra, strlen(extra))) return false;
    if (inc_dir && *inc_dir && cflags->count == 0) {
        if (!flagset_add(cflags, "-I%s", inc_dir)) return false;
    }
    return true;
}
bool resolve_avif_flags_win(FlagSet* cflags, FlagSet* libs) {
    char detected[PATH_BUF];
    detected[0] = '\0';
    bool detected_ok = derive_toolchain_root(detected, sizeof(detected));
    const char* root = env_or_default("AVIF_PC_ROOT", detected_ok ? detected : "");
    if (detected_ok) nob_log(NOB_INFO, "Toolchain root: %s", detected);
    else nob_log(NOB_WARNING, "Could not detect toolchain root via g++");
    char inc_dir[PATH_BUF];
    char lib_dir[PATH_BUF];
    inc_dir[0] = '\0';
    lib_dir[0] = '\0';
    if (root && *root) {
        snprintf(inc_dir, sizeof(inc_dir), "%s/include", root);
        snprintf(lib_dir, sizeof(lib_dir), "%s/lib", root);
    }
    const char* avif_root = env_or_default("AVIF_ROOT", "");
    PcContext ctx;
    pc_context_init(&ctx, root);
    char dir_store[PC_MAX_DIRS][PATH_BUF];
    size_t dir_store_count = 0;
    char env_dirs[PATH_BUF];
    env_dirs[0] = '\0';
    const char* env_path = getenv("AVIF_PC_PATH");
#ifdef _WIN32
    if (!env_path || !*env_path) env_path = getenv("PKG_CONFIG_PATH");
#endif
    if (env_path && *env_path) {
        snprintf(env_dirs, sizeof(env_dirs), "%s", env_path);
        char* p = env_dirs;
        while (*p) {
            if (*p == ';') *p = ':';
            p++;
        }
        char* cursor = env_dirs;
        while (*cursor) {
            char* sep = strchr(cursor, ':');
            size_t len = sep ? (size_t)(sep - cursor) : strlen(cursor);
            if (len > 0 && len < PATH_BUF) {
                char dir[PATH_BUF];
                memcpy(dir, cursor, len);
                dir[len] = '\0';
                pc_add_dir_copy(&ctx, dir_store, &dir_store_count, dir);
            }
            if (!sep) break;
            cursor = sep + 1;
        }
    }
    if (avif_root && *avif_root) {
        char buf[PATH_BUF];
        snprintf(buf, sizeof(buf), "%s/lib/pkgconfig", avif_root);
        pc_add_dir_copy(&ctx, dir_store, &dir_store_count, buf);
        snprintf(buf, sizeof(buf), "%s/share/pkgconfig", avif_root);
        pc_add_dir_copy(&ctx, dir_store, &dir_store_count, buf);
        snprintf(buf, sizeof(buf), "%s/lib", avif_root);
        pc_add_dir_copy(&ctx, dir_store, &dir_store_count, buf);
    }
    if (root && *root) {
        char buf[PATH_BUF];
        snprintf(buf, sizeof(buf), "%s/lib/pkgconfig", root);
        pc_add_dir_copy(&ctx, dir_store, &dir_store_count, buf);
        snprintf(buf, sizeof(buf), "%s/share/pkgconfig", root);
        pc_add_dir_copy(&ctx, dir_store, &dir_store_count, buf);
    }
    for (size_t i = 0; i < ctx.dirs_count; i++) nob_log(NOB_INFO, "pkgconfig dir: %s", ctx.dirs[i]);
    if (ctx.dirs_count == 0) nob_log(NOB_WARNING, "No pkgconfig directories found");
    flagset_reset(cflags);
    flagset_reset(libs);
    char visited[PC_MAX_VISITED][PC_NAME_LEN];
    size_t visited_count = 0;
    bool parsed = pc_collect("libavif", &ctx, visited, &visited_count, cflags, libs);
    bool usable = parsed && libs->count > 0 && avif_lib_present(libs, root);
    if (!usable) {
        if (!parsed) nob_log(NOB_WARNING, "pkg-config graph parsing failed");
        else if (libs->count == 0) nob_log(NOB_WARNING, "pkg-config produced no link flags");
        else nob_log(NOB_WARNING, "libavif.a was not found in the resolved -L directories");
        nob_log(NOB_WARNING, "Falling back to explicit avif flags");
        if (!apply_fallback_win(cflags, libs, root, inc_dir, lib_dir)) return false;
        return true;
    }
    if (!finalize_libs(libs)) return false;
    return true;
}
bool resolve_webp_flags_win(const FlagSet* probe_cflags, const FlagSet* probe_libs, FlagSet* cflags, FlagSet* libs) {
    const char* override_cflags = getenv("WEBP_CFLAGS");
    const char* override_libs = getenv("WEBP_LIBS");
    if (override_cflags && *override_cflags) {
        if (!flagset_append_tokens(cflags, override_cflags, strlen(override_cflags))) return false;
    }
    if (override_libs && *override_libs) {
        return flagset_append_tokens(libs, override_libs, strlen(override_libs));
    }
    const char* names[] = {"libwebp.a", "libwebp.dll.a"};
    int names_count = sizeof(names) / sizeof(names[0]);
    const char* found_dir = NULL;
    const char* found_name = NULL;
    for (size_t i = 0; i < probe_libs->count && !found_dir; i++) {
        const char* tok = probe_libs->args[i];
        if (!(tok[0] == '-' && tok[1] == 'L')) continue;
        for (int n = 0; n < names_count && !found_dir; n++) {
            char probe[PATH_BUF];
            snprintf(probe, sizeof(probe), "%s/%s", tok + 2, names[n]);
            if (path_exists(probe)) {
                found_dir = tok + 2;
                found_name = names[n];
            }
        }
    }
    if (found_dir) nob_log(NOB_INFO, "libwebp: %s/%s", found_dir, found_name);
    else nob_log(NOB_WARNING, "libwebp was not found in the resolved -L directories, relying on the default search path");
    if (found_dir) {
        if (!flagset_add(libs, "-L%s", found_dir)) return false;
    }
    if (!flagset_push(libs, "-lwebp", strlen("-lwebp"))) return false;
    bool header_found = false;
    for (size_t i = 0; i < probe_cflags->count && !header_found; i++) {
        const char* tok = probe_cflags->args[i];
        if (!(tok[0] == '-' && tok[1] == 'I')) continue;
        char probe[PATH_BUF];
        snprintf(probe, sizeof(probe), "%s/webp/decode.h", tok + 2);
        if (path_exists(probe)) header_found = true;
    }
    if (!header_found) nob_log(NOB_WARNING, "webp/decode.h was not found in the resolved -I directories");
    return true;
}
bool generate_resources_hpp(const FileList* files) {
    FILE* hpp_file = fopen("resources.hpp", "w");
    if (!hpp_file) {
        nob_log(NOB_ERROR, "Failed to create resources.hpp");
        return false;
    }
    fprintf(hpp_file, "#pragma once\n");
    fprintf(hpp_file, "#include <cstddef>\n");
    fprintf(hpp_file, "#include <cstring>\n\n");
    fprintf(hpp_file, "enum class ResourceID {\n");
    for (size_t i = 0; i < files->count; i++) {
        char ident[256];
        sanitize_to_c_ident_objcopy(files->paths[i], ident, sizeof(ident));
        fprintf(hpp_file, "    %s,\n", ident);
    }
    fprintf(hpp_file, "    COUNT\n};\n\n");
    fprintf(hpp_file, "struct ResourceInfo {\n");
    fprintf(hpp_file, "    const char* path;\n");
    fprintf(hpp_file, "    const unsigned char* data;\n");
    fprintf(hpp_file, "    std::size_t size;\n");
    fprintf(hpp_file, "};\n");
    for (size_t i = 0; i < files->count; i++) {
        char ident[256];
        sanitize_to_c_ident_objcopy(files->paths[i], ident, sizeof(ident));
        fprintf(hpp_file, "extern const unsigned char _binary_%s_start[];\n", ident);
        fprintf(hpp_file, "extern const unsigned char _binary_%s_end[];\n", ident);
    }
    fprintf(hpp_file, "inline const ResourceInfo* get_resource(const char* path) {\n");
    fprintf(hpp_file, "    static const ResourceInfo res_array[] = {\n");
    for (size_t i = 0; i < files->count; i++) {
        char ident[256];
        char normalized[512];
        sanitize_to_c_ident_objcopy(files->paths[i], ident, sizeof(ident));
        normalize_path(files->paths[i], normalized, sizeof(normalized));
        fprintf(hpp_file, "        {\"%s\", _binary_%s_start, static_cast<std::size_t>(_binary_%s_end - _binary_%s_start)},\n", normalized, ident, ident, ident);
    }
    fprintf(hpp_file, "    };\n");
    fprintf(hpp_file, "    for (std::size_t i = 0; i < %zu; i++) if (std::strcmp(res_array[i].path, path) == 0) return &res_array[i];\n", files->count);
    fprintf(hpp_file, "    return nullptr;}");
    fclose(hpp_file);
    return true;
}
bool ensure_resources_built(FileList* files) {
#ifdef _WIN32
    system("if not exist obj mkdir obj");
    system("if not exist obj_linux mkdir obj_linux");
#else
    system("mkdir -p obj_linux");
    bool build_win = wine_windows_enabled();
    if (build_win && !wine_toolchain_ready()) {
        wine_windows_disable("windows toolchain under wine is not available");
        build_win = false;
    }
    if (build_win) system("mkdir -p obj");
#endif
    for (size_t i = 0; i < files->count; i++) {
        char ident[256];
        sanitize_to_c_ident_objcopy(files->paths[i], ident, sizeof(ident));
        if (strlen(ident) == 0) continue;
        char obj_path_linux[512];
        snprintf(obj_path_linux, sizeof(obj_path_linux), "obj_linux/%s.o", ident);
        struct stat st_in;
        struct stat st_out_linux;
        bool need_rebuild = true;
#ifdef _WIN32
        char obj_path_win[512];
        struct stat st_out_win;
        snprintf(obj_path_win, sizeof(obj_path_win), "obj/%s.o", ident);
#else
        char obj_path_win[512];
        struct stat st_out_win;
        bool need_rebuild_win = build_win;
        obj_path_win[0] = '\0';
        if (build_win) snprintf(obj_path_win, sizeof(obj_path_win), "obj/%s.o", ident);
#endif
        if (stat(files->paths[i], &st_in) == 0) {
#ifdef _WIN32
            bool win_exists = (stat(obj_path_win, &st_out_win) == 0);
            bool linux_exists = (stat(obj_path_linux, &st_out_linux) == 0);
            if (win_exists && linux_exists) if (st_out_win.st_mtime >= st_in.st_mtime && st_out_linux.st_mtime >= st_in.st_mtime) need_rebuild = false;
#else
            bool linux_exists = (stat(obj_path_linux, &st_out_linux) == 0);
            if (linux_exists) if (st_out_linux.st_mtime >= st_in.st_mtime) need_rebuild = false;
            if (need_rebuild_win) if (stat(obj_path_win, &st_out_win) == 0) if (st_out_win.st_mtime >= st_in.st_mtime) need_rebuild_win = false;
#endif
        }
        if (need_rebuild) {
            nob_log(NOB_INFO, "Embedding: %s", files->paths[i]);
#ifdef _WIN32
            Nob_Cmd embed_cmd_win = {0};
            nob_cmd_append(&embed_cmd_win, "objcopy");
            nob_cmd_append(&embed_cmd_win, "-I", "binary");
            nob_cmd_append(&embed_cmd_win, "-O", "pe-x86-64");
            nob_cmd_append(&embed_cmd_win, "-B", "i386");
            nob_cmd_append(&embed_cmd_win, files->paths[i], obj_path_win);
            if (!nob_cmd_run(&embed_cmd_win)) {
                nob_cmd_free(embed_cmd_win);
                return false;
            }
            nob_cmd_free(embed_cmd_win);
#endif
            Nob_Cmd embed_cmd_linux = {0};
            nob_cmd_append(&embed_cmd_linux, "objcopy");
            nob_cmd_append(&embed_cmd_linux, "-I", "binary");
            nob_cmd_append(&embed_cmd_linux, "-O", "elf64-x86-64");
            nob_cmd_append(&embed_cmd_linux, "-B", "i386");
            nob_cmd_append(&embed_cmd_linux, files->paths[i], obj_path_linux);
            if (!nob_cmd_run(&embed_cmd_linux)) {
                nob_cmd_free(embed_cmd_linux);
                return false;
            }
            nob_cmd_free(embed_cmd_linux);
        }
#ifndef _WIN32
        if (need_rebuild_win) {
            nob_log(NOB_INFO, "Embedding for Windows: %s", files->paths[i]);
            char objcopy_path[PATH_BUF];
            wine_tool_path("objcopy", objcopy_path, sizeof(objcopy_path));
            Nob_Cmd embed_cmd_win = {0};
            nob_cmd_append(&embed_cmd_win, wine_program(), objcopy_path);
            nob_cmd_append(&embed_cmd_win, "-I", "binary");
            nob_cmd_append(&embed_cmd_win, "-O", "pe-x86-64");
            nob_cmd_append(&embed_cmd_win, "-B", "i386");
            nob_cmd_append(&embed_cmd_win, files->paths[i], obj_path_win);
            bool embedded = nob_cmd_run(&embed_cmd_win);
            nob_cmd_free(embed_cmd_win);
            if (!embedded) {
                wine_windows_disable("objcopy for pe-x86-64 failed under wine");
                build_win = false;
            }
        }
#endif
    }
    return true;
}
void open_log_file(void) {
    static bool is_opened = false;
    if (is_opened) return;
    is_opened = true;
#ifdef _WIN32
    ShellExecuteA(NULL, "open", "log.txt", NULL, NULL, 1);
#elif defined(__APPLE__)
    system("open log.txt");
#else
    system("xdg-open log.txt");
#endif
}
int main(int argc, char **argv) {
    NOB_GO_REBUILD_URSELF(argc, argv);
    const char* icon_source = "icon.rc";
    const char *output_win = "vn.exe";
    const char *output_linux = "vn";
    const char *source = "vn.cpp";
    const char* resource_dir = "game";
    const char* imgui_src_names[] = {"imgui.cpp", "imgui_draw.cpp", "imgui_tables.cpp", "imgui_widgets.cpp"};
    const char* rlimgui_src_names[] = {"rlImGui.cpp"};
    int imgui_src_count = sizeof(imgui_src_names) / sizeof(imgui_src_names[0]);
    int rlimgui_src_count = sizeof(rlimgui_src_names) / sizeof(rlimgui_src_names[0]);
    int extra_src_count = imgui_src_count + rlimgui_src_count;
#ifndef _WIN32
    (void)extra_src_count;
#endif
    FileList files = {0};
    scan_directory(resource_dir, &files);
    if (!generate_resources_hpp(&files)) return 1;
    if (!ensure_resources_built(&files)) {
        nob_log(NOB_ERROR, "Failed to build resources!");
        return 1;
    }
    nob_log(NOB_INFO, "Watching for changes in %s...", source);
    struct stat st;
    if (stat(source, &st) != 0) {
        nob_log(NOB_ERROR, "Cannot stat %s", source);
        return 1;
    }
    time_t last_mtime = st.st_mtime;
    while (1) {
        if (stat(source, &st) != 0) {
            HOST_SLEEP_1S();
            continue;
        }
        time_t current_mtime = st.st_mtime;
        int source_changed = (current_mtime != last_mtime);
        if (source_changed) {
            last_mtime = current_mtime;
#ifdef _WIN32
            system("taskkill /F /IM vn.exe >nul 2>&1");
#else
            system("pkill vn || true");
#endif
            file_list_free(&files);
            scan_directory(resource_dir, &files);
            if (!generate_resources_hpp(&files)) nob_log(NOB_ERROR, "Failed to regenerate resources.hpp!");
            else if (!ensure_resources_built(&files)) nob_log(NOB_ERROR, "Failed to rebuild resources!");
            else {
                nob_log(NOB_INFO, "Start compiling...");
#ifdef _WIN32
                struct stat st_icon_src, st_icon_obj;
                bool need_compile_icon = true;
                if (stat(icon_source, &st_icon_src) == 0 && stat("icon.o", &st_icon_obj) == 0) if (st_icon_obj.st_mtime >= st_icon_src.st_mtime) need_compile_icon = false;
                bool icon_win_suc = true;
                if (need_compile_icon) {
                    Nob_Cmd build_icon_win = {0};
                    nob_cmd_append(&build_icon_win, "windres.exe", icon_source, "-o", "icon.o");
                    icon_win_suc = nob_cmd_run(&build_icon_win);
                    if (icon_win_suc) nob_log(NOB_INFO, "Icon compilation was successful!");
                    else nob_log(NOB_ERROR, "Icon compilation failed :(");
                    nob_cmd_free(build_icon_win);
                } else nob_log(NOB_INFO, "Icon is up to date, skipping compilation.");
                if (icon_win_suc) {
                    FlagSet avif_win_cflags = {0};
                    FlagSet avif_win_libs = {0};
                    resolve_avif_flags_win(&avif_win_cflags, &avif_win_libs);
                    flagset_drop_token(&avif_win_cflags, "-DAVIF_DLL");
                    FlagSet webp_win_cflags = {0};
                    FlagSet webp_win_libs = {0};
                    resolve_webp_flags_win(&avif_win_cflags, &avif_win_libs, &webp_win_cflags, &webp_win_libs);
                    Nob_Cmd build_cmd_win = {0};
                    nob_cmd_append(&build_cmd_win, "g++", "-std=c++20");
                    for (size_t i = 0; i < avif_win_cflags.count; i++) nob_cmd_append(&build_cmd_win, avif_win_cflags.args[i]);
                    for (size_t i = 0; i < webp_win_cflags.count; i++) nob_cmd_append(&build_cmd_win, webp_win_cflags.args[i]);
                    nob_cmd_append(&build_cmd_win, "-o", output_win, source, "icon.o");
                    char** obj_paths_win = (char**)calloc(files.count, sizeof(char*));
                    for (size_t i = 0; i < files.count; i++) {
                        char ident[256];
                        sanitize_to_c_ident_objcopy(files.paths[i], ident, sizeof(ident));
                        if (strlen(ident) == 0) continue;
                        obj_paths_win[i] = (char*)malloc(512);
                        snprintf(obj_paths_win[i], 512, "obj/%s.o", ident);
                        nob_cmd_append(&build_cmd_win, obj_paths_win[i]);
                    }
                    for (int i = 0; i < imgui_src_count; i++) nob_cmd_append(&build_cmd_win, imgui_src_names[i]);
                    for (int i = 0; i < rlimgui_src_count; i++) nob_cmd_append(&build_cmd_win, rlimgui_src_names[i]);
                    const char *list_of_flags_win[] = {"-O3", "-static", "-lraylib", "-D", "AUDIO_SUPPORT_OPUS", "-D", "AUDIO_SUPPORT_MP3", "-lwinmm", "-mwindows"};
                    int count_flags_win = sizeof(list_of_flags_win) / sizeof(list_of_flags_win[0]);
                    for (int i = 0; i < count_flags_win; i++) nob_cmd_append(&build_cmd_win, list_of_flags_win[i]);
                    for (size_t i = 0; i < avif_win_libs.count; i++) nob_cmd_append(&build_cmd_win, avif_win_libs.args[i]);
                    for (size_t i = 0; i < webp_win_libs.count; i++) nob_cmd_append(&build_cmd_win, webp_win_libs.args[i]);
                    nob_log(NOB_INFO, "Compiling for Windows...");
                    bool win_success = nob_cmd_run(&build_cmd_win);
                    for (size_t i = 0; i < files.count; i++) free(obj_paths_win[i]);
                    free(obj_paths_win);
                    nob_cmd_free(build_cmd_win);
                    if (win_success) {
                        nob_log(NOB_INFO, "Windows compilation successful!");
                        ShellExecuteA(NULL, "open", output_win, NULL, NULL, 1);
                        FlagSet linux_cflags = {0};
                        FlagSet linux_paths = {0};
                        FlagSet linux_static_libs = {0};
                        FlagSet linux_dynamic_libs = {0};
                        if (!assemble_linux_flags(&linux_cflags, &linux_paths, &linux_static_libs, &linux_dynamic_libs)) {
                            nob_log(NOB_ERROR, "Failed to resolve Linux link flags");
                        } else {
                            Nob_Cmd build_cmd_linux = {0};
                            nob_cmd_append(&build_cmd_linux, "wsl", "g++", "-std=c++20", "-O3", "-static-libgcc", "-static-libstdc++");
                            for (size_t i = 0; i < linux_cflags.count; i++) nob_cmd_append(&build_cmd_linux, linux_cflags.args[i]);
                            nob_cmd_append(&build_cmd_linux, "-DAUDIO_SUPPORT_OPUS", "-DAUDIO_SUPPORT_MP3");
                            char wsl_source[PATH_BUF];
                            char wsl_output[PATH_BUF];
                            char cwd[PATH_BUF];
                            cwd[0] = '\0';
                            HOST_GETCWD(cwd, sizeof(cwd));
                            convert_to_wsl_path(cwd, wsl_source, sizeof(wsl_source), source);
                            convert_to_wsl_path(cwd, wsl_output, sizeof(wsl_output), output_linux);
                            nob_cmd_append(&build_cmd_linux, "-o", wsl_output, wsl_source);
                            char** obj_paths_linux = (char**)calloc(files.count, sizeof(char*));
                            for (size_t i = 0; i < files.count; i++) {
                                char ident[256];
                                sanitize_to_c_ident_objcopy(files.paths[i], ident, sizeof(ident));
                                if (strlen(ident) == 0) continue;
                                obj_paths_linux[i] = (char*)malloc(1024);
                                char rel_obj_path[512];
                                snprintf(rel_obj_path, sizeof(rel_obj_path), "obj_linux/%s.o", ident);
                                convert_to_wsl_path(cwd, obj_paths_linux[i], 1024, rel_obj_path);
                                nob_cmd_append(&build_cmd_linux, obj_paths_linux[i]);
                            }
                            char** extra_paths_linux = (char**)calloc(extra_src_count, sizeof(char*));
                            for (int i = 0; i < imgui_src_count; i++) {
                                extra_paths_linux[i] = (char*)malloc(1024);
                                convert_to_wsl_path(cwd, extra_paths_linux[i], 1024, imgui_src_names[i]);
                                nob_cmd_append(&build_cmd_linux, extra_paths_linux[i]);
                            }
                            for (int i = 0; i < rlimgui_src_count; i++) {
                                extra_paths_linux[imgui_src_count + i] = (char*)malloc(1024);
                                convert_to_wsl_path(cwd, extra_paths_linux[imgui_src_count + i], 1024, rlimgui_src_names[i]);
                                nob_cmd_append(&build_cmd_linux, extra_paths_linux[imgui_src_count + i]);
                            }
                            for (size_t i = 0; i < linux_paths.count; i++) nob_cmd_append(&build_cmd_linux, linux_paths.args[i]);
                            nob_cmd_append(&build_cmd_linux, "-Wl,-Bstatic", "-Wl,--start-group");
                            for (size_t i = 0; i < linux_static_libs.count; i++) nob_cmd_append(&build_cmd_linux, linux_static_libs.args[i]);
                            nob_cmd_append(&build_cmd_linux, "-Wl,--end-group", "-Wl,-Bdynamic", "-Wl,--as-needed");
                            for (size_t i = 0; i < linux_dynamic_libs.count; i++) nob_cmd_append(&build_cmd_linux, linux_dynamic_libs.args[i]);
                            nob_log(NOB_INFO, "Compiling for Linux...");
                            if (nob_cmd_run(&build_cmd_linux)) nob_log(NOB_INFO, "Linux compilation successful!");
                            else nob_log(NOB_ERROR, "Linux compilation failed!");
                            for (size_t i = 0; i < files.count; i++) free(obj_paths_linux[i]);
                            free(obj_paths_linux);
                            for (int i = 0; i < extra_src_count; i++) free(extra_paths_linux[i]);
                            free(extra_paths_linux);
                            nob_cmd_free(build_cmd_linux);
                        }
                    } else {
                        nob_log(NOB_ERROR, "Windows compilation failed!");
                        open_log_file();
                    }
                }
#else
                FlagSet linux_cflags = {0};
                FlagSet linux_paths = {0};
                FlagSet linux_static_libs = {0};
                FlagSet linux_dynamic_libs = {0};
                if (!assemble_linux_flags(&linux_cflags, &linux_paths, &linux_static_libs, &linux_dynamic_libs)) {
                    nob_log(NOB_ERROR, "Failed to resolve Linux link flags");
                } else {
                    Nob_Cmd build_cmd_linux = {0};
                    nob_cmd_append(&build_cmd_linux, "g++", "-std=c++20", "-O3", "-static-libgcc", "-static-libstdc++");
                    for (size_t i = 0; i < linux_cflags.count; i++) nob_cmd_append(&build_cmd_linux, linux_cflags.args[i]);
                    nob_cmd_append(&build_cmd_linux, "-DAUDIO_SUPPORT_OPUS", "-DAUDIO_SUPPORT_MP3");
                    nob_cmd_append(&build_cmd_linux, "-o", output_linux, source);
                    char** obj_paths_linux = (char**)calloc(files.count, sizeof(char*));
                    for (size_t i = 0; i < files.count; i++) {
                        char ident[256];
                        sanitize_to_c_ident_objcopy(files.paths[i], ident, sizeof(ident));
                        if (strlen(ident) == 0) continue;
                        obj_paths_linux[i] = (char*)malloc(512);
                        snprintf(obj_paths_linux[i], 512, "obj_linux/%s.o", ident);
                        nob_cmd_append(&build_cmd_linux, obj_paths_linux[i]);
                    }
                    for (int i = 0; i < imgui_src_count; i++) nob_cmd_append(&build_cmd_linux, imgui_src_names[i]);
                    for (int i = 0; i < rlimgui_src_count; i++) nob_cmd_append(&build_cmd_linux, rlimgui_src_names[i]);
                    for (size_t i = 0; i < linux_paths.count; i++) nob_cmd_append(&build_cmd_linux, linux_paths.args[i]);
                    nob_cmd_append(&build_cmd_linux, "-Wl,-Bstatic", "-Wl,--start-group");
                    for (size_t i = 0; i < linux_static_libs.count; i++) nob_cmd_append(&build_cmd_linux, linux_static_libs.args[i]);
                    nob_cmd_append(&build_cmd_linux, "-Wl,--end-group", "-Wl,-Bdynamic", "-Wl,--as-needed");
                    for (size_t i = 0; i < linux_dynamic_libs.count; i++) nob_cmd_append(&build_cmd_linux, linux_dynamic_libs.args[i]);
                    nob_log(NOB_INFO, "Compiling for Linux...");
                    if (nob_cmd_run(&build_cmd_linux)) {
                        nob_log(NOB_INFO, "Linux compilation successful!");
                        char launch_cmd[PATH_BUF];
                        snprintf(launch_cmd, sizeof(launch_cmd), "nohup ./%s >/dev/null 2>&1 </dev/null &", output_linux);
                        system(launch_cmd);
                    } else {
                        nob_log(NOB_ERROR, "Linux compilation failed!");
                    }
                    for (size_t i = 0; i < files.count; i++) free(obj_paths_linux[i]);
                    free(obj_paths_linux);
                    nob_cmd_free(build_cmd_linux);
                }
                if (wine_windows_enabled() && wine_toolchain_ready()) {
                    struct stat st_icon_src, st_icon_obj;
                    bool need_compile_icon = true;
                    if (stat(icon_source, &st_icon_src) == 0 && stat("icon.o", &st_icon_obj) == 0) if (st_icon_obj.st_mtime >= st_icon_src.st_mtime) need_compile_icon = false;
                    bool icon_win_suc = true;
                    if (need_compile_icon) {
                        char windres_path[PATH_BUF];
                        wine_tool_path("windres", windres_path, sizeof(windres_path));
                        Nob_Cmd build_icon_win = {0};
                        nob_cmd_append(&build_icon_win, wine_program(), windres_path, icon_source, "-o", "icon.o");
                        icon_win_suc = nob_cmd_run(&build_icon_win);
                        if (icon_win_suc) nob_log(NOB_INFO, "Icon compilation was successful!");
                        else nob_log(NOB_ERROR, "Icon compilation failed :(");
                        nob_cmd_free(build_icon_win);
                    } else nob_log(NOB_INFO, "Icon is up to date, skipping compilation.");
                    if (icon_win_suc) {
                        FlagSet avif_win_cflags = {0};
                        FlagSet avif_win_libs = {0};
                        resolve_avif_flags_win(&avif_win_cflags, &avif_win_libs);
                        flagset_drop_token(&avif_win_cflags, "-DAVIF_DLL");
                        FlagSet webp_win_cflags = {0};
                        FlagSet webp_win_libs = {0};
                        resolve_webp_flags_win(&avif_win_cflags, &avif_win_libs, &webp_win_cflags, &webp_win_libs);
                        char gxx_path[PATH_BUF];
                        wine_tool_path("g++", gxx_path, sizeof(gxx_path));
                        Nob_Cmd build_cmd_win = {0};
                        nob_cmd_append(&build_cmd_win, wine_program(), gxx_path, "-std=c++20");
                        for (size_t i = 0; i < avif_win_cflags.count; i++) nob_cmd_append(&build_cmd_win, avif_win_cflags.args[i]);
                        for (size_t i = 0; i < webp_win_cflags.count; i++) nob_cmd_append(&build_cmd_win, webp_win_cflags.args[i]);
                        nob_cmd_append(&build_cmd_win, "-o", output_win, source, "icon.o");
                        char** obj_paths_win = (char**)calloc(files.count, sizeof(char*));
                        for (size_t i = 0; i < files.count; i++) {
                            char ident[256];
                            sanitize_to_c_ident_objcopy(files.paths[i], ident, sizeof(ident));
                            if (strlen(ident) == 0) continue;
                            obj_paths_win[i] = (char*)malloc(512);
                            snprintf(obj_paths_win[i], 512, "obj/%s.o", ident);
                            nob_cmd_append(&build_cmd_win, obj_paths_win[i]);
                        }
                        for (int i = 0; i < imgui_src_count; i++) nob_cmd_append(&build_cmd_win, imgui_src_names[i]);
                        for (int i = 0; i < rlimgui_src_count; i++) nob_cmd_append(&build_cmd_win, rlimgui_src_names[i]);
                        const char *list_of_flags_win[] = {"-O3", "-static", "-lraylib", "-D", "AUDIO_SUPPORT_OPUS", "-D", "AUDIO_SUPPORT_MP3", "-lwinmm", "-mwindows"};
                        int count_flags_win = sizeof(list_of_flags_win) / sizeof(list_of_flags_win[0]);
                        for (int i = 0; i < count_flags_win; i++) nob_cmd_append(&build_cmd_win, list_of_flags_win[i]);
                        for (size_t i = 0; i < avif_win_libs.count; i++) nob_cmd_append(&build_cmd_win, avif_win_libs.args[i]);
                        for (size_t i = 0; i < webp_win_libs.count; i++) nob_cmd_append(&build_cmd_win, webp_win_libs.args[i]);
                        nob_log(NOB_INFO, "Compiling for Windows via wine...");
                        bool win_success = nob_cmd_run(&build_cmd_win);
                        for (size_t i = 0; i < files.count; i++) free(obj_paths_win[i]);
                        free(obj_paths_win);
                        nob_cmd_free(build_cmd_win);
                        if (win_success) nob_log(NOB_INFO, "Windows compilation successful!");
                        else nob_log(NOB_ERROR, "Windows compilation failed!");
                    }
                }
#endif
            }
        }
        HOST_SLEEP_1S();
    }
    return 0;
}
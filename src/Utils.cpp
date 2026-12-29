#include "Utils.h"
#include "Player.h"
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cstdio>
#include <cctype>
#include <cerrno>
#include <climits>
#include <limits>
#include <sys/stat.h>
#include <sys/types.h>

#ifdef _WIN32
#include <windows.h>
#include <direct.h>
#else
#include <termios.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <sys/select.h>
#include <sys/types.h>

namespace {
struct StdinUnbuffered {
    StdinUnbuffered() {
        setvbuf(stdin, nullptr, _IONBF, 0);
    }
};
StdinUnbuffered stdinUnbuffered;
}

int _getch() {
    struct termios oldt, newt;
    bool changed = false;
    if (tcgetattr(STDIN_FILENO, &oldt) == 0) {
        newt = oldt;
        newt.c_lflag &= ~(ICANON | ECHO);
        newt.c_cc[VMIN] = 1;
        newt.c_cc[VTIME] = 0;
        if (tcsetattr(STDIN_FILENO, TCSANOW, &newt) == 0) {
            changed = true;
        }
    }

    unsigned char ch = 0;
    ssize_t n = 0;
    do {
        n = read(STDIN_FILENO, &ch, 1);
    } while (n < 0 && errno == EINTR);

    if (changed) {
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    }
    if (n <= 0) return EOF;
    return static_cast<int>(ch);
}
#endif

static bool textDelayEnabled = true;
static bool ansiSupported = true;

bool consoleSupportsAnsi() {
    return ansiSupported;
}

void initConsole() {
#ifdef _WIN32
    ansiSupported = false;

    // Use UTF-8 for both console input and output so box drawing and symbol
    // characters render correctly instead of as mojibake.
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

#ifndef CP_UTF8
#define CP_UTF8 65001
#endif
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif

    auto enableVirtualTerminal = [](DWORD stream) {
        HANDLE handle = GetStdHandle(stream);
        if (handle == nullptr || handle == INVALID_HANDLE_VALUE) return false;
        DWORD mode = 0;
        if (!GetConsoleMode(handle, &mode)) return false;
        mode |= ENABLE_PROCESSED_OUTPUT | ENABLE_VIRTUAL_TERMINAL_PROCESSING;
        return SetConsoleMode(handle, mode) != 0;
    };

    bool outputOk = enableVirtualTerminal(STD_OUTPUT_HANDLE);
    enableVirtualTerminal(STD_ERROR_HANDLE);
    ansiSupported = outputOk;
#else
    ansiSupported = true;
#endif
}

void setTextDelay(bool enabled) {
    textDelayEnabled = enabled;
}

bool isTextDelayEnabled() {
    return textDelayEnabled;
}

void flushInput() {
#ifdef _WIN32
    FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
#else
    tcflush(STDIN_FILENO, TCIFLUSH);
#endif
}

bool readInt(int& out) {
    std::string input;
    if (!std::getline(std::cin, input)) {
        return false;
    }

    if (!input.empty() && input.back() == '\r') {
        input.pop_back();
    }

    size_t start = input.find_first_not_of(" \t");
    if (start == std::string::npos) {
        return false;
    }
    size_t end = input.find_last_not_of(" \t");
    input = input.substr(start, end - start + 1);

    for (char c : input) {
        if (!std::isdigit(static_cast<unsigned char>(c))) {
            return false;
        }
    }

    try {
        out = std::stoi(input);
    } catch (...) {
        return false;
    }

    return true;
}

static bool inputAvailable(int timeoutMs) {
#ifdef _WIN32
    int waited = 0;
    while (!_kbhit() && waited < timeoutMs) {
        Sleep(10);
        waited += 10;
    }
    return _kbhit() != 0;
#else
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds);
    struct timeval tv;
    tv.tv_sec = timeoutMs / 1000;
    tv.tv_usec = (timeoutMs % 1000) * 1000;
    int result = select(STDIN_FILENO + 1, &fds, nullptr, nullptr, &tv);
    return result > 0 && FD_ISSET(STDIN_FILENO, &fds);
#endif
}

int readMenuInput() {
#ifdef _WIN32
    int c = _getch();
    if (c == EOF) return EOF;
    if (c == 0 || c == 224) {
        int arrow = _getch();
        if (arrow == EOF) return 27;
        if (arrow == 72) return KEY_UP;
        if (arrow == 80) return KEY_DOWN;
        if (arrow == 75) return KEY_LEFT;
        if (arrow == 77) return KEY_RIGHT;
        return 27;
    }
    return c;
#else
    int c = _getch();
    if (c == EOF) return EOF;
    if (c != 27) return c;

    if (!inputAvailable(40)) return 27;

    int next = _getch();
    if (next == EOF) return 27;
    if (next == '[' || next == 'O') {
        if (!inputAvailable(40)) return 27;
        int code = _getch();
        if (code == EOF) return 27;
        if (code == 'A') return KEY_UP;
        if (code == 'B') return KEY_DOWN;
        if (code == 'C') return KEY_RIGHT;
        if (code == 'D') return KEY_LEFT;
        return 27;
    }
    return 27;
#endif
}

std::string sanitizeName(const std::string& input) {
    std::string result;
    for (char c : input) {
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_') {
            result += c;
        }
        if (result.length() >= 8) break;
    }
    return result;
}

void typewriterPrint(const std::string& text, int delayMs) {
    if (!textDelayEnabled || delayMs <= 0) {
        std::cout << text << std::flush;
        return;
    }

    for (size_t i = 0; i < text.size();) {
        unsigned char ch = static_cast<unsigned char>(text[i]);
        size_t len = 1;

        if (ch == '\033') {
            // Write ANSI escape sequences whole and without delay.
            len = 1;
            if (i + 1 < text.size() && text[i + 1] == '[') {
                len = 2;
                while (i + len < text.size()) {
                    unsigned char code = static_cast<unsigned char>(text[i + len]);
                    ++len;
                    if (code >= 0x40 && code <= 0x7E) break;
                }
            }
            std::cout.write(text.data() + i, static_cast<std::streamsize>(len));
            std::cout.flush();
            i += len;
            continue;
        }

        if ((ch & 0x80) == 0) {
            len = 1;
        } else if ((ch & 0xE0) == 0xC0) {
            len = 2;
        } else if ((ch & 0xF0) == 0xE0) {
            len = 3;
        } else if ((ch & 0xF8) == 0xF0) {
            len = 4;
        }
        if (i + len > text.size()) len = 1;

        // Emit complete UTF-8 code points so Windows' console decoder does not
        // turn split byte sequences into replacement characters.
        std::cout.write(text.data() + i, static_cast<std::streamsize>(len));
        std::cout.flush();
        i += len;
        wait(delayMs);
    }
}

std::string formatSuffix(double value, const std::string& suffix) {
    char buffer[32];
    snprintf(buffer, sizeof(buffer), "%.2f", value);
    std::string s(buffer);

    if (s.find('.') != std::string::npos) {
        while (!s.empty() && s.back() == '0') {
            s.pop_back();
        }
        if (!s.empty() && s.back() == '.') {
            s.pop_back();
        }
    }

    return s + suffix;
}

static std::string formatPositiveNumber(long long num) {
    if (num >= 1000000000LL) {
        return formatSuffix(num / 1000000000.0, "B");
    }
    if (num >= 1000000LL) {
        double value = num / 1000000.0;
        if (value >= 999.995) {
            return formatSuffix(num / 1000000000.0, "B");
        }
        return formatSuffix(value, "M");
    }
    if (num >= 1000LL) {
        double value = num / 1000.0;
        if (value >= 999.995) {
            return formatSuffix(num / 1000000.0, "M");
        }
        return formatSuffix(value, "K");
    }
    return std::to_string(num);
}

std::string formatNumber(int num) {
    long long value = num;
    if (value < 0) {
        return "-" + formatPositiveNumber(-value);
    }
    return formatPositiveNumber(value);
}

std::string repeatStr(const std::string& str, int count) {
    if (count <= 0) return "";
    std::string result;
    result.reserve(str.length() * count);
    for (int i = 0; i < count; i++) {
        result += str;
    }
    return result;
}

int visibleLength(const std::string& str) {
    int length = 0;
    for (size_t i = 0; i < str.length();) {
        unsigned char ch = static_cast<unsigned char>(str[i]);

        if (ch == '\033') {
            if (i + 1 < str.length() && str[i + 1] == '[') {
                i += 2;
                while (i < str.length()) {
                    unsigned char code = static_cast<unsigned char>(str[i++]);
                    if (code >= 0x40 && code <= 0x7E)
                        break;
                }
            } else {
                ++i;
            }
            continue;
        }

        if ((ch & 0x80) == 0) {
            ++i;
        } else if ((ch & 0xE0) == 0xC0) {
            i += 2;
        } else if ((ch & 0xF0) == 0xE0) {
            i += 3;
        } else if ((ch & 0xF8) == 0xF0) {
            i += 4;
        } else {
            ++i;
        }
        ++length;
    }
    return length;
}

int getTerminalWidth() {
    int columns = 0;
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi = {};
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi)) {
        columns = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    }
#else
    struct winsize w = {};
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == 0) {
        columns = w.ws_col;
    }
#endif
    if (columns <= 0) columns = 80;
    if (columns < 20) columns = 20;
    return columns;
}

void clear() {
#ifdef _WIN32
    HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi = {};
    if (handle != nullptr && handle != INVALID_HANDLE_VALUE &&
        GetConsoleScreenBufferInfo(handle, &csbi)) {
        DWORD cellCount = static_cast<DWORD>(csbi.dwSize.X) *
                          static_cast<DWORD>(csbi.dwSize.Y);
        COORD home = {0, 0};
        DWORD written = 0;
        FillConsoleOutputCharacterA(handle, ' ', cellCount, home, &written);
        FillConsoleOutputAttribute(handle, csbi.wAttributes, cellCount, home, &written);
        SetConsoleCursorPosition(handle, home);
    } else if (ansiSupported) {
        std::cout << "\033[2J\033[H" << std::flush;
    }
#else
    system("clear");
#endif
}

void resetCursor() {
#ifdef _WIN32
    if (!ansiSupported) {
        HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
        if (handle != nullptr && handle != INVALID_HANDLE_VALUE) {
            COORD home = {0, 0};
            SetConsoleCursorPosition(handle, home);
            return;
        }
    }
#endif
    std::cout << "\033[H";
}

static bool makeDirs(const std::string& path) {
    if (path.empty()) return false;
    std::string current;
    for (size_t i = 0; i < path.size(); ++i) {
        current += path[i];
        bool separator = (path[i] == '/' || path[i] == '\\');
        bool last = (i == path.size() - 1);
        if (!separator && !last) continue;

        if (current.find_first_not_of("/\\") == std::string::npos) {
            continue;
        }
#ifdef _WIN32
        if (current.size() == 2 && current[1] == ':') continue;
        if (current.size() == 3 && current[1] == ':' &&
            (current[2] == '\\' || current[2] == '/')) continue;
        if (_mkdir(current.c_str()) != 0 && errno != EEXIST) {
            return false;
        }
#else
        if (mkdir(current.c_str(), 0755) != 0 && errno != EEXIST) {
            return false;
        }
#endif
    }
    return true;
}

std::string getSaveFilePath() {
    std::string base;
    std::string dir;

#ifdef _WIN32
    const char* dataDir = std::getenv("LOCALAPPDATA");
    if (!dataDir || !*dataDir) dataDir = std::getenv("APPDATA");
    if (!dataDir || !*dataDir) dataDir = std::getenv("USERPROFILE");
    base = (dataDir && *dataDir) ? std::string(dataDir) : ".";
    dir = (base == ".") ? "supergambling" : base + "\\supergambling";
    (void)makeDirs(dir);
    return dir + "\\" + SAVE_FILE_NAME;
#else
    const char* xdg = std::getenv("XDG_DATA_HOME");
    if (xdg && *xdg) {
        base = xdg;
    } else {
        const char* home = std::getenv("HOME");
        base = home ? std::string(home) + "/.local/share" : ".";
    }

    dir = (base == ".") ? "supergambling" : base + "/supergambling";
    (void)makeDirs(dir);
    return dir + "/" + SAVE_FILE_NAME;
#endif
}
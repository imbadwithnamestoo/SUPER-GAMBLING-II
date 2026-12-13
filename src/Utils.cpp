#include "Utils.h"
#include "Player.h"
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cstdio>
#include <cctype>
#include <cerrno>
#include <limits>
#include <sys/stat.h>
#include <sys/types.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <termios.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <sys/types.h>

int _getch() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}
#endif

static bool textDelayEnabled = true;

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
    std::cin >> input;

    if (input.empty()) {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return false;
    }

    for (char c : input) {
        if (!std::isdigit(static_cast<unsigned char>(c))) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return false;
        }
    }

    try {
        out = std::stoi(input);
    } catch (...) {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return false;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return true;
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

    for (char c : text) {
        std::cout << c << std::flush;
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

std::string formatNumber(int num) {
    if (num < 0) {
        return "-" + formatNumber(-num);
    }

    if (num >= 1000000000) {
        return formatSuffix(num / 1000000000.0, "B");
    } else if (num >= 1000000) {
        return formatSuffix(num / 1000000.0, "M");
    } else if (num >= 1000) {
        return formatSuffix(num / 1000.0, "K");
    } else {
        return std::to_string(num);
    }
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
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    int columns;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    columns = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    return columns;
#else
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    return w.ws_col;
#endif
}

void clear() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void resetCursor() {
    std::cout << "\033[H";
}

static bool makeDirs(const std::string& path) {
    if (path.empty()) return false;
    std::string current;
    for (size_t i = 0; i < path.size(); ++i) {
        current += path[i];
        if (path[i] == '/' || i == path.size() - 1) {
            if (current == "/" || current.empty()) continue;
            if (mkdir(current.c_str(), 0755) != 0 && errno != EEXIST) {
                return false;
            }
        }
    }
    return true;
}

std::string getSaveFilePath() {
    std::string base;

    const char* xdg = std::getenv("XDG_DATA_HOME");
    if (xdg && *xdg) {
        base = xdg;
    } else {
        const char* home = std::getenv("HOME");
        base = home ? std::string(home) + "/.local/share" : ".";
    }

    std::string dir = base + "/supergambling";
    makeDirs(dir);
    return dir + "/" + SAVE_FILE_NAME;
}
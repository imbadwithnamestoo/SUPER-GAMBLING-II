// Super Gambling II - Save File Editor
// An interactive CLI editor for save files (encrypted VaultChip or plaintext).
// Styled after the in-game UI.

#include <algorithm>
#include <array>
#include <cctype>
#include <cerrno>
#include <climits>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <thread>
#include <chrono>
#include <utility>
#include <vector>

#include "../vaultchip/cipher.h"

#ifdef _WIN32
#include <conio.h>
#include <direct.h>
#include <windows.h>
#else
#include <sys/ioctl.h>
#include <sys/select.h>
#include <termios.h>
#include <unistd.h>
#endif

namespace {

// ---------------------------------------------------------------------------
// UI palette (identical to the game's UI.cpp)
// ---------------------------------------------------------------------------

std::string T_TITLE = "\033[1;37m";
std::string T_USER = "\033[32m";
std::string T_PRICE = "\033[33m";
std::string T_INFO = "\033[36m";
std::string T_WIN = "\033[32m";
std::string T_LOSS = "\033[31m";
std::string T_ACCENT = "\033[33m";
std::string T_SPECIAL = "\033[35m";
std::string T_EXTRA = "\033[34m";
std::string T_RESET = "\033[0m";

bool ansiSupported = true;

const char* SAVE_KEY = "SuperGamblingII";
const char* DEFAULT_SAVE_FILE = "save.vc";
const size_t SAVE_FIELD_COUNT = 94;
const long long MAX_CHIPS_VALUE = 2000000000LL;
const long long MAX_INT_VALUE = 2147483647LL;

enum MenuKey {
    KEY_UP = 1001,
    KEY_DOWN = 1002,
    KEY_LEFT = 1003,
    KEY_RIGHT = 1004
};

// ---------------------------------------------------------------------------
// Terminal helpers
// ---------------------------------------------------------------------------

void initTerminal() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#ifndef CP_UTF8
#define CP_UTF8 65001
#endif
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
    HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    ansiSupported = false;
    if (handle != nullptr && handle != INVALID_HANDLE_VALUE &&
        GetConsoleMode(handle, &mode)) {
        mode |= ENABLE_PROCESSED_OUTPUT | ENABLE_VIRTUAL_TERMINAL_PROCESSING;
        ansiSupported = SetConsoleMode(handle, mode) != 0;
    }
    if (!ansiSupported) {
        T_TITLE.clear();
        T_USER.clear();
        T_PRICE.clear();
        T_INFO.clear();
        T_WIN.clear();
        T_LOSS.clear();
        T_ACCENT.clear();
        T_SPECIAL.clear();
        T_EXTRA.clear();
        T_RESET.clear();
    }
#else
    std::setvbuf(stdin, nullptr, _IONBF, 0);
    ansiSupported = true;
#endif
}

void clearScreen() {
#ifdef _WIN32
    if (!ansiSupported) {
        system("cls");
        return;
    }
#endif
    std::cout << "\033[2J\033[H" << std::flush;
}

#ifdef _WIN32
int getRawChar() {
    return _getch();
}
#else
int getRawChar() {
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

#ifndef _WIN32
bool inputAvailable(int timeoutMs) {
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds);
    struct timeval tv;
    tv.tv_sec = timeoutMs / 1000;
    tv.tv_usec = (timeoutMs % 1000) * 1000;
    int result = select(STDIN_FILENO + 1, &fds, nullptr, nullptr, &tv);
    return result > 0 && FD_ISSET(STDIN_FILENO, &fds);
}
#endif

int readKey() {
#ifdef _WIN32
    int c = getRawChar();
    if (c == EOF) return EOF;
    if (c == 0 || c == 224) {
        int arrow = getRawChar();
        if (arrow == EOF) return 27;
        if (arrow == 72) return KEY_UP;
        if (arrow == 80) return KEY_DOWN;
        if (arrow == 75) return KEY_LEFT;
        if (arrow == 77) return KEY_RIGHT;
        return 27;
    }
    return c;
#else
    int c = getRawChar();
    if (c == EOF) return EOF;
    if (c != 27) return c;

    if (!inputAvailable(40)) return 27;

    int next = getRawChar();
    if (next == EOF) return 27;
    if (next == '[' || next == 'O') {
        if (!inputAvailable(40)) return 27;
        int code = getRawChar();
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

int getTerminalHeight() {
    int rows = 0;
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi = {};
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi)) {
        rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    }
#else
    struct winsize w = {};
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == 0) {
        rows = w.ws_row;
    }
#endif
    if (rows <= 0) rows = 24;
    return rows;
}

// ---------------------------------------------------------------------------
// String / display helpers
// ---------------------------------------------------------------------------

std::string repeatStr(const std::string& str, int count) {
    if (count <= 0) return "";
    std::string result;
    result.reserve(str.length() * static_cast<size_t>(count));
    for (int i = 0; i < count; ++i) result += str;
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
                    if (code >= 0x40 && code <= 0x7E) break;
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

std::string truncateVisible(const std::string& str, int maxLen) {
    if (maxLen <= 0) return "";
    int length = 0;
    size_t i = 0;
    for (; i < str.length();) {
        unsigned char ch = static_cast<unsigned char>(str[i]);
        if (ch == '\033') {
            if (i + 1 < str.length() && str[i + 1] == '[') {
                i += 2;
                while (i < str.length()) {
                    unsigned char code = static_cast<unsigned char>(str[i++]);
                    if (code >= 0x40 && code <= 0x7E) break;
                }
            } else {
                ++i;
            }
            continue;
        }
        if (length >= maxLen) break;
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
    return str.substr(0, i);
}

std::string padRight(const std::string& s, size_t width) {
    size_t len = static_cast<size_t>(visibleLength(s));
    if (len >= width) return s;
    return s + std::string(width - len, ' ');
}

std::string formatSuffix(double value, const std::string& suffix) {
    char buffer[32];
    snprintf(buffer, sizeof(buffer), "%.2f", value);
    std::string s(buffer);
    if (s.find('.') != std::string::npos) {
        while (!s.empty() && s.back() == '0') s.pop_back();
        if (!s.empty() && s.back() == '.') s.pop_back();
    }
    return s + suffix;
}

std::string formatPositiveNumber(long long num) {
    if (num >= 1000000000LL) return formatSuffix(num / 1000000000.0, "B");
    if (num >= 1000000LL) {
        double value = num / 1000000.0;
        if (value >= 999.995) return formatSuffix(num / 1000000000.0, "B");
        return formatSuffix(value, "M");
    }
    if (num >= 1000LL) {
        double value = num / 1000.0;
        if (value >= 999.995) return formatSuffix(num / 1000000.0, "M");
        return formatSuffix(value, "K");
    }
    return std::to_string(num);
}

std::string formatNumber(long long num) {
    if (num < 0) return "-" + formatPositiveNumber(-num);
    return formatPositiveNumber(num);
}

struct DisplayUnit {
    std::string bytes;
    int width;
    bool space;
};

std::vector<DisplayUnit> splitDisplayUnits(const std::string& content) {
    std::vector<DisplayUnit> units;
    size_t i = 0;
    while (i < content.size()) {
        unsigned char ch = static_cast<unsigned char>(content[i]);
        if (ch == '\033') {
            size_t start = i;
            if (i + 1 < content.size() && content[i + 1] == '[') {
                i += 2;
                while (i < content.size()) {
                    unsigned char code = static_cast<unsigned char>(content[i++]);
                    if (code >= 0x40 && code <= 0x7E) break;
                }
            } else {
                ++i;
            }
            units.push_back({content.substr(start, i - start), 0, false});
            continue;
        }

        size_t len = 1;
        if ((ch & 0x80) == 0) {
            len = 1;
        } else if ((ch & 0xE0) == 0xC0) {
            len = 2;
        } else if ((ch & 0xF0) == 0xE0) {
            len = 3;
        } else if ((ch & 0xF8) == 0xF0) {
            len = 4;
        }
        if (i + len > content.size()) len = 1;
        bool isSpace = (len == 1 && ch == ' ');
        units.push_back({content.substr(i, len), 1, isSpace});
        i += len;
    }
    return units;
}

std::vector<std::string> wrapContent(const std::string& content, int maxWidth) {
    if (maxWidth < 1) maxWidth = 1;
    std::vector<std::string> lines;
    if (visibleLength(content) <= maxWidth) {
        lines.push_back(content);
        return lines;
    }

    std::vector<DisplayUnit> units = splitDisplayUnits(content);
    std::vector<DisplayUnit> line;
    int lineWidth = 0;
    size_t lastSpace = std::string::npos;

    auto render = [](const std::vector<DisplayUnit>& lineUnits) {
        std::string result;
        for (const auto& unit : lineUnits) result += unit.bytes;
        return result;
    };
    auto recalc = [&]() {
        lineWidth = 0;
        lastSpace = std::string::npos;
        for (size_t k = 0; k < line.size(); ++k) {
            lineWidth += line[k].width;
            if (line[k].space) lastSpace = k;
        }
    };

    for (const auto& unit : units) {
        if (unit.width == 0) {
            line.push_back(unit);
            continue;
        }
        if (lineWidth + unit.width > maxWidth) {
            if (lastSpace != std::string::npos && lastSpace > 0) {
                std::vector<DisplayUnit> remainder(line.begin() + lastSpace + 1, line.end());
                line.resize(lastSpace);
                if (!line.empty()) lines.push_back(render(line));
                line = std::move(remainder);
                recalc();
            } else {
                if (!line.empty()) lines.push_back(render(line));
                line.clear();
                recalc();
            }
            if (unit.space && lineWidth == 0) continue;
        }
        line.push_back(unit);
        lineWidth += unit.width;
        if (unit.space) lastSpace = line.size() - 1;
    }

    if (!line.empty() || lines.empty()) lines.push_back(render(line));
    return lines;
}

void printBoxLine(const std::string& content, int boxWidth, int leftPadding) {
    int innerWidth = boxWidth - 2;
    if (innerWidth < 1) innerWidth = 1;

    std::vector<std::string> lines = wrapContent(content, innerWidth);
    for (const auto& line : lines) {
        int contentLen = visibleLength(line);
        int totalPadding = innerWidth - contentLen;
        if (totalPadding < 0) totalPadding = 0;
        int leftSpace = totalPadding / 2;
        int rightSpace = totalPadding - leftSpace;

        std::cout << std::string(leftPadding, ' ')
                  << "║"
                  << std::string(leftSpace, ' ')
                  << line
                  << std::string(rightSpace, ' ')
                  << "║"
                  << std::endl;
    }
}

void printBoxLineLeft(const std::string& content, int boxWidth, int leftPadding) {
    int contentLen = visibleLength(content);
    int innerWidth = boxWidth - 2;
    int rightSpace = innerWidth - contentLen - 1;
    if (rightSpace < 0) rightSpace = 0;

    std::cout << std::string(leftPadding, ' ')
              << "║ "
              << content
              << std::string(rightSpace, ' ')
              << "║"
              << std::endl;
}

void printTopBorder(int boxWidth, int leftPadding) {
    std::cout << std::string(leftPadding, ' ')
              << "╔" << repeatStr("═", boxWidth - 2) << "╗" << std::endl;
}

void printMidBorder(int boxWidth, int leftPadding) {
    std::cout << std::string(leftPadding, ' ')
              << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;
}

void printBottomBorder(int boxWidth, int leftPadding) {
    std::cout << std::string(leftPadding, ' ')
              << "╚" << repeatStr("═", boxWidth - 2) << "╝" << std::endl;
}

// ---------------------------------------------------------------------------
// Save file layout / validation (mirrors src/Player.cpp)
// ---------------------------------------------------------------------------

enum class FieldKind {
    Int,
    Bool,
    String,
    Achievement
};

struct FieldDef {
    FieldKind kind = FieldKind::Int;
    std::string label;
    std::string desc;
    long long minVal = 0;
    long long maxVal = MAX_INT_VALUE;
};

std::array<FieldDef, SAVE_FIELD_COUNT> gFields;
std::vector<int> gAchOrder;

void initFields() {
    auto setInt = [](int idx, const std::string& label,
                     long long minVal = 0,
                     long long maxVal = MAX_INT_VALUE) {
        gFields[idx].kind = FieldKind::Int;
        gFields[idx].label = label;
        gFields[idx].minVal = minVal;
        gFields[idx].maxVal = maxVal;
    };
    auto setBool = [](int idx, const std::string& label) {
        gFields[idx].kind = FieldKind::Bool;
        gFields[idx].label = label;
        gFields[idx].minVal = 0;
        gFields[idx].maxVal = 1;
    };
    auto setAch = [](int idx, const std::string& label, const std::string& desc) {
        gFields[idx].kind = FieldKind::Achievement;
        gFields[idx].label = label;
        gFields[idx].desc = desc;
        gFields[idx].minVal = 0;
        gFields[idx].maxVal = 1;
    };

    setInt(0, "Total Chips", 0, MAX_CHIPS_VALUE);
    setInt(1, "Total Debt");
    setBool(2, "Lucky Charm");
    setBool(3, "Lucky Streak");
    setBool(4, "Insurance Policy");
    setBool(5, "High Roller's Chip");
    setBool(6, "Debt Collector's Cut");
    setInt(7, "Card Counter Count", 0, 3);
    setInt(8, "Stacked Deck Count", 0, 3);
    setInt(9, "Mulligan Count", 0, 3);
    setInt(10, "House's Mercy Count", 0, 3);
    setInt(11, "Games Played");
    setInt(12, "Games Won");
    setInt(13, "Games Lost");
    setBool(14, "Has Beaten Game");
    setInt(15, "Current Win Streak");
    setInt(16, "Current Loss Streak");
    setInt(17, "Longest Win Streak");
    setInt(18, "Longest Loss Streak");
    setInt(19, "Biggest Win");
    setInt(20, "Biggest Loss");
    setInt(21, "Biggest Bet");
    setInt(22, "Total Chips Won");
    setInt(23, "Total Chips Lost");
    setInt(24, "Total Wagered");
    setInt(25, "Blackjacks Hit");
    setInt(26, "Player Busts");
    setInt(27, "Dealer Busts");
    setInt(28, "Pushes");
    setInt(29, "All-Ins Made");
    setInt(30, "Total Debt Paid");
    setInt(31, "Highest Chips Ever");
    setInt(32, "Total Spent");
    setInt(33, "Hands Since Prestige");
    setInt(34, "Current All-In Win Streak");
    setInt(35, "Current No-Item Win Streak");
    setBool(36, "Was Broke Since Last Win");

    struct AchInfo {
        int idx;
        const char* label;
        const char* desc;
    };
    const AchInfo achInfo[] = {
        {37, "First Steps", "Play your first hand"},
        {38, "Beginner's Luck", "Win your first hand"},
        {39, "Welcome to the Real Game", "Lose your first hand"},
        {40, "Not a Total Loss", "Push your first hand"},
        {41, "On a Roll", "Win 5 hands in a row"},
        {42, "Unstoppable", "Win 10 hands in a row"},
        {43, "The House Is Watching", "Win 20 hands in a row"},
        {44, "Rough Night", "Lose 5 hands in a row"},
        {45, "Rock Bottom", "Lose 10 hands in a row"},
        {46, "Pocket Change", "Reach 1,000 chips"},
        {47, "Comfortable", "Reach 10,000 chips"},
        {48, "High Roller", "Reach 100,000 chips"},
        {49, "Millionaire", "Reach 1,000,000 chips"},
        {50, "All In", "Bet every chip you have"},
        {51, "YOLO", "Win an all-in bet"},
        {52, "Twenty-One", "Hit blackjack"},
        {53, "Twice as Nice", "Hit 10 blackjacks"},
        {54, "Bust", "Go over 21"},
        {55, "House Always Wins", "Lose 100,000 chips total"},
        {56, "Debt Free", "Pay off your entire debt"},
        {57, "Shopper", "Buy something from the Black Market"},
        {58, "First Payment", "Make your first debt payment"},
        {59, "Almost Free", "Reduce your debt below 1,000"},
        {60, "Halfway There", "Reduce your debt below 50,000"},
        {61, "Bailout", "Survive bankruptcy with House's Mercy"},
        {62, "Dealer's Bane", "Make the dealer bust 50 times"},
        {63, "Patience", "Play 100 hands"},
        {64, "Whale", "Wager 1,000,000 chips total"},
        {65, "Sold Everything", "Sell every last item you own"},
        {66, "Rising Star", "Reach Prestige 3"},
        {67, "Ascended", "Reach maximum prestige"},
        {68, "Gambler", "Play 10 hands"},
        {69, "Collector", "Own every passive item at once"},
        {70, "Big Spender", "Spend 50,000 chips in the Black Market"},
        {71, "Untouchable", "Win a hand without using items"},
        {72, "Snake Eyes", "Lose with exactly 22"},
        {73, "Perfect Blackjack", "Blackjack on your first hand of a run"},
        {74, "Clean Slate", "Complete a prestige"},
        {75, "High Stakes", "Win an all-in at Prestige 3+"},
        {76, "Completionist", "Unlock every other achievement"},
        {77, "Clutch", "Win a hand with exactly 21"},
        {78, "Close Call", "Win a hand on your last possible chip"},
        {79, "Mercy Killer", "Win with exactly 21 using 5 or more cards"},
        {80, "Double or Nothing", "Win 3 all-ins in a row"},
        {81, "Perfectionist", "Win 10 hands in a row without using items"},
        {82, "Ghost", "Win with dealer hidden"},
        {83, "Comeback Kid", "Win after under 100 chips"},
        {84, "Debt Specialist", "Pay 500,000 total debt"},
        {85, "Full House", "Own 3 of every one-time item at once"},
        {86, "Super Gambling", "P5, all items, all achievements"}
    };
    gAchOrder.clear();
    for (const auto& a : achInfo) {
        setAch(a.idx, a.label, a.desc);
        gAchOrder.push_back(a.idx);
    }

    setInt(87, "Name Change Count");
    setInt(88, "Prestige Level", 0, 5);
    setBool(89, "Prestige Ready");
    setBool(90, "Has Dealer's Cut");
    setInt(91, "IOU Count");
    setBool(92, "Super Gambling Ending Seen");

    gFields[93].kind = FieldKind::String;
    gFields[93].label = "Player Name";
    gFields[93].desc = "Up to 8 characters (A-Z, 0-9, _)";
    gFields[93].minVal = 0;
    gFields[93].maxVal = 8;
}

bool parseSaveInt(const std::string& s, long long& value) {
    if (s.empty()) return false;

    size_t i = 0;
    bool negative = false;
    if (s[0] == '-') {
        negative = true;
        i = 1;
        if (i == s.size()) return false;
    } else if (s[0] == '+') {
        return false;
    }

    long long result = 0;
    for (; i < s.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        if (c < '0' || c > '9') return false;
        int digit = c - '0';
        if (result > (LLONG_MAX - digit) / 10) return false;
        result = result * 10 + digit;
    }

    value = negative ? -result : result;
    return true;
}

bool isValidPlayerName(const std::string& name) {
    if (name.size() > 8) return false;
    for (char c : name) {
        unsigned char uc = static_cast<unsigned char>(c);
        if (!std::isalnum(uc) && c != '_') return false;
    }
    return true;
}

bool splitSaveLines(const std::string& plain, std::vector<std::string>& lines) {
    lines.clear();
    if (plain.empty()) return false;

    size_t end = plain.size();
    if (plain[end - 1] == '\n') --end;
    if (end == 0) return false;

    size_t start = 0;
    for (size_t i = 0; i <= end; ++i) {
        if (i == end || plain[i] == '\n') {
            std::string line = plain.substr(start, i - start);
            if (!line.empty() && line.back() == '\r') line.pop_back();
            lines.push_back(std::move(line));
            start = i + 1;
        }
    }
    return true;
}

bool validateLines(const std::vector<std::string>& lines, std::string& error) {
    if (lines.size() != SAVE_FIELD_COUNT) {
        error = "Expected 94 fields, found " + std::to_string(lines.size()) + ".";
        return false;
    }

    for (size_t i = 0; i + 1 < SAVE_FIELD_COUNT; ++i) {
        long long value = 0;
        if (!parseSaveInt(lines[i], value)) {
            error = "Field " + std::to_string(i) + " (" + gFields[i].label + ") is not a number.";
            return false;
        }
        const FieldDef& f = gFields[i];
        if (f.kind == FieldKind::Bool || f.kind == FieldKind::Achievement) {
            if (value != 0 && value != 1) {
                error = "Field \"" + f.label + "\" must be 0 or 1.";
                return false;
            }
        } else if (value < f.minVal || value > f.maxVal) {
            error = "Field \"" + f.label + "\" is out of range (" +
                    std::to_string(f.minVal) + " - " + std::to_string(f.maxVal) + ").";
            return false;
        }
    }

    if (!isValidPlayerName(lines[93])) {
        error = "Player Name must be up to 8 characters (A-Z, 0-9, _).";
        return false;
    }
    return true;
}

std::string serializeLines(const std::vector<std::string>& lines) {
    std::ostringstream plain;
    for (const auto& line : lines) plain << line << "\n";
    return plain.str();
}

// ---------------------------------------------------------------------------
// Save path / file I/O
// ---------------------------------------------------------------------------

std::string getDefaultSavePath() {
    std::string base;
    std::string dir;

#ifdef _WIN32
    const char* dataDir = std::getenv("LOCALAPPDATA");
    if (!dataDir || !*dataDir) dataDir = std::getenv("APPDATA");
    if (!dataDir || !*dataDir) dataDir = std::getenv("USERPROFILE");
    base = (dataDir && *dataDir) ? std::string(dataDir) : ".";
    dir = (base == ".") ? "supergambling" : base + "\\supergambling";
    return dir + "\\" + DEFAULT_SAVE_FILE;
#else
    const char* xdg = std::getenv("XDG_DATA_HOME");
    if (xdg && *xdg) {
        base = xdg;
    } else {
        const char* home = std::getenv("HOME");
        base = home ? std::string(home) + "/.local/share" : ".";
    }
    dir = (base == ".") ? "supergambling" : base + "/supergambling";
    return dir + "/" + DEFAULT_SAVE_FILE;
#endif
}

bool readWholeFile(const std::string& path, std::string& data, std::string& error) {
    std::ifstream file(path, std::ios::binary);
    if (!file.is_open()) {
        error = "Could not open save file: " + path;
        return false;
    }
    data.assign((std::istreambuf_iterator<char>(file)),
                std::istreambuf_iterator<char>());
    if (file.bad()) {
        error = "Failed to read save file: " + path;
        return false;
    }
    file.close();
    return true;
}

bool loadSaveFile(const std::string& path, std::vector<std::string>& lines,
                  bool& encrypted, std::string& error) {
    std::string data;
    if (!readWholeFile(path, data, error)) return false;
    if (data.empty()) {
        error = "Save file is empty: " + path;
        return false;
    }

    // Plaintext save (WITH_SAVE_CRYPTO=0) - try this first.
    std::vector<std::string> parsed;
    std::string validateError;
    if (splitSaveLines(data, parsed) && validateLines(parsed, validateError)) {
        lines = parsed;
        encrypted = false;
        return true;
    }

    // Encrypted VaultChip save.
    try {
        std::string plain = VaultChip::decrypt(data, SAVE_KEY);
        if (splitSaveLines(plain, parsed) && validateLines(parsed, validateError)) {
            lines = parsed;
            encrypted = true;
            return true;
        }
    } catch (const std::exception&) {
        // Fall through to generic error.
    }

    error = "Not a valid Super Gambling II save file.";
    if (!validateError.empty()) {
        error += " (" + validateError + ")";
    }
    return false;
}

bool saveSaveFile(const std::string& path, const std::vector<std::string>& lines,
                  bool encrypted, std::string& backupNote, std::string& error) {
    if (!validateLines(lines, error)) return false;

    std::string plain = serializeLines(lines);
    std::string data;
    try {
        data = encrypted ? VaultChip::encrypt(plain, SAVE_KEY) : plain;
    } catch (const std::exception& e) {
        error = std::string("Encryption failed: ") + e.what();
        return false;
    }

    // Best-effort backup of the existing save.
    backupNote.clear();
    {
        std::string existing;
        std::string readErr;
        if (readWholeFile(path, existing, readErr)) {
            std::string backupPath = path + ".bak";
            std::ofstream backup(backupPath, std::ios::binary | std::ios::trunc);
            if (backup.is_open()) {
                backup.write(existing.data(), static_cast<std::streamsize>(existing.size()));
                backup.flush();
                bool ok = backup.good();
                backup.close();
                if (ok) backupNote = backupPath;
                else backupNote = "WARNING: could not write backup: " + backupPath;
            } else {
                backupNote = "WARNING: could not write backup: " + backupPath;
            }
        }
    }

    std::string tempPath = path + ".tmp";
    std::ofstream out(tempPath, std::ios::binary | std::ios::trunc);
    if (!out.is_open()) {
        error = "Could not open save file for writing: " + tempPath;
        return false;
    }
    out.write(data.data(), static_cast<std::streamsize>(data.size()));
    out.flush();
    bool writeOk = out.good();
    out.close();
    if (!writeOk) {
        std::remove(tempPath.c_str());
        error = "Failed to write save file: " + tempPath;
        return false;
    }

#ifdef _WIN32
    if (!MoveFileExA(tempPath.c_str(), path.c_str(),
                     MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        std::remove(tempPath.c_str());
        error = "Failed to replace save file: " + path;
        return false;
    }
#else
    if (std::rename(tempPath.c_str(), path.c_str()) != 0) {
        std::remove(tempPath.c_str());
        error = "Failed to replace save file: " + path;
        return false;
    }
#endif
    return true;
}

// ---------------------------------------------------------------------------
// Menus / dialogs
// ---------------------------------------------------------------------------

void waitForEnter() {
    while (true) {
        int key = readKey();
        if (key == EOF || key == 13 || key == 10 || key == 27) return;
    }
}

void showMessage(const std::string& title, const std::string& message) {
    while (true) {
        clearScreen();
        int termWidth = getTerminalWidth();
        int boxWidth = std::min(68, termWidth - 4);
        int leftPadding = (termWidth - boxWidth) / 2;

        printTopBorder(boxWidth, leftPadding);
        printBoxLine(T_TITLE + " " + title + " " + T_RESET, boxWidth, leftPadding);
        printMidBorder(boxWidth, leftPadding);
        printBoxLine(message, boxWidth, leftPadding);
        printMidBorder(boxWidth, leftPadding);
        printBoxLine(T_INFO + "Press Enter to continue" + T_RESET, boxWidth, leftPadding);
        printBottomBorder(boxWidth, leftPadding);

        int key = readKey();
        if (key == EOF || key == 13 || key == 10 || key == 27) return;
    }
}

bool confirmDialog(const std::string& title, const std::string& message,
                   const std::string& cancelLabel, const std::string& confirmLabel) {
    std::vector<std::string> options = {cancelLabel, confirmLabel};
    int selected = 0;

    while (true) {
        clearScreen();
        int termWidth = getTerminalWidth();
        int boxWidth = std::min(64, termWidth - 4);
        int leftPadding = (termWidth - boxWidth) / 2;
        int innerWidth = boxWidth - 2;

        printTopBorder(boxWidth, leftPadding);
        printBoxLine(T_TITLE + " " + title + " " + T_RESET, boxWidth, leftPadding);
        printMidBorder(boxWidth, leftPadding);
        printBoxLine(message, boxWidth, leftPadding);
        printMidBorder(boxWidth, leftPadding);

        for (size_t i = 0; i < options.size(); ++i) {
            bool isSelected = selected == static_cast<int>(i);
            int textLen = visibleLength(options[i]);
            if (isSelected) {
                std::string color = (i == 1) ? T_LOSS : T_WIN;
                std::string item = color + "► " + options[i] + " ◄" + T_RESET;
                int itemLen = visibleLength(item);
                int leftSpace = (innerWidth - itemLen) / 2;
                int rightSpace = innerWidth - itemLen - leftSpace;
                if (leftSpace < 0) leftSpace = 0;
                if (rightSpace < 0) rightSpace = 0;
                std::string displayText = repeatStr(" ", leftSpace) + item + repeatStr(" ", rightSpace);
                std::cout << std::string(leftPadding, ' ') << "║" << displayText << "║" << std::endl;
            } else {
                int leftSpace = (innerWidth - textLen) / 2;
                int rightSpace = innerWidth - textLen - leftSpace;
                if (leftSpace < 0) leftSpace = 0;
                if (rightSpace < 0) rightSpace = 0;
                std::string displayText = repeatStr(" ", leftSpace) + options[i] + repeatStr(" ", rightSpace);
                std::cout << std::string(leftPadding, ' ') << "║" << displayText << "║" << std::endl;
            }
        }

        printMidBorder(boxWidth, leftPadding);
        printBoxLine("Arrow keys to navigate | Enter to select", boxWidth, leftPadding);
        printBottomBorder(boxWidth, leftPadding);

        int key = readKey();
        if (key == EOF || key == 27) return false;
        if (key == KEY_UP || key == KEY_LEFT) {
            selected = (selected > 0) ? selected - 1 : static_cast<int>(options.size()) - 1;
        } else if (key == KEY_DOWN || key == KEY_RIGHT) {
            selected = (selected + 1) % static_cast<int>(options.size());
        } else if (key == 13 || key == 10) {
            return selected == 1;
        }
    }
}

// Prompt for a numeric or string field. Returns true if the value changed.
bool promptFieldValue(int index, std::vector<std::string>& lines) {
    const FieldDef& f = gFields[index];
    std::string buffer;
    std::string errorMsg;
    bool hasError = false;
    bool redraw = true;

    while (true) {
        int termWidth = getTerminalWidth();
        int boxWidth = std::min(64, termWidth - 4);
        int leftPadding = (termWidth - boxWidth) / 2;

        if (redraw) {
            clearScreen();
            printTopBorder(boxWidth, leftPadding);
            printBoxLine(T_TITLE + " EDIT FIELD " + T_RESET, boxWidth, leftPadding);
            printMidBorder(boxWidth, leftPadding);
            printBoxLine("Field: " + f.label, boxWidth, leftPadding);
            printBoxLine("Current: " + T_PRICE + lines[index] + T_RESET, boxWidth, leftPadding);
            if (f.kind == FieldKind::String) {
                printBoxLine("Format: " + f.desc, boxWidth, leftPadding);
            } else {
                printBoxLine("Range: " + std::to_string(f.minVal) + " - " + std::to_string(f.maxVal),
                             boxWidth, leftPadding);
            }
            if (hasError) {
                printBoxLine(T_LOSS + errorMsg + T_RESET, boxWidth, leftPadding);
            }
            printMidBorder(boxWidth, leftPadding);
            printBoxLine("Enter to confirm | Esc to cancel", boxWidth, leftPadding);
            printBottomBorder(boxWidth, leftPadding);

            std::cout << std::string(leftPadding, ' ') << "> " << buffer << std::flush;
            redraw = false;
        }

        int key = readKey();
        if (key == EOF) return false;
        if (key == 27) return false;

        if (key == 13 || key == 10) {
            if (f.kind == FieldKind::String) {
                if (!isValidPlayerName(buffer)) {
                    errorMsg = "Name must be up to 8 chars (A-Z, 0-9, _).";
                    hasError = true;
                    redraw = true;
                    continue;
                }
                if (buffer == lines[index]) return false;
                lines[index] = buffer;
                return true;
            } else {
                long long value = 0;
                if (!parseSaveInt(buffer, value)) {
                    errorMsg = "Enter a whole number.";
                    hasError = true;
                    redraw = true;
                    continue;
                }
                if (value < f.minVal || value > f.maxVal) {
                    errorMsg = "Must be between " + std::to_string(f.minVal) +
                               " and " + std::to_string(f.maxVal) + ".";
                    hasError = true;
                    redraw = true;
                    continue;
                }
                std::string normalized = std::to_string(value);
                if (normalized == lines[index]) return false;
                lines[index] = normalized;
                return true;
            }
        }

        if (key == 127 || key == 8) {
            if (!buffer.empty()) {
                buffer.pop_back();
                std::cout << "\b \b" << std::flush;
            }
            continue;
        }

        if (key >= 32 && key <= 126) {
            size_t maxLen = (f.kind == FieldKind::String) ? 8 : 11;
            if (buffer.size() < maxLen) {
                buffer.push_back(static_cast<char>(key));
                std::cout << static_cast<char>(key) << std::flush;
            }
        }
    }
}

struct Category {
    std::string title;
    std::vector<int> fields;
};

std::vector<Category> buildCategories() {
    std::vector<Category> cats;
    cats.push_back({"PLAYER & ECONOMY", {93, 0, 1, 14}});
    cats.push_back({"ITEMS & INVENTORY", {2, 3, 4, 5, 6, 7, 8, 9, 10, 90, 91}});
    cats.push_back({"STATISTICS", {11, 12, 13, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24,
                                   25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36}});
    cats.push_back({"ACHIEVEMENTS", gAchOrder});
    cats.push_back({"PROGRESSION & FLAGS", {87, 88, 89, 92}});
    return cats;
}

void runCategory(const Category& cat, std::vector<std::string>& lines,
                 const std::vector<std::string>& original, bool& eof) {
    size_t selected = 0;
    size_t offset = 0;
    const bool isAchievements = (cat.title == "ACHIEVEMENTS");

    while (true) {
        int termWidth = getTerminalWidth();
        int termHeight = getTerminalHeight();
        int boxWidth = std::min(76, termWidth - 4);
        int leftPadding = (termWidth - boxWidth) / 2;
        int maxRowWidth = std::max(1, boxWidth - 4);
        int pageSize = termHeight - 10;
        if (pageSize < 4) pageSize = 4;
        if (pageSize > 16) pageSize = 16;

        size_t total = cat.fields.size();
        if (selected >= total) selected = total - 1;
        if (selected < offset) offset = selected;
        if (selected >= offset + static_cast<size_t>(pageSize)) {
            offset = selected - static_cast<size_t>(pageSize) + 1;
        }
        if (offset + pageSize > total) {
            offset = (total > static_cast<size_t>(pageSize))
                         ? total - static_cast<size_t>(pageSize)
                         : 0;
        }

        clearScreen();
        printTopBorder(boxWidth, leftPadding);
        printBoxLine(T_TITLE + " " + cat.title + " " + T_RESET, boxWidth, leftPadding);

        std::string info = "Field " + std::to_string(selected + 1) + " of " + std::to_string(total);
        if (isAchievements) {
            int unlocked = 0;
            for (int idx : cat.fields) {
                if (lines[idx] == "1") ++unlocked;
            }
            info = "Unlocked: " + std::to_string(unlocked) + " / " + std::to_string(total) +
                   " | " + info;
        }
        printBoxLine(T_INFO + info + T_RESET, boxWidth, leftPadding);
        printMidBorder(boxWidth, leftPadding);

        for (int slot = 0; slot < pageSize; ++slot) {
            size_t pos = offset + static_cast<size_t>(slot);
            if (pos >= total) {
                printBoxLineLeft("", boxWidth, leftPadding);
                continue;
            }

            int idx = cat.fields[pos];
            const FieldDef& f = gFields[idx];
            bool isSel = (pos == selected);
            bool modified = (lines[idx] != original[idx]);
            std::string marker = isSel ? "► " : "  ";
            std::string row;

            if (f.kind == FieldKind::Achievement) {
                bool on = (lines[idx] == "1");
                std::string box = std::string("[") + (on ? "X" : " ") + "]";
                std::string label = box + " " + f.label;
                if (isSel) {
                    std::string plain = "  " + marker + padRight(label, 30) + f.desc;
                    if (modified) plain += "  *";
                    row = T_WIN + truncateVisible(plain, maxRowWidth) + T_RESET;
                } else {
                    std::string checkColor = on ? T_WIN : T_LOSS;
                    row = "  " + marker + checkColor + box + T_RESET + " " + f.label;
                    int padLen = 30 - visibleLength(label);
                    if (padLen < 1) padLen = 1;
                    row += std::string(padLen, ' ') + f.desc;
                    if (modified) row += "  " + T_PRICE + "*" + T_RESET;
                    row = truncateVisible(row, maxRowWidth);
                }
            } else if (f.kind == FieldKind::Bool) {
                bool on = (lines[idx] == "1");
                std::string box = std::string("[") + (on ? "X" : " ") + "]";
                if (isSel) {
                    std::string plain = "  " + marker + box + " " + f.label;
                    if (modified) plain += "  *";
                    row = T_WIN + truncateVisible(plain, maxRowWidth) + T_RESET;
                } else {
                    std::string checkColor = on ? T_WIN : T_LOSS;
                    row = "  " + marker + checkColor + box + T_RESET + " " + f.label;
                    if (modified) row += "  " + T_PRICE + "*" + T_RESET;
                    row = truncateVisible(row, maxRowWidth);
                }
            } else {
                std::string label = f.label + ":";
                if (isSel) {
                    std::string plain = "  " + marker + padRight(label, 28) + lines[idx];
                    if (modified) plain += "  *";
                    row = T_WIN + truncateVisible(plain, maxRowWidth) + T_RESET;
                } else {
                    std::string valueColor = (f.kind == FieldKind::String) ? T_SPECIAL : T_PRICE;
                    row = "  " + marker + padRight(label, 28) +
                          valueColor + lines[idx] + T_RESET;
                    if (modified) row += "  " + T_PRICE + "*" + T_RESET;
                    row = truncateVisible(row, maxRowWidth);
                }
            }

            printBoxLineLeft(row, boxWidth, leftPadding);
        }

        printMidBorder(boxWidth, leftPadding);
        std::string hint = isAchievements
                               ? "Up/Down move | Enter toggle | Esc back"
                               : "Up/Down move | Enter edit | Esc back";
        printBoxLine(hint, boxWidth, leftPadding);
        printBottomBorder(boxWidth, leftPadding);

        int key = readKey();
        if (key == EOF) {
            eof = true;
            return;
        }
        if (key == 27) return;

        if (key == KEY_UP) {
            if (selected > 0) --selected;
            else selected = total - 1;
        } else if (key == KEY_DOWN) {
            if (selected + 1 < total) ++selected;
            else selected = 0;
        } else if (key == KEY_LEFT) {
            if (selected >= static_cast<size_t>(pageSize)) selected -= static_cast<size_t>(pageSize);
            else selected = 0;
        } else if (key == KEY_RIGHT) {
            if (selected + static_cast<size_t>(pageSize) < total) {
                selected += static_cast<size_t>(pageSize);
            } else {
                selected = total - 1;
            }
        } else if (key == 13 || key == 10) {
            int idx = cat.fields[selected];
            const FieldDef& f = gFields[idx];
            if (f.kind == FieldKind::Bool || f.kind == FieldKind::Achievement) {
                lines[idx] = (lines[idx] == "1") ? "0" : "1";
            } else {
                promptFieldValue(idx, lines);
            }
        }
    }
}

bool linesEqual(const std::vector<std::string>& a, const std::vector<std::string>& b) {
    return a == b;
}

int countModified(const std::vector<std::string>& a, const std::vector<std::string>& b) {
    int count = 0;
    size_t n = std::min(a.size(), b.size());
    for (size_t i = 0; i < n; ++i) {
        if (a[i] != b[i]) ++count;
    }
    return count;
}

void printUsage(const char* prog) {
    std::cout << "Super Gambling II - Save File Editor\n\n"
              << "Usage:\n"
              << "  " << prog << " [--file <path>]\n"
              << "  " << prog << " <path>\n"
              << "  " << prog << " --help\n\n"
              << "If no path is given, the game's default save file is used:\n"
              << "  " << getDefaultSavePath() << "\n\n"
              << "Controls:\n"
              << "  Arrow keys  Navigate menus / scroll fields\n"
              << "  Enter       Select / edit / toggle\n"
              << "  Esc         Back / cancel\n";
}

} // namespace

int main(int argc, char* argv[]) {
    std::string savePath;
    bool pathGiven = false;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--help" || arg == "-h") {
            initFields();
            printUsage(argv[0]);
            return 0;
        }
        if ((arg == "--file" || arg == "-f") && i + 1 < argc) {
            savePath = argv[++i];
            pathGiven = true;
        } else if (!arg.empty() && arg[0] != '-' && !pathGiven) {
            savePath = arg;
            pathGiven = true;
        } else {
            std::cerr << "Unknown or incomplete argument: " << arg << "\n";
            printUsage(argv[0]);
            return 1;
        }
    }

    if (!pathGiven) savePath = getDefaultSavePath();

    initTerminal();
    initFields();

    std::vector<std::string> lines;
    std::vector<std::string> original;
    bool encrypted = true;
    std::string loadError;
    if (!loadSaveFile(savePath, lines, encrypted, loadError)) {
        clearScreen();
        int termWidth = getTerminalWidth();
        int boxWidth = std::min(68, termWidth - 4);
        int leftPadding = (termWidth - boxWidth) / 2;
        printTopBorder(boxWidth, leftPadding);
        printBoxLine(T_TITLE + " SAVE EDITOR " + T_RESET, boxWidth, leftPadding);
        printMidBorder(boxWidth, leftPadding);
        printBoxLine(T_LOSS + "FAILED TO LOAD SAVE" + T_RESET, boxWidth, leftPadding);
        printBoxLine(loadError, boxWidth, leftPadding);
        printBoxLine(T_INFO + savePath + T_RESET, boxWidth, leftPadding);
        printMidBorder(boxWidth, leftPadding);
        printBoxLine("Press Enter to exit", boxWidth, leftPadding);
        printBottomBorder(boxWidth, leftPadding);
        waitForEnter();
        return 1;
    }
    original = lines;

    std::vector<Category> categories = buildCategories();
    const int ACTION_SAVE = 100;
    const int ACTION_RELOAD = 101;
    const int ACTION_QUIT = 102;

    std::vector<std::pair<std::string, int>> options;
    for (size_t i = 0; i < categories.size(); ++i) {
        options.push_back({categories[i].title, static_cast<int>(i)});
    }
    options.push_back({"Save Changes", ACTION_SAVE});
    options.push_back({"Reload Save", ACTION_RELOAD});
    options.push_back({"Quit", ACTION_QUIT});

    int selected = 0;
    bool eof = false;

    while (!eof) {
        bool dirty = !linesEqual(lines, original);
        int modifiedCount = countModified(lines, original);

        int termWidth = getTerminalWidth();
        int boxWidth = std::min(66, termWidth - 4);
        int leftPadding = (termWidth - boxWidth) / 2;
        int innerWidth = boxWidth - 2;

        clearScreen();
        printTopBorder(boxWidth, leftPadding);
        printBoxLine(T_TITLE + " SAVE EDITOR " + T_RESET, boxWidth, leftPadding);

        // Summary line (name + prestige stars), styled like the game header.
        long long chips = 0;
        long long debt = 0;
        long long prestige = 0;
        parseSaveInt(lines[0], chips);
        parseSaveInt(lines[1], debt);
        parseSaveInt(lines[88], prestige);
        bool superEnding = (lines[86] == "1");

        std::string stars;
        for (int i = 0; i < prestige; ++i) stars += T_PRICE + "★" + T_RESET;
        if (superEnding) stars += T_PRICE + "★" + T_RESET;

        std::string nameDisplay = lines[93].empty() ? "(none)" : lines[93];
        std::string nameLine = "Name: " + T_SPECIAL + nameDisplay + T_RESET;
        if (!stars.empty()) nameLine += " " + stars;
        printBoxLine(nameLine, boxWidth, leftPadding);

        std::string moneyLine = "Chips: " + T_PRICE + formatNumber(chips) + T_RESET +
                                " | Debt: " + T_LOSS + formatNumber(debt) + T_RESET;
        printBoxLine(moneyLine, boxWidth, leftPadding);

        std::string modeLine = encrypted ? "Mode: Encrypted (VaultChip)" : "Mode: Plaintext";
        if (dirty) {
            modeLine += " | " + T_PRICE + "Modified: " +
                        std::to_string(modifiedCount) + T_RESET;
        } else {
            modeLine += " | " + T_INFO + "No changes" + T_RESET;
        }
        printBoxLine(T_INFO + modeLine + T_RESET, boxWidth, leftPadding);
        printMidBorder(boxWidth, leftPadding);

        for (size_t i = 0; i < options.size(); ++i) {
            bool isSelected = (static_cast<int>(i) == selected);
            int textLen = visibleLength(options[i].first);

            if (isSelected) {
                std::string color = (options[i].second == ACTION_QUIT) ? T_LOSS : T_WIN;
                std::string item = color + "► " + options[i].first + " ◄" + T_RESET;
                int itemLen = visibleLength(item);
                int leftSpace = (innerWidth - itemLen) / 2;
                int rightSpace = innerWidth - itemLen - leftSpace;
                if (leftSpace < 0) leftSpace = 0;
                if (rightSpace < 0) rightSpace = 0;
                std::string displayText = repeatStr(" ", leftSpace) + item + repeatStr(" ", rightSpace);
                std::cout << std::string(leftPadding, ' ') << "║" << displayText << "║" << std::endl;
            } else {
                int leftSpace = (innerWidth - textLen) / 2;
                int rightSpace = innerWidth - textLen - leftSpace;
                if (leftSpace < 0) leftSpace = 0;
                if (rightSpace < 0) rightSpace = 0;
                std::string displayText = repeatStr(" ", leftSpace) + options[i].first + repeatStr(" ", rightSpace);
                std::cout << std::string(leftPadding, ' ') << "║" << displayText << "║" << std::endl;
            }
        }

        printMidBorder(boxWidth, leftPadding);
        printBoxLine(T_INFO + "Save: " + savePath + T_RESET, boxWidth, leftPadding);
        printBoxLine("Arrow keys to navigate | Enter to select", boxWidth, leftPadding);
        printBottomBorder(boxWidth, leftPadding);

        int key = readKey();
        if (key == EOF) {
            eof = true;
            break;
        }

        if (key == KEY_UP) {
            selected = (selected > 0) ? selected - 1 : static_cast<int>(options.size()) - 1;
        } else if (key == KEY_DOWN) {
            selected = (selected + 1) % static_cast<int>(options.size());
        } else if (key == 13 || key == 10) {
            int action = options[selected].second;

            if (action >= 0 && action < static_cast<int>(categories.size())) {
                runCategory(categories[action], lines, original, eof);
            } else if (action == ACTION_SAVE) {
                if (!dirty) {
                    showMessage("NO CHANGES", "There are no unsaved changes to write.");
                } else {
                    std::string backupNote;
                    std::string saveError;
                    if (saveSaveFile(savePath, lines, encrypted, backupNote, saveError)) {
                        original = lines;
                        std::string msg = "Saved " + savePath + "\n";
                        msg += encrypted ? "Format: Encrypted (VaultChip)" : "Format: Plaintext";
                        if (!backupNote.empty()) {
                            msg += "\nBackup: " + backupNote;
                        }
                        showMessage("SAVE COMPLETE", msg);
                    } else {
                        showMessage("SAVE FAILED", saveError);
                    }
                }
            } else if (action == ACTION_RELOAD) {
                bool proceed = true;
                if (dirty) {
                    proceed = confirmDialog("UNSAVED CHANGES",
                                            "Discard unsaved changes and reload from disk?",
                                            "Keep Editing", "Discard & Reload");
                }
                if (proceed) {
                    std::vector<std::string> reloaded;
                    bool reloadedEncrypted = encrypted;
                    std::string reloadError;
                    if (loadSaveFile(savePath, reloaded, reloadedEncrypted, reloadError)) {
                        lines = reloaded;
                        original = lines;
                        encrypted = reloadedEncrypted;
                        showMessage("RELOADED", "Reloaded save from disk.");
                    } else {
                        showMessage("RELOAD FAILED", reloadError);
                    }
                }
            } else if (action == ACTION_QUIT) {
                if (dirty) {
                    if (confirmDialog("UNSAVED CHANGES", "Quit without saving your changes?",
                                      "Keep Editing", "Discard & Quit")) {
                        eof = true;
                    }
                } else {
                    eof = true;
                }
            }
        } else if (key == 27) {
            if (dirty) {
                if (confirmDialog("UNSAVED CHANGES", "Quit without saving your changes?",
                                  "Keep Editing", "Discard & Quit")) {
                    eof = true;
                }
            } else {
                eof = true;
            }
        }
    }

    clearScreen();
    return 0;
}

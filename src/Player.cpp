#include "Player.h"
#include "Utils.h"
#include <fstream>
#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <cstdint>
#include <cstdio>
#include <cctype>
#include <climits>
#include <limits>
#include <stdexcept>

#ifdef _WIN32
#include <windows.h>
#endif

int totalChips = 250;
int totalDebt = STARTING_DEBT;
bool hasLuckyCharm = false;
bool hasLuckyStreak = false;
bool hasInsurancePolicy = false;
bool hasHighRollerChip = false;
bool hasDebtCollectorsCut = false;
int cardCounterCount = 0;
int stackedDeckCount = 0;
int mulliganCount = 0;
int housesMercyCount = 0;
int gamesPlayed = 0;
int gamesWon = 0;
int gamesLost = 0;
bool hasBeatenGame = false;

int currentWinStreak = 0;
int currentLossStreak = 0;
int longestWinStreak = 0;
int longestLossStreak = 0;
int biggestWin = 0;
int biggestLoss = 0;
int biggestBet = 0;
int totalChipsWon = 0;
int totalChipsLost = 0;
int totalWagered = 0;
int blackjacksHit = 0;
int playerBusts = 0;
int dealerBusts = 0;
int pushes = 0;
int allInsMade = 0;
int totalDebtPaid = 0;
int highestChipsEver = 250;
int totalSpent = 0;
int handsSincePrestige = 0;

int currentAllInWinStreak = 0;
int currentNoItemWinStreak = 0;
bool wasBrokeSinceLastWin = false;

int nameChangeCount = 0;
int prestigeLevel = 0;
bool prestigeReady = false;

bool hasDealersCut = false;
int iouCount = 0;

bool superGamblingEndingSeen = false;

std::string playerName = "";

bool ach_firstSteps = false;
bool ach_firstWin = false;
bool ach_firstLoss = false;
bool ach_firstPush = false;
bool ach_onARoll = false;
bool ach_unstoppable = false;
bool ach_houseWatching = false;
bool ach_roughNight = false;
bool ach_rockBottom = false;
bool ach_pocketChange = false;
bool ach_comfortable = false;
bool ach_highRoller = false;
bool ach_millionaire = false;
bool ach_allIn = false;
bool ach_yolo = false;
bool ach_twentyOne = false;
bool ach_twiceAsNice = false;
bool ach_bust = false;
bool ach_houseAlwaysWins = false;
bool ach_debtFree = false;
bool ach_shopper = false;
bool ach_firstPayment = false;
bool ach_almostFree = false;
bool ach_halfway = false;
bool ach_bailout = false;
bool ach_dealersBane = false;
bool ach_patience = false;
bool ach_whale = false;
bool ach_soldEverything = false;
bool ach_risingStar = false;
bool ach_ascended = false;
bool ach_gambler = false;
bool ach_collector = false;
bool ach_bigSpender = false;
bool ach_untouchable = false;
bool ach_snakeEyes = false;
bool ach_perfectBlackjack = false;
bool ach_cleanSlate = false;
bool ach_highStakes = false;
bool ach_completionist = false;

bool ach_clutch = false;
bool ach_closeCall = false;
bool ach_mercyKiller = false;
bool ach_doubleOrNothing = false;
bool ach_perfectionist = false;
bool ach_ghost = false;
bool ach_comebackKid = false;
bool ach_debtSpecialist = false;
bool ach_fullHouse = false;
bool ach_superGambling = false;

#if WITH_SAVE_CRYPTO
static const bool DISABLE_SAVE_ENCRYPTION = false;
#else
static const bool DISABLE_SAVE_ENCRYPTION = true;
#endif
static const std::string SAVE_KEY = "SuperGamblingII";

class VaultChip {
public:
    static std::string encrypt(const std::string& plaintext, const std::string& key) {
        std::vector<uint8_t> bytes(plaintext.begin(), plaintext.end());
        std::vector<uint8_t> out = transform(bytes, key, 0);
        return encodePrintable(out);
    }

    static std::string decrypt(const std::string& ciphertext, const std::string& key) {
        std::vector<uint8_t> bytes = decodePrintable(ciphertext);
        std::vector<uint8_t> out = transform(bytes, key, 1);
        return std::string(out.begin(), out.end());
    }

private:
    static const std::string& base64Chars() {
        static const std::string chars =
            "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
            "abcdefghijklmnopqrstuvwxyz"
            "0123456789+/";
        return chars;
    }

    static uint8_t nextKeystream(uint32_t& state) {
        state ^= state << 13;
        state ^= state >> 17;
        state ^= state << 5;
        state = state * 2654435761u + 0x9E3779B9u;
        return static_cast<uint8_t>((state >> 16) & 0xFF);
    }

    static std::vector<uint8_t> buildSBox(const std::string& key) {
        std::vector<uint8_t> sbox(256);
        for (int i = 0; i < 256; ++i) sbox[i] = static_cast<uint8_t>(i);

        uint32_t seed = 0x12345678u;
        for (size_t i = 0; i < key.size(); ++i) {
            seed = seed * 31u + static_cast<uint8_t>(key[i]) + 0x7F4A7C15u;
            seed ^= (seed >> 11);
        }
        if (key.empty()) seed = 0xDEADBEEF;

        for (int pass = 0; pass < 4; ++pass) {
            for (int i = 255; i > 0; --i) {
                uint32_t r = seed;
                r ^= r << 13; r ^= r >> 17; r ^= r << 5;
                seed = r;
                int j = r % (i + 1);
                std::swap(sbox[i], sbox[j]);
            }
        }
        return sbox;
    }

    static std::vector<uint8_t> transform(const std::vector<uint8_t>& input,
                                          const std::string& key, int mode) {
        if (key.empty()) throw std::invalid_argument("Key cannot be empty");

        std::vector<uint8_t> sbox = buildSBox(key);

        std::vector<uint8_t> invSbox(256);
        for (int i = 0; i < 256; ++i) invSbox[sbox[i]] = static_cast<uint8_t>(i);

        uint32_t state = 0xC0FFEE11u;
        for (size_t i = 0; i < key.size(); ++i) {
            state = state * 16777619u ^ static_cast<uint8_t>(key[i]);
        }

        std::vector<uint8_t> out(input.size());
        uint8_t chain = 0xA5;

        for (size_t i = 0; i < input.size(); ++i) {
            uint8_t ks = nextKeystream(state);
            uint8_t pos = static_cast<uint8_t>(i & 0xFF);

            if (mode == 0) {
                uint8_t mixed = sbox[(input[i] + pos + chain) & 0xFF];
                uint8_t result = static_cast<uint8_t>((mixed + ks) & 0xFF);
                out[i] = result;
                chain = result;
            } else {
                uint8_t mixed = static_cast<uint8_t>((input[i] - ks) & 0xFF);
                uint8_t result = invSbox[mixed];
                result = static_cast<uint8_t>((result - pos - chain) & 0xFF);
                out[i] = result;
                chain = input[i];
            }
        }
        return out;
    }

    static std::string encodePrintable(const std::vector<uint8_t>& data) {
        const std::string& chars = base64Chars();
        std::string encoded;
        unsigned int val = 0;
        int valb = -6;

        for (uint8_t c : data) {
            val = (val << 8) + c;
            valb += 8;
            while (valb >= 0) {
                encoded.push_back(chars[(val >> valb) & 0x3Fu]);
                valb -= 6;
            }
        }

        if (valb > -6) {
            encoded.push_back(chars[((val << 8) >> (valb + 8)) & 0x3Fu]);
        }

        while (encoded.size() % 4) {
            encoded.push_back('=');
        }

        return encoded;
    }

    static std::vector<uint8_t> decodePrintable(const std::string& encoded) {
        const std::string& chars = base64Chars();
        std::vector<uint8_t> decoded;
        std::vector<int> T(256, -1);

        for (int i = 0; i < 64; i++) {
            T[static_cast<unsigned char>(chars[i])] = i;
        }

        unsigned int val = 0;
        int valb = -8;

        for (unsigned char c : encoded) {
            if (T[c] == -1) break;
            val = (val << 6) + static_cast<unsigned int>(T[c]);
            valb += 6;
            if (valb >= 0) {
                decoded.push_back(static_cast<uint8_t>((val >> valb) & 0xFFu));
                valb -= 8;
            }
        }

        return decoded;
    }
};

int addClamped(int current, long long delta) {
    if (delta <= 0) return current;
    long long result = (long long)current + delta;
    if (result > MAX_CHIPS) return MAX_CHIPS;
    return (int)result;
}

int subClamped(int current, long long delta) {
    if (delta <= 0) return current;
    long long result = (long long)current - delta;
    if (result < 0) return 0;
    return (int)result;
}

int getStartingDebt(int level) {
    switch (level) {
        case 0: return 100000;
        case 1: return 150000;
        case 2: return 350000;
        case 3: return 550000;
        case 4: return 800000;
        default: return 1000000;
    }
}

bool hasAchievement(const std::string& id) {
    if (id == "first_steps") return ach_firstSteps;
    if (id == "first_win") return ach_firstWin;
    if (id == "first_loss") return ach_firstLoss;
    if (id == "first_push") return ach_firstPush;
    if (id == "on_a_roll") return ach_onARoll;
    if (id == "unstoppable") return ach_unstoppable;
    if (id == "house_watching") return ach_houseWatching;
    if (id == "rough_night") return ach_roughNight;
    if (id == "rock_bottom") return ach_rockBottom;
    if (id == "pocket_change") return ach_pocketChange;
    if (id == "comfortable") return ach_comfortable;
    if (id == "high_roller") return ach_highRoller;
    if (id == "millionaire") return ach_millionaire;
    if (id == "all_in") return ach_allIn;
    if (id == "yolo") return ach_yolo;
    if (id == "twenty_one") return ach_twentyOne;
    if (id == "twice_as_nice") return ach_twiceAsNice;
    if (id == "bust") return ach_bust;
    if (id == "house_always_wins") return ach_houseAlwaysWins;
    if (id == "debt_free") return ach_debtFree;
    if (id == "shopper") return ach_shopper;
    if (id == "first_payment") return ach_firstPayment;
    if (id == "almost_free") return ach_almostFree;
    if (id == "halfway") return ach_halfway;
    if (id == "bailout") return ach_bailout;
    if (id == "dealers_bane") return ach_dealersBane;
    if (id == "patience") return ach_patience;
    if (id == "whale") return ach_whale;
    if (id == "sold_everything") return ach_soldEverything;
    if (id == "rising_star") return ach_risingStar;
    if (id == "ascended") return ach_ascended;
    if (id == "gambler") return ach_gambler;
    if (id == "collector") return ach_collector;
    if (id == "big_spender") return ach_bigSpender;
    if (id == "untouchable") return ach_untouchable;
    if (id == "snake_eyes") return ach_snakeEyes;
    if (id == "perfect_blackjack") return ach_perfectBlackjack;
    if (id == "clean_slate") return ach_cleanSlate;
    if (id == "high_stakes") return ach_highStakes;
    if (id == "completionist") return ach_completionist;
    if (id == "clutch") return ach_clutch;
    if (id == "close_call") return ach_closeCall;
    if (id == "mercy_killer") return ach_mercyKiller;
    if (id == "double_or_nothing") return ach_doubleOrNothing;
    if (id == "perfectionist") return ach_perfectionist;
    if (id == "ghost") return ach_ghost;
    if (id == "comeback_kid") return ach_comebackKid;
    if (id == "debt_specialist") return ach_debtSpecialist;
    if (id == "full_house") return ach_fullHouse;
    if (id == "super_gambling") return ach_superGambling;
    return false;
}

bool allAchievementsUnlocked() {
    return ach_firstSteps && ach_firstWin && ach_firstLoss && ach_firstPush &&
           ach_onARoll && ach_unstoppable && ach_houseWatching &&
           ach_roughNight && ach_rockBottom &&
           ach_pocketChange && ach_comfortable && ach_highRoller && ach_millionaire &&
           ach_allIn && ach_yolo && ach_twentyOne && ach_twiceAsNice && ach_bust &&
           ach_houseAlwaysWins && ach_debtFree &&
           ach_shopper && ach_firstPayment && ach_almostFree && ach_halfway &&
           ach_bailout && ach_dealersBane && ach_patience && ach_whale &&
           ach_soldEverything && ach_risingStar && ach_ascended &&
           ach_gambler && ach_collector && ach_bigSpender && ach_untouchable &&
           ach_snakeEyes && ach_perfectBlackjack && ach_cleanSlate && ach_highStakes &&
           ach_clutch && ach_closeCall && ach_mercyKiller && ach_doubleOrNothing &&
           ach_perfectionist && ach_ghost && ach_comebackKid &&
           ach_debtSpecialist && ach_fullHouse;
}

bool ownsEveryItem() {
    return hasLuckyCharm && hasLuckyStreak && hasInsurancePolicy &&
           hasHighRollerChip && hasDebtCollectorsCut &&
           cardCounterCount >= 3 && stackedDeckCount >= 3 &&
           mulliganCount >= 3 && housesMercyCount >= 3;
}

void checkSuperGambling() {
    if (ach_superGambling) return;
    if (prestigeLevel < 5) return;
    if (totalDebt > 0) return;
    if (!ach_completionist) return;
    if (!ownsEveryItem()) return;
    ach_superGambling = true;
}

void unlockAchievement(const std::string& id) {
    if (id == "first_steps") ach_firstSteps = true;
    else if (id == "first_win") ach_firstWin = true;
    else if (id == "first_loss") ach_firstLoss = true;
    else if (id == "first_push") ach_firstPush = true;
    else if (id == "on_a_roll") ach_onARoll = true;
    else if (id == "unstoppable") ach_unstoppable = true;
    else if (id == "house_watching") ach_houseWatching = true;
    else if (id == "rough_night") ach_roughNight = true;
    else if (id == "rock_bottom") ach_rockBottom = true;
    else if (id == "pocket_change") ach_pocketChange = true;
    else if (id == "comfortable") ach_comfortable = true;
    else if (id == "high_roller") ach_highRoller = true;
    else if (id == "millionaire") ach_millionaire = true;
    else if (id == "all_in") ach_allIn = true;
    else if (id == "yolo") ach_yolo = true;
    else if (id == "twenty_one") ach_twentyOne = true;
    else if (id == "twice_as_nice") ach_twiceAsNice = true;
    else if (id == "bust") ach_bust = true;
    else if (id == "house_always_wins") ach_houseAlwaysWins = true;
    else if (id == "debt_free") ach_debtFree = true;
    else if (id == "shopper") ach_shopper = true;
    else if (id == "first_payment") ach_firstPayment = true;
    else if (id == "almost_free") ach_almostFree = true;
    else if (id == "halfway") ach_halfway = true;
    else if (id == "bailout") ach_bailout = true;
    else if (id == "dealers_bane") ach_dealersBane = true;
    else if (id == "patience") ach_patience = true;
    else if (id == "whale") ach_whale = true;
    else if (id == "sold_everything") ach_soldEverything = true;
    else if (id == "rising_star") ach_risingStar = true;
    else if (id == "ascended") ach_ascended = true;
    else if (id == "gambler") ach_gambler = true;
    else if (id == "collector") ach_collector = true;
    else if (id == "big_spender") ach_bigSpender = true;
    else if (id == "untouchable") ach_untouchable = true;
    else if (id == "snake_eyes") ach_snakeEyes = true;
    else if (id == "perfect_blackjack") ach_perfectBlackjack = true;
    else if (id == "clean_slate") ach_cleanSlate = true;
    else if (id == "high_stakes") ach_highStakes = true;
    else if (id == "completionist") ach_completionist = true;
    else if (id == "clutch") ach_clutch = true;
    else if (id == "close_call") ach_closeCall = true;
    else if (id == "mercy_killer") ach_mercyKiller = true;
    else if (id == "double_or_nothing") ach_doubleOrNothing = true;
    else if (id == "perfectionist") ach_perfectionist = true;
    else if (id == "ghost") ach_ghost = true;
    else if (id == "comeback_kid") ach_comebackKid = true;
    else if (id == "debt_specialist") ach_debtSpecialist = true;
    else if (id == "full_house") ach_fullHouse = true;
    else if (id == "super_gambling") ach_superGambling = true;

    if (id != "completionist" && id != "super_gambling" && !ach_completionist && allAchievementsUnlocked()) {
        ach_completionist = true;
    }
    if (id != "super_gambling") {
        checkSuperGambling();
    }
}

void applyPrestige() {
    if (!prestigeReady) return;
    if (prestigeLevel >= 5) return;
    totalChips = 250;
    prestigeLevel++;
    totalDebt = getStartingDebt(prestigeLevel);
    currentWinStreak = 0;
    currentLossStreak = 0;
    currentAllInWinStreak = 0;
    currentNoItemWinStreak = 0;
    wasBrokeSinceLastWin = false;
    prestigeReady = false;
    handsSincePrestige = 0;

    if (prestigeLevel >= 3 && !ach_risingStar) {
        unlockAchievement("rising_star");
    }
    if (prestigeLevel >= 5 && !ach_ascended) {
        unlockAchievement("ascended");
    }
    if (!ach_cleanSlate) {
        unlockAchievement("clean_slate");
    }

    checkSuperGambling();
}

static const size_t SAVE_FIELD_COUNT = 94;

static bool parseSaveInt(const std::string& s, long long& value) {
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

static bool isSaveBoolField(size_t index) {
    if (index >= 2 && index <= 6) return true;
    if (index == 14 || index == 36) return true;
    if (index >= 37 && index <= 86) return true;
    if (index == 89 || index == 90 || index == 92) return true;
    return false;
}

static bool isValidPlayerName(const std::string& name) {
    if (name.size() > 8) return false;
    for (char c : name) {
        unsigned char uc = static_cast<unsigned char>(c);
        if (!std::isalnum(uc) && c != '_') return false;
    }
    return true;
}

static bool splitSaveLines(const std::string& plain, std::vector<std::string>& lines) {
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

static bool validSaveLines(const std::vector<std::string>& lines) {
    if (lines.size() != SAVE_FIELD_COUNT) return false;

    const long long maxInt = std::numeric_limits<int>::max();
    for (size_t i = 0; i + 1 < SAVE_FIELD_COUNT; ++i) {
        long long value = 0;
        if (!parseSaveInt(lines[i], value)) return false;
        if (value < 0 || value > maxInt) return false;
        if (isSaveBoolField(i) && value != 0 && value != 1) return false;
        if (i == 0 && value > MAX_CHIPS) return false;
        if (i >= 7 && i <= 10 && value > 3) return false;
        if (i == 88 && value > 5) return false;
    }

    return isValidPlayerName(lines[93]);
}

void saveGame() {
    std::ostringstream plain;
    plain << totalChips << "\n";
    plain << totalDebt << "\n";
    plain << hasLuckyCharm << "\n";
    plain << hasLuckyStreak << "\n";
    plain << hasInsurancePolicy << "\n";
    plain << hasHighRollerChip << "\n";
    plain << hasDebtCollectorsCut << "\n";
    plain << cardCounterCount << "\n";
    plain << stackedDeckCount << "\n";
    plain << mulliganCount << "\n";
    plain << housesMercyCount << "\n";
    plain << gamesPlayed << "\n";
    plain << gamesWon << "\n";
    plain << gamesLost << "\n";
    plain << hasBeatenGame << "\n";
    plain << currentWinStreak << "\n";
    plain << currentLossStreak << "\n";
    plain << longestWinStreak << "\n";
    plain << longestLossStreak << "\n";
    plain << biggestWin << "\n";
    plain << biggestLoss << "\n";
    plain << biggestBet << "\n";
    plain << totalChipsWon << "\n";
    plain << totalChipsLost << "\n";
    plain << totalWagered << "\n";
    plain << blackjacksHit << "\n";
    plain << playerBusts << "\n";
    plain << dealerBusts << "\n";
    plain << pushes << "\n";
    plain << allInsMade << "\n";
    plain << totalDebtPaid << "\n";
    plain << highestChipsEver << "\n";
    plain << totalSpent << "\n";
    plain << handsSincePrestige << "\n";
    plain << currentAllInWinStreak << "\n";
    plain << currentNoItemWinStreak << "\n";
    plain << wasBrokeSinceLastWin << "\n";
    plain << ach_firstSteps << "\n";
    plain << ach_firstWin << "\n";
    plain << ach_firstLoss << "\n";
    plain << ach_firstPush << "\n";
    plain << ach_onARoll << "\n";
    plain << ach_unstoppable << "\n";
    plain << ach_houseWatching << "\n";
    plain << ach_roughNight << "\n";
    plain << ach_rockBottom << "\n";
    plain << ach_pocketChange << "\n";
    plain << ach_comfortable << "\n";
    plain << ach_highRoller << "\n";
    plain << ach_millionaire << "\n";
    plain << ach_allIn << "\n";
    plain << ach_yolo << "\n";
    plain << ach_twentyOne << "\n";
    plain << ach_twiceAsNice << "\n";
    plain << ach_bust << "\n";
    plain << ach_houseAlwaysWins << "\n";
    plain << ach_debtFree << "\n";
    plain << ach_shopper << "\n";
    plain << ach_firstPayment << "\n";
    plain << ach_almostFree << "\n";
    plain << ach_halfway << "\n";
    plain << ach_bailout << "\n";
    plain << ach_dealersBane << "\n";
    plain << ach_patience << "\n";
    plain << ach_whale << "\n";
    plain << ach_soldEverything << "\n";
    plain << ach_risingStar << "\n";
    plain << ach_ascended << "\n";
    plain << ach_gambler << "\n";
    plain << ach_collector << "\n";
    plain << ach_bigSpender << "\n";
    plain << ach_untouchable << "\n";
    plain << ach_snakeEyes << "\n";
    plain << ach_perfectBlackjack << "\n";
    plain << ach_cleanSlate << "\n";
    plain << ach_highStakes << "\n";
    plain << ach_completionist << "\n";
    plain << ach_clutch << "\n";
    plain << ach_closeCall << "\n";
    plain << ach_mercyKiller << "\n";
    plain << ach_doubleOrNothing << "\n";
    plain << ach_perfectionist << "\n";
    plain << ach_ghost << "\n";
    plain << ach_comebackKid << "\n";
    plain << ach_debtSpecialist << "\n";
    plain << ach_fullHouse << "\n";
    plain << ach_superGambling << "\n";
    plain << nameChangeCount << "\n";
    plain << prestigeLevel << "\n";
    plain << prestigeReady << "\n";
    plain << hasDealersCut << "\n";
    plain << iouCount << "\n";
    plain << superGamblingEndingSeen << "\n";
    plain << playerName << "\n";

    std::string data = DISABLE_SAVE_ENCRYPTION ? plain.str() : VaultChip::encrypt(plain.str(), SAVE_KEY);

    std::string savePath = getSaveFilePath();
    std::string tempPath = savePath + ".tmp";

    std::ofstream saveFile(tempPath, std::ios::binary | std::ios::trunc);
    if (!saveFile.is_open()) {
        std::cerr << "Warning: could not open save file for writing: " << tempPath << std::endl;
        return;
    }

    saveFile.write(data.data(), data.size());
    saveFile.flush();
    bool writeOk = saveFile.good();
    saveFile.close();

    if (!writeOk) {
        std::remove(tempPath.c_str());
        std::cerr << "Warning: failed to write save file: " << tempPath << std::endl;
        return;
    }

#ifdef _WIN32
    if (!MoveFileExA(tempPath.c_str(), savePath.c_str(),
                     MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        std::remove(tempPath.c_str());
        std::cerr << "Warning: failed to update save file: " << savePath << std::endl;
    }
#else
    if (std::rename(tempPath.c_str(), savePath.c_str()) != 0) {
        std::remove(tempPath.c_str());
        std::cerr << "Warning: failed to update save file: " << savePath << std::endl;
    }
#endif
}

bool loadGame() {
    std::ifstream saveFile(getSaveFilePath(), std::ios::binary);
    if (!saveFile.is_open()) return false;

    std::string data((std::istreambuf_iterator<char>(saveFile)),
                     std::istreambuf_iterator<char>());
    if (saveFile.bad()) return false;
    saveFile.close();
    if (data.empty()) return false;

    std::string plain;
    if (DISABLE_SAVE_ENCRYPTION) {
        plain = data;
    } else {
        try {
            plain = VaultChip::decrypt(data, SAVE_KEY);
        } catch (...) {
            return false;
        }
    }

    std::vector<std::string> lines;
    if (!splitSaveLines(plain, lines) || !validSaveLines(lines)) {
        return false;
    }

    std::istringstream stream(plain);

    stream >> totalChips;
    stream >> totalDebt;
    stream >> hasLuckyCharm;
    stream >> hasLuckyStreak;
    stream >> hasInsurancePolicy;
    stream >> hasHighRollerChip;
    stream >> hasDebtCollectorsCut;
    stream >> cardCounterCount;
    stream >> stackedDeckCount;
    stream >> mulliganCount;
    stream >> housesMercyCount;
    stream >> gamesPlayed;
    stream >> gamesWon;
    stream >> gamesLost;
    stream >> hasBeatenGame;
    stream >> currentWinStreak;
    stream >> currentLossStreak;
    stream >> longestWinStreak;
    stream >> longestLossStreak;
    stream >> biggestWin;
    stream >> biggestLoss;
    stream >> biggestBet;
    stream >> totalChipsWon;
    stream >> totalChipsLost;
    stream >> totalWagered;
    stream >> blackjacksHit;
    stream >> playerBusts;
    stream >> dealerBusts;
    stream >> pushes;
    stream >> allInsMade;
    stream >> totalDebtPaid;
    stream >> highestChipsEver;
    stream >> totalSpent;
    stream >> handsSincePrestige;
    stream >> currentAllInWinStreak;
    stream >> currentNoItemWinStreak;
    stream >> wasBrokeSinceLastWin;
    stream >> ach_firstSteps;
    stream >> ach_firstWin;
    stream >> ach_firstLoss;
    stream >> ach_firstPush;
    stream >> ach_onARoll;
    stream >> ach_unstoppable;
    stream >> ach_houseWatching;
    stream >> ach_roughNight;
    stream >> ach_rockBottom;
    stream >> ach_pocketChange;
    stream >> ach_comfortable;
    stream >> ach_highRoller;
    stream >> ach_millionaire;
    stream >> ach_allIn;
    stream >> ach_yolo;
    stream >> ach_twentyOne;
    stream >> ach_twiceAsNice;
    stream >> ach_bust;
    stream >> ach_houseAlwaysWins;
    stream >> ach_debtFree;
    stream >> ach_shopper;
    stream >> ach_firstPayment;
    stream >> ach_almostFree;
    stream >> ach_halfway;
    stream >> ach_bailout;
    stream >> ach_dealersBane;
    stream >> ach_patience;
    stream >> ach_whale;
    stream >> ach_soldEverything;
    stream >> ach_risingStar;
    stream >> ach_ascended;
    stream >> ach_gambler;
    stream >> ach_collector;
    stream >> ach_bigSpender;
    stream >> ach_untouchable;
    stream >> ach_snakeEyes;
    stream >> ach_perfectBlackjack;
    stream >> ach_cleanSlate;
    stream >> ach_highStakes;
    stream >> ach_completionist;
    stream >> ach_clutch;
    stream >> ach_closeCall;
    stream >> ach_mercyKiller;
    stream >> ach_doubleOrNothing;
    stream >> ach_perfectionist;
    stream >> ach_ghost;
    stream >> ach_comebackKid;
    stream >> ach_debtSpecialist;
    stream >> ach_fullHouse;
    stream >> ach_superGambling;
    stream >> nameChangeCount;
    stream >> prestigeLevel;
    stream >> prestigeReady;
    stream >> hasDealersCut;
    stream >> iouCount;
    stream >> superGamblingEndingSeen;

    if (!stream) return false;
    playerName = lines[93];
    return true;
}
#include "Player.h"
#include <fstream>
#include <string>
#include <sstream>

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

int nameChangeCount = 0;
int prestigeLevel = 0;
bool prestigeReady = false;

bool hasDealersCut = false;
int iouCount = 0;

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

static const bool DISABLE_SAVE_ENCRYPTION = false;
static const std::string SAVE_KEY = "SuperGamblingII";

std::string xorCipher(const std::string& data, const std::string& key) {
    std::string result = data;
    for (size_t i = 0; i < data.size(); ++i) {
        result[i] = data[i] ^ key[i % key.size()];
    }
    return result;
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
           ach_snakeEyes && ach_perfectBlackjack && ach_cleanSlate && ach_highStakes;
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

    if (id != "completionist" && !ach_completionist && allAchievementsUnlocked()) {
        ach_completionist = true;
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
    plain << nameChangeCount << "\n";
    plain << prestigeLevel << "\n";
    plain << prestigeReady << "\n";
    plain << hasDealersCut << "\n";
    plain << iouCount << "\n";
    plain << playerName << "\n";

    std::string data = DISABLE_SAVE_ENCRYPTION ? plain.str() : xorCipher(plain.str(), SAVE_KEY);

    std::ofstream saveFile("save.sav", std::ios::binary);
    if (saveFile.is_open()) {
        saveFile.write(data.data(), data.size());
        saveFile.close();
    }
}

void loadGame() {
    std::ifstream saveFile("save.sav", std::ios::binary);
    if (saveFile.is_open()) {
        std::string data((std::istreambuf_iterator<char>(saveFile)),
                         std::istreambuf_iterator<char>());
        saveFile.close();

        std::string plain = DISABLE_SAVE_ENCRYPTION ? data : xorCipher(data, SAVE_KEY);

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
        stream >> nameChangeCount;
        stream >> prestigeLevel;
        stream >> prestigeReady;
        stream >> hasDealersCut;
        stream >> iouCount;
        stream >> playerName;
    }
}
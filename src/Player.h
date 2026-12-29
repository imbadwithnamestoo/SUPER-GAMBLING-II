#pragma once
#include <string>

#ifndef SAVE_FILE_NAME
#define SAVE_FILE_NAME "save.vc"
#endif
#ifndef WITH_SAVE_CRYPTO
#define WITH_SAVE_CRYPTO 1
#endif

const int STARTING_DEBT = 100000;
const int MAX_CHIPS = 2000000000;
const std::string GAME_VERSION = "V1.5.1";

extern int totalChips;
extern int totalDebt;
extern bool hasLuckyCharm;
extern bool hasLuckyStreak;
extern bool hasInsurancePolicy;
extern bool hasHighRollerChip;
extern bool hasDebtCollectorsCut;
extern int cardCounterCount;
extern int stackedDeckCount;
extern int mulliganCount;
extern int housesMercyCount;
extern int gamesPlayed;
extern int gamesWon;
extern int gamesLost;
extern bool hasBeatenGame;

extern int currentWinStreak;
extern int currentLossStreak;
extern int longestWinStreak;
extern int longestLossStreak;
extern int biggestWin;
extern int biggestLoss;
extern int biggestBet;
extern int totalChipsWon;
extern int totalChipsLost;
extern int totalWagered;
extern int blackjacksHit;
extern int playerBusts;
extern int dealerBusts;
extern int pushes;
extern int allInsMade;
extern int totalDebtPaid;
extern int highestChipsEver;
extern int totalSpent;
extern int handsSincePrestige;

extern int currentAllInWinStreak;
extern int currentNoItemWinStreak;
extern bool wasBrokeSinceLastWin;

extern int nameChangeCount;
extern int prestigeLevel;
extern bool prestigeReady;

extern bool hasDealersCut;
extern int iouCount;

extern bool superGamblingEndingSeen;

extern std::string playerName;

extern bool ach_firstSteps;
extern bool ach_firstWin;
extern bool ach_firstLoss;
extern bool ach_firstPush;
extern bool ach_onARoll;
extern bool ach_unstoppable;
extern bool ach_houseWatching;
extern bool ach_roughNight;
extern bool ach_rockBottom;
extern bool ach_pocketChange;
extern bool ach_comfortable;
extern bool ach_highRoller;
extern bool ach_millionaire;
extern bool ach_allIn;
extern bool ach_yolo;
extern bool ach_twentyOne;
extern bool ach_twiceAsNice;
extern bool ach_bust;
extern bool ach_houseAlwaysWins;
extern bool ach_debtFree;
extern bool ach_shopper;
extern bool ach_firstPayment;
extern bool ach_almostFree;
extern bool ach_halfway;
extern bool ach_bailout;
extern bool ach_dealersBane;
extern bool ach_patience;
extern bool ach_whale;
extern bool ach_soldEverything;
extern bool ach_risingStar;
extern bool ach_ascended;
extern bool ach_gambler;
extern bool ach_collector;
extern bool ach_bigSpender;
extern bool ach_untouchable;
extern bool ach_snakeEyes;
extern bool ach_perfectBlackjack;
extern bool ach_cleanSlate;
extern bool ach_highStakes;
extern bool ach_completionist;

extern bool ach_clutch;
extern bool ach_closeCall;
extern bool ach_mercyKiller;
extern bool ach_doubleOrNothing;
extern bool ach_perfectionist;
extern bool ach_ghost;
extern bool ach_comebackKid;
extern bool ach_debtSpecialist;
extern bool ach_fullHouse;
extern bool ach_superGambling;

int getStartingDebt(int level);

int addClamped(int current, long long delta);
int subClamped(int current, long long delta);

void saveGame();
bool loadGame();

bool hasAchievement(const std::string& id);
void unlockAchievement(const std::string& id);
bool ownsEveryItem();
void checkSuperGambling();

void applyPrestige();
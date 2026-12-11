#include "Achievements.h"
#include "UI.h"
#include "Player.h"
#include "Utils.h"
#include <iostream>
#include <string>
#include <vector>

struct AchEntry {
    std::string id;
    std::string name;
    std::string desc;
    bool unlocked;
};

static std::string truncateVisible(const std::string& str, int maxLen) {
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
                    if (code >= 0x40 && code <= 0x7E)
                        break;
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

void viewBadges() {
    clear();
    int termWidth = getTerminalWidth();
    int boxWidth = std::min(76, termWidth - 4);
    int leftPadding = (termWidth - boxWidth) / 2;

    std::vector<AchEntry> entries = {
        {"debt_free", "Debt Free", "Pay off your entire debt", hasAchievement("debt_free")},
        {"first_payment", "First Payment", "Make your first debt payment", hasAchievement("first_payment")},
        {"halfway", "Halfway There", "Reduce your debt below 50,000", hasAchievement("halfway")},
        {"almost_free", "Almost Free", "Reduce your debt below 1,000", hasAchievement("almost_free")},
        {"bailout", "Bailout", "Survive bankruptcy with House's Mercy", hasAchievement("bailout")},
        {"first_steps", "First Steps", "Play your first hand", hasAchievement("first_steps")},
        {"first_win", "Beginner's Luck", "Win your first hand", hasAchievement("first_win")},
        {"first_loss", "Welcome to the Real Game", "Lose your first hand", hasAchievement("first_loss")},
        {"first_push", "Not a Total Loss", "Push your first hand", hasAchievement("first_push")},
        {"gambler", "Gambler", "Play 10 hands", hasAchievement("gambler")},
        {"patience", "Patience", "Play 100 hands", hasAchievement("patience")},
        {"on_a_roll", "On a Roll", "Win 5 hands in a row", hasAchievement("on_a_roll")},
        {"unstoppable", "Unstoppable", "Win 10 hands in a row", hasAchievement("unstoppable")},
        {"house_watching", "The House Is Watching", "Win 20 hands in a row", hasAchievement("house_watching")},
        {"rough_night", "Rough Night", "Lose 5 hands in a row", hasAchievement("rough_night")},
        {"rock_bottom", "Rock Bottom", "Lose 10 hands in a row", hasAchievement("rock_bottom")},
        {"pocket_change", "Pocket Change", "Reach 1,000 chips", hasAchievement("pocket_change")},
        {"comfortable", "Comfortable", "Reach 10,000 chips", hasAchievement("comfortable")},
        {"high_roller", "High Roller", "Reach 100,000 chips", hasAchievement("high_roller")},
        {"millionaire", "Millionaire", "Reach 1,000,000 chips", hasAchievement("millionaire")},
        {"all_in", "All In", "Bet every chip you have", hasAchievement("all_in")},
        {"yolo", "YOLO", "Win an all-in bet", hasAchievement("yolo")},
        {"whale", "Whale", "Wager 1,000,000 chips total", hasAchievement("whale")},
        {"twenty_one", "Twenty-One", "Hit blackjack", hasAchievement("twenty_one")},
        {"twice_as_nice", "Twice as Nice", "Hit 10 blackjacks", hasAchievement("twice_as_nice")},
        {"bust", "Bust", "Go over 21", hasAchievement("bust")},
        {"snake_eyes", "Snake Eyes", "Lose with exactly 22", hasAchievement("snake_eyes")},
        {"untouchable", "Untouchable", "Win a hand without using items", hasAchievement("untouchable")},
        {"perfect_blackjack", "Perfect Blackjack", "Blackjack on your first hand of a run", hasAchievement("perfect_blackjack")},
        {"dealers_bane", "Dealer's Bane", "Make the dealer bust 50 times", hasAchievement("dealers_bane")},
        {"house_always_wins", "House Always Wins", "Lose 100,000 chips total", hasAchievement("house_always_wins")},
        {"shopper", "Shopper", "Buy something from the Black Market", hasAchievement("shopper")},
        {"collector", "Collector", "Own every passive item at once", hasAchievement("collector")},
        {"big_spender", "Big Spender", "Spend 50,000 chips in the Black Market", hasAchievement("big_spender")},
        {"sold_everything", "Sold Everything", "Sell every last item you own", hasAchievement("sold_everything")},
        {"rising_star", "Rising Star", "Reach Prestige 3", hasAchievement("rising_star")},
        {"ascended", "Ascended", "Reach maximum prestige", hasAchievement("ascended")},
        {"clean_slate", "Clean Slate", "Complete a prestige", hasAchievement("clean_slate")},
        {"high_stakes", "High Stakes", "Win an all-in at Prestige 3+", hasAchievement("high_stakes")},
        {"clutch", "Clutch", "Win a hand with exactly 21", hasAchievement("clutch")},
        {"close_call", "Close Call", "Win a hand on your last possible chip", hasAchievement("close_call")},
        {"mercy_killer", "Mercy Killer", "Win with exactly 21 using 5 or more cards", hasAchievement("mercy_killer")},
        {"double_or_nothing", "Double or Nothing", "Win 3 all-ins in a row", hasAchievement("double_or_nothing")},
        {"perfectionist", "Perfectionist", "Win 10 hands in a row without using items", hasAchievement("perfectionist")},
        {"ghost", "Ghost", "Win with dealer hidden", hasAchievement("ghost")},
        {"comeback_kid", "Comeback Kid", "Win after under 100 chips", hasAchievement("comeback_kid")},
        {"debt_specialist", "Debt Specialist", "Pay 500,000 total debt", hasAchievement("debt_specialist")},
        {"full_house", "Full House", "Own 3 of every one-time item at once", hasAchievement("full_house")},
        {"completionist", "Completionist", "Unlock every other achievement", hasAchievement("completionist")},
        {"super_gambling", "Super Gambling", "P5, all items, all achievements", hasAchievement("super_gambling")}
    };

    int perPage = 10;
    int totalPages = (entries.size() + perPage - 1) / perPage;
    int page = 0;
    bool inMenu = true;

    while (inMenu) {
        resetCursor();

        std::cout << std::string(leftPadding, ' ') << "╔" << repeatStr("═", boxWidth - 2) << "╗" << std::endl;

        int unlockedCount = 0;
        for (const auto& e : entries) if (e.unlocked) unlockedCount++;

        std::string title = " ACHIEVEMENTS (" + std::to_string(page + 1) + "/" + std::to_string(totalPages) + ") ";
        printBoxLine(T_TITLE + title + T_RESET, boxWidth, leftPadding);

        std::string progress = "Unlocked: " + std::to_string(unlockedCount) + " / " + std::to_string(entries.size());
        printBoxLine(T_INFO + progress + T_RESET, boxWidth, leftPadding);

        std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;

        int start = page * perPage;
        int end = std::min(start + perPage, (int)entries.size());

        int innerWidth = boxWidth - 2;

        for (int slot = 0; slot < perPage; ++slot) {
            int i = start + slot;

            if (i >= (int)entries.size()) {
                printBoxLineLeft("", boxWidth, leftPadding);
                continue;
            }

            const auto& e = entries[i];

            std::string check;
            if (e.unlocked) {
                check = T_WIN + "[X]" + T_RESET;
            } else {
                check = T_LOSS + "[ ]" + T_RESET;
            }

            std::string line = "  " + check + " " + e.name;

            int padLen = 26 - (int)e.name.length();
            if (padLen < 1) padLen = 1;
            line += std::string(padLen, ' ');
            line += e.desc;

            line = truncateVisible(line, innerWidth - 2);

            printBoxLineLeft(line, boxWidth, leftPadding);
        }

        std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;

        std::string hint = "Left/Right to change page | Enter to return";
        printBoxLine(hint, boxWidth, leftPadding);

        std::cout << std::string(leftPadding, ' ') << "╚" << repeatStr("═", boxWidth - 2) << "╝" << std::endl;

        int input = _getch();
        if (input == 224 || input == 27) {
            int arrow = _getch();
            if (input == 27 && arrow == 91) {
                arrow = _getch();
            }
            if (arrow == 75 || arrow == 'D') {
                if (page > 0) page--;
                else page = totalPages - 1;
            } else if (arrow == 77 || arrow == 'C') {
                if (page < totalPages - 1) page++;
                else page = 0;
            }
        } else if (input == 13 || input == 10) {
            inMenu = false;
        }
    }
}
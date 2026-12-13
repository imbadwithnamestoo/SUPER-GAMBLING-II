#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <vector>
#include <algorithm>

#include "src/Game.h"
#include "src/UI.h"
#include "src/Shop.h"
#include "src/Profile.h"
#include "src/Achievements.h"
#include "src/Prestige.h"
#include "src/Player.h"
#include "src/Utils.h"

void showIntro() {
    clear();
    int termWidth = getTerminalWidth();
    int boxWidth = std::min(60, termWidth - 4);
    int leftPadding = (termWidth - boxWidth) / 2;
    
    std::cout << std::string(leftPadding, ' ') << "╔" << repeatStr("═", boxWidth - 2) << "╗" << std::endl;
    std::cout << std::string(leftPadding, ' ') << "║" << std::string(boxWidth - 2, ' ') << "║" << std::endl;
    
    std::string line1 = "You owe us. 100 grand. You know why. You know the terms.";
    printBoxLine(T_INFO + line1 + T_RESET, boxWidth, leftPadding);
    
    std::cout << std::string(leftPadding, ' ') << "║" << std::string(boxWidth - 2, ' ') << "║" << std::endl;
    std::cout << std::string(leftPadding, ' ') << "╚" << repeatStr("═", boxWidth - 2) << "╝" << std::endl;
    
    std::cout << std::string(leftPadding, ' ') << "Press Enter to continue...";
    _getch();
    
    clear();
    
    std::cout << std::string(leftPadding, ' ') << "╔" << repeatStr("═", boxWidth - 2) << "╗" << std::endl;
    std::cout << std::string(leftPadding, ' ') << "║" << std::string(boxWidth - 2, ' ') << "║" << std::endl;
    
    std::string line2 = "Get to work, kid.";
    printBoxLine(T_INFO + line2 + T_RESET, boxWidth, leftPadding);
    
    std::cout << std::string(leftPadding, ' ') << "║" << std::string(boxWidth - 2, ' ') << "║" << std::endl;
    std::cout << std::string(leftPadding, ' ') << "╚" << repeatStr("═", boxWidth - 2) << "╝" << std::endl;
    
    std::cout << std::string(leftPadding, ' ') << "Press Enter to continue...";
    _getch();
}

static std::string headerStars() {
    std::string row;
    for (int i = 0; i < prestigeLevel; ++i) {
        row += T_PRICE + "★" + T_RESET;
    }
    if (ach_superGambling) {
        row += T_PRICE + "★" + T_RESET;
    }
    return row;
}

static int headerStarCount() {
    int count = prestigeLevel;
    if (ach_superGambling) {
        count++;
    }
    return count;
}

int main() {
    clear();
    flushInput();
    std::srand(std::time(0));
    
    bool isNewGame = false;
    std::ifstream checkFile(getSaveFilePath());
    if (checkFile.is_open()) {
        checkFile.close();
        loadGame();
    } else {
        isNewGame = true;
        saveGame();
    }
    
    if (isNewGame) {
        showIntro();
    }

    int selected = 1;
    while (true) {
        clear();
        bool choiceMade = false;

        std::vector<std::string> options;
        options.push_back("Start");
        options.push_back("Black Market");
        options.push_back("Profile");
        options.push_back("Achievements");
        if (hasBeatenGame) {
            options.push_back("Prestige");
        }
        options.push_back("Quit");

        int optionCount = static_cast<int>(options.size());

        if (selected < 1) selected = 1;
        if (selected > optionCount) selected = optionCount;

        while (!choiceMade) {
            resetCursor();
            int termWidth = getTerminalWidth();
            int boxWidth = std::min(60, termWidth - 4);
            int leftPadding = (termWidth - boxWidth) / 2;

            std::cout << std::string(leftPadding, ' ') << "╔" << repeatStr("═", boxWidth - 2) << "╗" << std::endl;

            std::string title = " SUPER GAMBLING II ";
            printBoxLine(T_TITLE + title + T_RESET, boxWidth, leftPadding);

            if (hasBeatenGame && !playerName.empty()) {
                std::string stars = headerStars();
                std::string namePart;
                if (!stars.empty()) {
                    namePart = " " + T_SPECIAL + playerName + T_RESET + " " + stars + " ";
                } else {
                    namePart = " " + T_SPECIAL + playerName + T_RESET + " ";
                }

                if (totalDebt > 0) {
                    printBoxLine(namePart, boxWidth, leftPadding);
                    std::string moneyLine = " Chips: " + T_PRICE + formatNumber(totalChips) + T_RESET + " | Debt: " + T_LOSS + formatNumber(totalDebt) + T_RESET + " ";
                    printBoxLine(moneyLine, boxWidth, leftPadding);
                } else {
                    std::string combined;
                    if (!stars.empty()) {
                        combined = T_SPECIAL + playerName + T_RESET + " " + stars + " | Chips: " + T_PRICE + formatNumber(totalChips) + T_RESET;
                        for (int i = 0; i < headerStarCount(); ++i) {
                            combined += " "; // Pad for the double-width star
                        }
                    } else {
                        combined = T_SPECIAL + playerName + T_RESET + " | Chips: " + T_PRICE + formatNumber(totalChips) + T_RESET;
                    }
                    printBoxLine(combined, boxWidth, leftPadding);
                }
            } else {
                std::string chipsDisplay = formatNumber(totalChips);
                std::string debtDisplay = formatNumber(totalDebt);
                std::string stats = " Chips: " + T_PRICE + chipsDisplay + T_RESET + " | Debt: " + T_LOSS + debtDisplay + T_RESET + " ";
                printBoxLine(stats, boxWidth, leftPadding);
            }

            std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;

            int innerWidth = boxWidth - 2;

            for (size_t i = 0; i < options.size(); ++i) {
                bool selectedOption = selected == static_cast<int>(i) + 1;
                int textLen = visibleLength(options[i]);

                if (selectedOption) {
                    std::string color = (options[i] == "Quit") ? T_LOSS : T_WIN;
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

            std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;

            std::string hint = "Arrow keys to navigate | Enter to select";
            printBoxLine(hint, boxWidth, leftPadding);

            std::cout << std::string(leftPadding, ' ') << "╚" << repeatStr("═", boxWidth - 2) << "╝" << std::endl;

            int input = _getch();
            if (input == 224 || input == 27) {
                int arrow = _getch();
                if (input == 27 && arrow == 91) {
                    arrow = _getch();
                }
                if (arrow == 72 || arrow == 'A') {
                    if (selected > 1) selected--;
                    else selected = optionCount;
                } else if (arrow == 80 || arrow == 'B') {
                    if (selected < optionCount) selected++;
                    else selected = 1;
                }
            } else if (input == 13 || input == 10) {
                choiceMade = true;
            }
        }

        std::string choice = options[selected - 1];

        if (choice == "Start") {
            playBlackjackGame();
        } else if (choice == "Black Market") {
            openStore();
        } else if (choice == "Profile") {
            viewProfile();
        } else if (choice == "Achievements") {
            viewBadges();
        } else if (choice == "Prestige") {
            openPrestigeMenu();
        } else if (choice == "Quit") {
            saveGame();
            break;
        }
    }
    return 0;
}
#include "Prestige.h"
#include "UI.h"
#include "Player.h"
#include "Utils.h"
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

static std::string starRow(int filled, bool fullLadder) {
    if (fullLadder) {
        std::string row;
        for (int i = 0; i < 5; ++i) {
            if (i < filled) row += T_PRICE + "★" + T_RESET;
            else row += "☆";
        }
        return row;
    }
    std::string row;
    for (int i = 0; i < filled; ++i) row += T_PRICE + "★" + T_RESET;
    return row;
}

void openPrestigeMenu() {
    clear();
    bool inMenu = true;
    int selected = 1;

    while (inMenu) {
        resetCursor();
        int termWidth = getTerminalWidth();
        int boxWidth = std::min(60, termWidth - 4);
        int leftPadding = (termWidth - boxWidth) / 2;
        int innerWidth = boxWidth - 2;

        std::cout << std::string(leftPadding, ' ') << "╔" << repeatStr("═", boxWidth - 2) << "╗" << std::endl;
        std::string title = " PRESTIGE ";
        printBoxLine(T_TITLE + title + T_RESET, boxWidth, leftPadding);
        std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;

        if (prestigeLevel >= 5) {
            printBoxLine(starRow(5, true), boxWidth, leftPadding);
            std::cout << std::string(leftPadding, ' ') << "║" << std::string(boxWidth - 2, ' ') << "║" << std::endl;
            printBoxLine("Maximum prestige reached.", boxWidth, leftPadding);
            std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;

            std::string only = "Return";
            std::string item = T_LOSS + "► " + only + " ◄" + T_RESET;
            int itemLen = visibleLength(item);
            int leftSpace = (innerWidth - itemLen) / 2;
            int rightSpace = innerWidth - itemLen - leftSpace;
            if (leftSpace < 0) leftSpace = 0;
            if (rightSpace < 0) rightSpace = 0;
            std::string displayText = repeatStr(" ", leftSpace) + item + repeatStr(" ", rightSpace);
            std::cout << std::string(leftPadding, ' ') << "║" << displayText << "║" << std::endl;

            std::cout << std::string(leftPadding, ' ') << "╚" << repeatStr("═", boxWidth - 2) << "╝" << std::endl;

            int input = _getch();
            if (input == 13 || input == 10) {
                inMenu = false;
            }
        } else if (!prestigeReady) {
            std::string currentRow = "Current: " + starRow(prestigeLevel, true);
            printBoxLine(currentRow, boxWidth, leftPadding);
            std::cout << std::string(leftPadding, ' ') << "║" << std::string(boxWidth - 2, ' ') << "║" << std::endl;
            printBoxLine("Clear your debt first.", boxWidth, leftPadding);
            std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;

            std::string only = "Return";
            std::string item = T_LOSS + "► " + only + " ◄" + T_RESET;
            int itemLen = visibleLength(item);
            int leftSpace = (innerWidth - itemLen) / 2;
            int rightSpace = innerWidth - itemLen - leftSpace;
            if (leftSpace < 0) leftSpace = 0;
            if (rightSpace < 0) rightSpace = 0;
            std::string displayText = repeatStr(" ", leftSpace) + item + repeatStr(" ", rightSpace);
            std::cout << std::string(leftPadding, ' ') << "║" << displayText << "║" << std::endl;

            std::cout << std::string(leftPadding, ' ') << "╚" << repeatStr("═", boxWidth - 2) << "╝" << std::endl;

            int input = _getch();
            if (input == 13 || input == 10) {
                inMenu = false;
            }
        } else {
            int nextDebt = getStartingDebt(prestigeLevel + 1);

            std::string currentRow = "Current: " + starRow(prestigeLevel, true);
            std::string nextRow = "Next:    " + starRow(prestigeLevel + 1, true);
            printBoxLine(currentRow, boxWidth, leftPadding);
            printBoxLine(nextRow, boxWidth, leftPadding);

            std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;

            printBoxLine("Resets:", boxWidth, leftPadding);
            printBoxLine("  Chips -> 250", boxWidth, leftPadding);
            printBoxLine("  Debt -> " + formatNumber(nextDebt), boxWidth, leftPadding);
            printBoxLine("  Current streaks", boxWidth, leftPadding);

            std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;

            printBoxLine("Keeps:", boxWidth, leftPadding);
            printBoxLine("  Achievements, items, stats", boxWidth, leftPadding);
            printBoxLine("  Name, career records", boxWidth, leftPadding);

            std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;

            std::vector<std::string> options = {"Prestige", "Return"};

            for (size_t i = 0; i < options.size(); ++i) {
                bool selectedOption = selected == static_cast<int>(i) + 1;
                int textLen = visibleLength(options[i]);

                if (selectedOption) {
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

            std::cout << std::string(leftPadding, ' ') << "╚" << repeatStr("═", boxWidth - 2) << "╝" << std::endl;

            int input = _getch();
            if (input == 224 || input == 27) {
                int arrow = _getch();
                if (input == 27 && arrow == 91) {
                    arrow = _getch();
                }
                if (arrow == 72 || arrow == 'A') {
                    if (selected > 1) selected--;
                    else selected = 2;
                } else if (arrow == 80 || arrow == 'B') {
                    if (selected < 2) selected++;
                    else selected = 1;
                }
            } else if (input == 13 || input == 10) {
                if (selected == 1) {
                    applyPrestige();
                    saveGame();

                    clear();
                    resetCursor();
                    std::cout << std::string(leftPadding, ' ') << "╔" << repeatStr("═", boxWidth - 2) << "╗" << std::endl;
                    std::cout << std::string(leftPadding, ' ') << "║" << std::string(boxWidth - 2, ' ') << "║" << std::endl;
                    std::string msg = " Prestige " + std::to_string(prestigeLevel) + " ";
                    printBoxLine(T_WIN + msg + T_RESET, boxWidth, leftPadding);
                    std::cout << std::string(leftPadding, ' ') << "║" << std::string(boxWidth - 2, ' ') << "║" << std::endl;
                    printBoxLine(starRow(prestigeLevel, false), boxWidth, leftPadding);
                    std::cout << std::string(leftPadding, ' ') << "║" << std::string(boxWidth - 2, ' ') << "║" << std::endl;
                    printBoxLine("Debt: " + formatNumber(totalDebt), boxWidth, leftPadding);
                    std::cout << std::string(leftPadding, ' ') << "║" << std::string(boxWidth - 2, ' ') << "║" << std::endl;
                    std::cout << std::string(leftPadding, ' ') << "╚" << repeatStr("═", boxWidth - 2) << "╝" << std::endl;
                    std::cout << std::string(leftPadding, ' ') << "Press Enter to continue...";
                    _getch();
                    inMenu = false;
                } else {
                    inMenu = false;
                }
            }
        }
    }
}
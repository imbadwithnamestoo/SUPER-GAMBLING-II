#include "Shop.h"
#include "UI.h"
#include "Player.h"
#include "Utils.h"
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

void openStore() {
    clear();
    bool inStore = true;
    int selected = 1;

    while (inStore) {
        resetCursor();
        int termWidth = getTerminalWidth();
        int boxWidth = std::min(60, termWidth - 4);
        int leftPadding = (termWidth - boxWidth) / 2;

        std::cout << std::string(leftPadding, ' ') << "╔" << repeatStr("═", boxWidth - 2) << "╗" << std::endl;

        std::string title = " BLACK MARKET ";
        printBoxLine(T_TITLE + title + T_RESET, boxWidth, leftPadding);

        std::string chipsDisplay = "Chips: " + T_PRICE + formatNumber(totalChips) + T_RESET;
        std::string debtDisplay = "Debt: " + T_LOSS + formatNumber(totalDebt) + T_RESET;
        printBoxLine(chipsDisplay + " | " + debtDisplay, boxWidth, leftPadding);

        std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;

        int mercyCost = hasBeatenGame ? 10000 : 10000 * (1 << housesMercyCount);

        std::string luckyCharmDisplay = hasLuckyCharm ? "Lucky Charm [OWNED]" : "Lucky Charm [2000 Chips]";
        std::string luckyStreakDisplay = hasLuckyStreak ? "Lucky Streak [OWNED]" : "Lucky Streak [3500 Chips]";
        std::string cardCounterDisplay = cardCounterCount >= 3 ? "Card Counter [MAX]" : "Card Counter [1000 Chips] x" + std::to_string(cardCounterCount);
        std::string insuranceDisplay = hasInsurancePolicy ? "Insurance Policy [OWNED]" : "Insurance Policy [2000 Chips]";
        std::string highRollerDisplay = hasHighRollerChip ? "High Roller's Chip [OWNED]" : "High Roller's Chip [6000 Chips]";
        std::string debtCutDisplay = hasDebtCollectorsCut ? "Debt Collector's Cut [OWNED]" : "Debt Collector's Cut [8000 Chips]";
        std::string stackedDeckDisplay = stackedDeckCount >= 3 ? "Stacked Deck [MAX]" : "Stacked Deck [1500 Chips] x" + std::to_string(stackedDeckCount);
        std::string mulliganDisplay = mulliganCount >= 3 ? "Mulligan [MAX]" : "Mulligan [5000 Chips] x" + std::to_string(mulliganCount);
        std::string mercyDisplay = housesMercyCount >= 3 ? "House's Mercy [MAX]" : "House's Mercy [" + std::to_string(mercyCost) + " Chips] x" + std::to_string(housesMercyCount);

        std::vector<std::string> items = {
            luckyCharmDisplay,
            luckyStreakDisplay,
            cardCounterDisplay,
            insuranceDisplay,
            highRollerDisplay,
            debtCutDisplay,
            stackedDeckDisplay,
            mulliganDisplay,
            mercyDisplay,
            "Return"
        };

        int innerWidth = boxWidth - 2;

        for (size_t i = 0; i < items.size(); ++i) {
            bool selectedOption = selected == static_cast<int>(i) + 1;
            int textLen = visibleLength(items[i]);

            if (selectedOption) {
                std::string color = T_WIN;
                std::string item = color + "► " + items[i] + " ◄" + T_RESET;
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

                std::string displayText = repeatStr(" ", leftSpace) + items[i] + repeatStr(" ", rightSpace);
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
                else selected = 10;
            } else if (arrow == 80 || arrow == 'B') {
                if (selected < 10) selected++;
                else selected = 1;
            }
        } else if (input == 13 || input == 10) {
            if (selected == 10) {
                inStore = false;
            } else {
                clear();
                int subSelected = 1;
                bool inDetails = true;
                int innerWidth = boxWidth - 2;

                while (inDetails) {
                    resetCursor();
                    std::cout << std::string(leftPadding, ' ') << "╔" << repeatStr("═", boxWidth - 2) << "╗" << std::endl;

                    std::string title = " ITEM DETAILS ";
                    printBoxLine(T_TITLE + title + T_RESET, boxWidth, leftPadding);

                    std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;

                    if (selected == 1) {
                        printBoxLine("Lucky Charm", boxWidth, leftPadding);
                        printBoxLine("Cost: 2000 Chips", boxWidth, leftPadding);
                        printBoxLine("Type: Passive", boxWidth, leftPadding);
                        printBoxLine("Effect: +10% bonus on all wins", boxWidth, leftPadding);
                    } else if (selected == 2) {
                        printBoxLine("Lucky Streak", boxWidth, leftPadding);
                        printBoxLine("Cost: 3500 Chips", boxWidth, leftPadding);
                        printBoxLine("Type: Passive", boxWidth, leftPadding);
                        printBoxLine("Effect: +10% per win streak", boxWidth, leftPadding);
                        printBoxLine("Cap: +50% (5 wins)", boxWidth, leftPadding);
                        printBoxLine("Resets on loss or push", boxWidth, leftPadding);
                    } else if (selected == 3) {
                        printBoxLine("Card Counter", boxWidth, leftPadding);
                        printBoxLine("Cost: 1000 Chips", boxWidth, leftPadding);
                        printBoxLine("Type: One-time", boxWidth, leftPadding);
                        printBoxLine("Effect: Reveal dealer's hidden card", boxWidth, leftPadding);
                        printBoxLine("Owned: x" + std::to_string(cardCounterCount) + " / 3", boxWidth, leftPadding);
                    } else if (selected == 4) {
                        printBoxLine("Insurance Policy", boxWidth, leftPadding);
                        printBoxLine("Cost: 2000 Chips", boxWidth, leftPadding);
                        printBoxLine("Type: Passive", boxWidth, leftPadding);
                        printBoxLine("Effect: Refund 10% of lost bets", boxWidth, leftPadding);
                    } else if (selected == 5) {
                        printBoxLine("High Roller's Chip", boxWidth, leftPadding);
                        printBoxLine("Cost: 6000 Chips", boxWidth, leftPadding);
                        printBoxLine("Type: Passive", boxWidth, leftPadding);
                        printBoxLine("Effect: Betting 90%+ of stack", boxWidth, leftPadding);
                        printBoxLine("        pays 3x instead of 2x", boxWidth, leftPadding);
                    } else if (selected == 6) {
                        printBoxLine("Debt Collector's Cut", boxWidth, leftPadding);
                        printBoxLine("Cost: 8000 Chips", boxWidth, leftPadding);
                        printBoxLine("Type: Passive", boxWidth, leftPadding);
                        printBoxLine("Effect: Debt payments are", boxWidth, leftPadding);
                        printBoxLine("        10% more effective", boxWidth, leftPadding);
                    } else if (selected == 7) {
                        printBoxLine("Stacked Deck", boxWidth, leftPadding);
                        printBoxLine("Cost: 1500 Chips", boxWidth, leftPadding);
                        printBoxLine("Type: One-time", boxWidth, leftPadding);
                        printBoxLine("Effect: Add a +1 card to your hand", boxWidth, leftPadding);
                        printBoxLine("Limit: Once per hand", boxWidth, leftPadding);
                        printBoxLine("Owned: x" + std::to_string(stackedDeckCount) + " / 3", boxWidth, leftPadding);
                    } else if (selected == 8) {
                        printBoxLine("Mulligan", boxWidth, leftPadding);
                        printBoxLine("Cost: 5000 Chips", boxWidth, leftPadding);
                        printBoxLine("Type: One-time", boxWidth, leftPadding);
                        printBoxLine("Effect: Redraw your last hit", boxWidth, leftPadding);
                        printBoxLine("Limit: Once per hand", boxWidth, leftPadding);
                        printBoxLine("Owned: x" + std::to_string(mulliganCount) + " / 3", boxWidth, leftPadding);
                    } else if (selected == 9) {
                        printBoxLine("House's Mercy", boxWidth, leftPadding);
                        printBoxLine("Cost: " + std::to_string(mercyCost) + " Chips", boxWidth, leftPadding);
                        printBoxLine("Type: One-time", boxWidth, leftPadding);
                        printBoxLine("Effect: Survive bankruptcy once", boxWidth, leftPadding);
                        printBoxLine("+250 Chips, +25000 Debt", boxWidth, leftPadding);
                        printBoxLine("Owned: x" + std::to_string(housesMercyCount) + " / 3", boxWidth, leftPadding);
                    }

                    std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;

                    std::vector<std::string> options = {"Buy", "Return"};

                    for (size_t i = 0; i < options.size(); ++i) {
                        bool selectedOption = subSelected == static_cast<int>(i) + 1;
                        int textLen = visibleLength(options[i]);

                        if (selectedOption) {
                            std::string color = T_WIN;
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

                    int input2 = _getch();
                    if (input2 == 224 || input2 == 27) {
                        int arrow = _getch();
                        if (input2 == 27 && arrow == 91) {
                            arrow = _getch();
                        }
                        if (arrow == 72 || arrow == 'A') {
                            if (subSelected > 1) subSelected--;
                            else subSelected = 2;
                        } else if (arrow == 80 || arrow == 'B') {
                            if (subSelected < 2) subSelected++;
                            else subSelected = 1;
                        }
                    } else if (input2 == 13 || input2 == 10) {
                        if (subSelected == 1) {
                            int cost = 0;
                            if (selected == 1) cost = 2000;
                            else if (selected == 2) cost = 3500;
                            else if (selected == 3) cost = 1000;
                            else if (selected == 4) cost = 2000;
                            else if (selected == 5) cost = 6000;
                            else if (selected == 6) cost = 8000;
                            else if (selected == 7) cost = 1500;
                            else if (selected == 8) cost = 5000;
                            else if (selected == 9) cost = mercyCost;

                            bool alreadyOwned = (selected == 1 && hasLuckyCharm)
                                              || (selected == 2 && hasLuckyStreak)
                                              || (selected == 4 && hasInsurancePolicy)
                                              || (selected == 5 && hasHighRollerChip)
                                              || (selected == 6 && hasDebtCollectorsCut);

                            bool atCap = (selected == 3 && cardCounterCount >= 3)
                                      || (selected == 7 && stackedDeckCount >= 3)
                                      || (selected == 8 && mulliganCount >= 3)
                                      || (selected == 9 && housesMercyCount >= 3);

                            if (atCap) {
                                clear();
                                resetCursor();
                                std::cout << std::string(leftPadding, ' ') << "╔" << repeatStr("═", boxWidth - 2) << "╗" << std::endl;
                                std::cout << std::string(leftPadding, ' ') << "║" << std::string(boxWidth - 2, ' ') << "║" << std::endl;
                                std::string msg = " Max owned! ";
                                printBoxLine(msg, boxWidth, leftPadding);
                                std::cout << std::string(leftPadding, ' ') << "║" << std::string(boxWidth - 2, ' ') << "║" << std::endl;
                                std::cout << std::string(leftPadding, ' ') << "╚" << repeatStr("═", boxWidth - 2) << "╝" << std::endl;
                                std::cout << std::string(leftPadding, ' ') << "Press Enter to continue...";
                                _getch();
                            } else if (alreadyOwned) {
                                clear();
                                resetCursor();
                                std::cout << std::string(leftPadding, ' ') << "╔" << repeatStr("═", boxWidth - 2) << "╗" << std::endl;
                                std::cout << std::string(leftPadding, ' ') << "║" << std::string(boxWidth - 2, ' ') << "║" << std::endl;
                                std::string msg = " Already owned! ";
                                printBoxLine(msg, boxWidth, leftPadding);
                                std::cout << std::string(leftPadding, ' ') << "║" << std::string(boxWidth - 2, ' ') << "║" << std::endl;
                                std::cout << std::string(leftPadding, ' ') << "╚" << repeatStr("═", boxWidth - 2) << "╝" << std::endl;
                                std::cout << std::string(leftPadding, ' ') << "Press Enter to continue...";
                                _getch();
                            } else if (totalChips >= cost) {
                                totalChips -= cost;
                                if (selected == 1) hasLuckyCharm = true;
                                else if (selected == 2) hasLuckyStreak = true;
                                else if (selected == 3) cardCounterCount++;
                                else if (selected == 4) hasInsurancePolicy = true;
                                else if (selected == 5) hasHighRollerChip = true;
                                else if (selected == 6) hasDebtCollectorsCut = true;
                                else if (selected == 7) stackedDeckCount++;
                                else if (selected == 8) mulliganCount++;
                                else if (selected == 9) housesMercyCount++;

                                if (!hasAchievement("shopper")) unlockAchievement("shopper");

                                saveGame();
                                clear();
                                resetCursor();
                                std::cout << std::string(leftPadding, ' ') << "╔" << repeatStr("═", boxWidth - 2) << "╗" << std::endl;
                                std::cout << std::string(leftPadding, ' ') << "║" << std::string(boxWidth - 2, ' ') << "║" << std::endl;
                                std::string msg = " Purchased! ";
                                printBoxLine(T_WIN + msg + T_RESET, boxWidth, leftPadding);
                                std::cout << std::string(leftPadding, ' ') << "║" << std::string(boxWidth - 2, ' ') << "║" << std::endl;
                                std::cout << std::string(leftPadding, ' ') << "╚" << repeatStr("═", boxWidth - 2) << "╝" << std::endl;
                                std::cout << std::string(leftPadding, ' ') << "Press Enter to continue...";
                                _getch();
                                inDetails = false;
                            } else {
                                clear();
                                resetCursor();
                                std::cout << std::string(leftPadding, ' ') << "╔" << repeatStr("═", boxWidth - 2) << "╗" << std::endl;
                                std::cout << std::string(leftPadding, ' ') << "║" << std::string(boxWidth - 2, ' ') << "║" << std::endl;
                                std::string msg = " Not enough chips! ";
                                printBoxLine(T_LOSS + msg + T_RESET, boxWidth, leftPadding);
                                std::cout << std::string(leftPadding, ' ') << "║" << std::string(boxWidth - 2, ' ') << "║" << std::endl;
                                std::cout << std::string(leftPadding, ' ') << "╚" << repeatStr("═", boxWidth - 2) << "╝" << std::endl;
                                std::cout << std::string(leftPadding, ' ') << "Press Enter to continue...";
                                _getch();
                            }
                        } else {
                            inDetails = false;
                        }
                    }
                }
            }
        }
    }
}
#include "Shop.h"
#include "UI.h"
#include "Player.h"
#include "Utils.h"
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

static int getSellValue(int itemId) {
    switch (itemId) {
        case 1: return 800;
        case 2: return 1400;
        case 3: return 400;
        case 4: return 800;
        case 5: return 2400;
        case 6: return 3200;
        case 7: return 600;
        case 8: return 2000;
        case 9: return 2500;
        default: return 0;
    }
}

static int getOwnedCount(int itemId) {
    switch (itemId) {
        case 1: return hasLuckyCharm ? 1 : 0;
        case 2: return hasLuckyStreak ? 1 : 0;
        case 3: return cardCounterCount;
        case 4: return hasInsurancePolicy ? 1 : 0;
        case 5: return hasHighRollerChip ? 1 : 0;
        case 6: return hasDebtCollectorsCut ? 1 : 0;
        case 7: return stackedDeckCount;
        case 8: return mulliganCount;
        case 9: return housesMercyCount;
        default: return 0;
    }
}

static void applySale(int itemId) {
    switch (itemId) {
        case 1: hasLuckyCharm = false; break;
        case 2: hasLuckyStreak = false; break;
        case 3: if (cardCounterCount > 0) cardCounterCount--; break;
        case 4: hasInsurancePolicy = false; break;
        case 5: hasHighRollerChip = false; break;
        case 6: hasDebtCollectorsCut = false; break;
        case 7: if (stackedDeckCount > 0) stackedDeckCount--; break;
        case 8: if (mulliganCount > 0) mulliganCount--; break;
        case 9: if (housesMercyCount > 0) housesMercyCount--; break;
        default: break;
    }
}

static bool inventoryEmpty() {
    return !hasLuckyCharm && !hasLuckyStreak && !hasInsurancePolicy &&
           !hasHighRollerChip && !hasDebtCollectorsCut &&
           cardCounterCount <= 0 && stackedDeckCount <= 0 &&
           mulliganCount <= 0 && housesMercyCount <= 0;
}

void openStore() {
    clear();
    bool inStore = true;
    int selected = 1;
    int activeTab = 0;

    while (inStore) {
        resetCursor();
        int termWidth = getTerminalWidth();
        int boxWidth = std::min(60, termWidth - 4);
        int leftPadding = (termWidth - boxWidth) / 2;
        int innerWidth = boxWidth - 2;

        std::cout << std::string(leftPadding, ' ') << "╔" << repeatStr("═", boxWidth - 2) << "╗" << std::endl;

        std::string title = " BLACK MARKET ";
        printBoxLine(T_TITLE + title + T_RESET, boxWidth, leftPadding);

        std::string chipsDisplay = "Chips: " + T_PRICE + formatNumber(totalChips) + T_RESET;
        std::string debtDisplay = "Debt: " + T_LOSS + formatNumber(totalDebt) + T_RESET;
        printBoxLine(chipsDisplay + " | " + debtDisplay, boxWidth, leftPadding);

        std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;

        int slotWidth = visibleLength("► Sell ◄");

        auto padToSlot = [&](const std::string& label, bool active) -> std::string {
            std::string core = active ? (T_WIN + "► " + label + " ◄" + T_RESET) : label;
            int corePad = slotWidth - visibleLength(core);
            if (corePad < 0) corePad = 0;
            int l = corePad / 2;
            int r = corePad - l;
            return repeatStr(" ", l) + core + repeatStr(" ", r);
        };

        std::string buySlot = padToSlot("Buy", activeTab == 0);
        std::string sellSlot = padToSlot("Sell", activeTab == 1);
        int totalTabLen = slotWidth + slotWidth + 4;
        int tabLeft = (innerWidth - totalTabLen) / 2;
        if (tabLeft < 0) tabLeft = 0;
        std::string tabLine = repeatStr(" ", tabLeft) + buySlot + "    " + sellSlot;
        int tabRight = innerWidth - visibleLength(tabLine);
        if (tabRight < 0) tabRight = 0;
        std::cout << std::string(leftPadding, ' ') << "║" << tabLine << repeatStr(" ", tabRight) << "║" << std::endl;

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

        std::string hint = "Arrow keys to navigate | Left/Right to switch tabs";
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
            } else if (arrow == 75 || arrow == 'D') {
                activeTab = 0;
                selected = 1;
            } else if (arrow == 77 || arrow == 'C') {
                activeTab = 1;
                selected = 1;
            }
        } else if (input == 13 || input == 10) {
            if (selected == 10) {
                inStore = false;
            } else if (activeTab == 0) {
                clear();
                int subSelected = 1;
                bool inDetails = true;

                while (inDetails) {
                    resetCursor();
                    std::cout << std::string(leftPadding, ' ') << "╔" << repeatStr("═", boxWidth - 2) << "╗" << std::endl;

                    std::string title2 = " ITEM DETAILS ";
                    printBoxLine(T_TITLE + title2 + T_RESET, boxWidth, leftPadding);

                    std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;

                    printItemDescription(selected, boxWidth, leftPadding);

                    if (selected == 1) printBoxLine("Cost: 2000 Chips", boxWidth, leftPadding);
                    else if (selected == 2) printBoxLine("Cost: 3500 Chips", boxWidth, leftPadding);
                    else if (selected == 3) printBoxLine("Cost: 1000 Chips", boxWidth, leftPadding);
                    else if (selected == 4) printBoxLine("Cost: 2000 Chips", boxWidth, leftPadding);
                    else if (selected == 5) printBoxLine("Cost: 6000 Chips", boxWidth, leftPadding);
                    else if (selected == 6) printBoxLine("Cost: 8000 Chips", boxWidth, leftPadding);
                    else if (selected == 7) printBoxLine("Cost: 1500 Chips", boxWidth, leftPadding);
                    else if (selected == 8) printBoxLine("Cost: 5000 Chips", boxWidth, leftPadding);
                    else if (selected == 9) printBoxLine("Cost: " + std::to_string(mercyCost) + " Chips", boxWidth, leftPadding);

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
                                totalChips = subClamped(totalChips, cost);
                                totalSpent = addClamped(totalSpent, cost);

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
                                if (totalSpent >= 50000 && !hasAchievement("big_spender")) unlockAchievement("big_spender");

                                if (hasLuckyCharm && hasLuckyStreak && hasInsurancePolicy && hasHighRollerChip && hasDebtCollectorsCut) {
                                    if (!hasAchievement("collector")) unlockAchievement("collector");
                                }
                                if (cardCounterCount >= 3 && stackedDeckCount >= 3 && mulliganCount >= 3 && housesMercyCount >= 3) {
                                    if (!hasAchievement("full_house")) unlockAchievement("full_house");
                                }
                                checkSuperGambling();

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
            } else {
                if (totalChips < 5000) {
                    clear();
                    resetCursor();
                    std::cout << std::string(leftPadding, ' ') << "╔" << repeatStr("═", boxWidth - 2) << "╗" << std::endl;
                    std::string sellTitle = " SELL ITEMS ";
                    printBoxLine(T_TITLE + sellTitle + T_RESET, boxWidth, leftPadding);
                    std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;
                    std::cout << std::string(leftPadding, ' ') << "║" << std::string(boxWidth - 2, ' ') << "║" << std::endl;
                    printBoxLine("Come back when you've got", boxWidth, leftPadding);
                    printBoxLine("5,000 chips.", boxWidth, leftPadding);
                    std::cout << std::string(leftPadding, ' ') << "║" << std::string(boxWidth - 2, ' ') << "║" << std::endl;
                    std::cout << std::string(leftPadding, ' ') << "╚" << repeatStr("═", boxWidth - 2) << "╝" << std::endl;
                    std::cout << std::string(leftPadding, ' ') << "Press Enter to return...";
                    _getch();
                } else {
                    clear();
                    int detailSub = 1;
                    bool inDetail = true;
                    int owned = getOwnedCount(selected);

                    while (inDetail) {
                        resetCursor();
                        std::cout << std::string(leftPadding, ' ') << "╔" << repeatStr("═", boxWidth - 2) << "╗" << std::endl;
                        std::string detailTitle = " ITEM DETAILS ";
                        printBoxLine(T_TITLE + detailTitle + T_RESET, boxWidth, leftPadding);
                        std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;

                        printItemDescription(selected, boxWidth, leftPadding);

                        if (owned <= 0) {
                            printBoxLine(T_LOSS + "You don't own this." + T_RESET, boxWidth, leftPadding);
                        } else {
                            int sellValue = getSellValue(selected);
                            printBoxLine("Sell for " + T_PRICE + std::to_string(sellValue) + T_RESET + " chips", boxWidth, leftPadding);
                        }

                        std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;

                        std::vector<std::string> options;
                        if (owned > 0) {
                            options = {"Sell", "Return"};
                        } else {
                            options = {"Return"};
                        }

                        for (size_t i = 0; i < options.size(); ++i) {
                            bool sel = detailSub == static_cast<int>(i) + 1;
                            int textLen = visibleLength(options[i]);
                            if (sel) {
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

                        int input5 = _getch();
                        if (input5 == 224 || input5 == 27) {
                            int arrow = _getch();
                            if (input5 == 27 && arrow == 91) {
                                arrow = _getch();
                            }
                            if (arrow == 72 || arrow == 'A') {
                                if (detailSub > 1) detailSub--;
                                else detailSub = static_cast<int>(options.size());
                            } else if (arrow == 80 || arrow == 'B') {
                                if (detailSub < static_cast<int>(options.size())) detailSub++;
                                else detailSub = 1;
                            }
                        } else if (input5 == 13 || input5 == 10) {
                            if (owned > 0 && detailSub == 1) {
                                if (totalChips < 5000) {
                                    clear();
                                    resetCursor();
                                    std::cout << std::string(leftPadding, ' ') << "╔" << repeatStr("═", boxWidth - 2) << "╗" << std::endl;
                                    std::cout << std::string(leftPadding, ' ') << "║" << std::string(boxWidth - 2, ' ') << "║" << std::endl;
                                    printBoxLine(T_LOSS + " Come back when you've got 5,000 chips. " + T_RESET, boxWidth, leftPadding);
                                    std::cout << std::string(leftPadding, ' ') << "║" << std::string(boxWidth - 2, ' ') << "║" << std::endl;
                                    std::cout << std::string(leftPadding, ' ') << "╚" << repeatStr("═", boxWidth - 2) << "╝" << std::endl;
                                    std::cout << std::string(leftPadding, ' ') << "Press Enter to continue...";
                                    _getch();
                                    inDetail = false;
                                } else {
                                    int value = getSellValue(selected);
                                    applySale(selected);
                                    totalChips = addClamped(totalChips, value);
                                    if (totalChips > highestChipsEver) highestChipsEver = totalChips;
                                    checkSuperGambling();

                                    if (inventoryEmpty() && !hasAchievement("sold_everything")) {
                                        unlockAchievement("sold_everything");
                                    }

                                    saveGame();

                                    clear();
                                    resetCursor();
                                    std::cout << std::string(leftPadding, ' ') << "╔" << repeatStr("═", boxWidth - 2) << "╗" << std::endl;
                                    std::cout << std::string(leftPadding, ' ') << "║" << std::string(boxWidth - 2, ' ') << "║" << std::endl;
                                    std::string msg = " Sold for " + std::to_string(value) + " chips! ";
                                    printBoxLine(T_WIN + msg + T_RESET, boxWidth, leftPadding);
                                    std::cout << std::string(leftPadding, ' ') << "║" << std::string(boxWidth - 2, ' ') << "║" << std::endl;
                                    std::cout << std::string(leftPadding, ' ') << "╚" << repeatStr("═", boxWidth - 2) << "╝" << std::endl;
                                    std::cout << std::string(leftPadding, ' ') << "Press Enter to continue...";
                                    _getch();
                                    inDetail = false;
                                }
                            } else {
                                inDetail = false;
                            }
                        }
                    }
                }
            }
        }
    }
}
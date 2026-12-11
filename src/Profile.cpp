#include "Profile.h"
#include "UI.h"
#include "Player.h"
#include "Utils.h"
#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include <algorithm>
#include <cstdio>

static int getNameChangeCost(int changeCount) {
    switch (changeCount) {
        case 0: return 500;
        case 1: return 1000;
        case 2: return 2500;
        case 3: return 5000;
        case 4: return 10000;
        default: return 25000;
    }
}

static std::string profileStars() {
    std::string row;
    for (int i = 0; i < prestigeLevel; ++i) {
        row += T_PRICE + "★" + T_RESET;
    }
    return row;
}

void viewProfile() {
    clear();
    bool inProfile = true;
    int selected = 1;

    while (inProfile) {
        clear();
        resetCursor();
        int termWidth = getTerminalWidth();
        int boxWidth = std::min(60, termWidth - 4);
        int leftPadding = (termWidth - boxWidth) / 2;

        std::cout << std::string(leftPadding, ' ') << "╔" << repeatStr("═", boxWidth - 2) << "╗" << std::endl;

        std::string title = " PROFILE ";
        printBoxLine(T_TITLE + title + T_RESET, boxWidth, leftPadding);

        std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;

        if (hasBeatenGame && !playerName.empty()) {
            std::string stars = profileStars();
            if (!stars.empty()) {
                printBoxLine("Name: " + T_SPECIAL + playerName + T_RESET + " " + stars, boxWidth, leftPadding);
            } else {
                printBoxLine("Name: " + T_SPECIAL + playerName + T_RESET, boxWidth, leftPadding);
            }
        }
        printBoxLine("Chips: " + T_PRICE + formatNumber(totalChips) + T_RESET, boxWidth, leftPadding);
        printBoxLine("Debt: " + T_LOSS + formatNumber(totalDebt) + T_RESET, boxWidth, leftPadding);
        printBoxLine("Games Played: " + std::to_string(gamesPlayed), boxWidth, leftPadding);

        std::string wlDisplay = "Wins: " + T_WIN + std::to_string(gamesWon) + T_RESET + " | Losses: " + T_LOSS + std::to_string(gamesLost) + T_RESET;
        printBoxLine(wlDisplay, boxWidth, leftPadding);

        std::string ratioDisplay;
        if (gamesWon + gamesLost > 0) {
            double ratio = (double)gamesWon / (gamesWon + gamesLost) * 100.0;
            char buf[32];
            snprintf(buf, sizeof(buf), "Win Rate: %.1f%%", ratio);
            ratioDisplay = std::string(buf);
        } else {
            ratioDisplay = "Win Rate: N/A";
        }
        printBoxLine(ratioDisplay, boxWidth, leftPadding);

        std::string streakDisplay;
        if (currentWinStreak > 0) {
            streakDisplay = "Streak: " + T_WIN + "W" + std::to_string(currentWinStreak) + T_RESET;
        } else if (currentLossStreak > 0) {
            streakDisplay = "Streak: " + T_LOSS + "L" + std::to_string(currentLossStreak) + T_RESET;
        } else {
            streakDisplay = "Streak: --";
        }
        printBoxLine(streakDisplay, boxWidth, leftPadding);

        std::string bestStreakDisplay;
        if (longestWinStreak > 0) {
            bestStreakDisplay = "Best Streak: " + T_WIN + "W" + std::to_string(longestWinStreak) + T_RESET;
        } else {
            bestStreakDisplay = "Best Streak: --";
        }
        printBoxLine(bestStreakDisplay, boxWidth, leftPadding);

        std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;

        std::vector<std::string> items = {
            "Pay Debt",
            "Inventory",
            "Advanced Statistics",
            "Change Name",
            "Return"
        };

        int innerWidth = boxWidth - 2;

        for (size_t i = 0; i < items.size(); ++i) {
            bool selectedOption = selected == static_cast<int>(i) + 1;
            int textLen = visibleLength(items[i]);

            if (selectedOption) {
                std::string color = (i == 4) ? T_LOSS : T_WIN;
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

        std::string version = "Version " + GAME_VERSION;
        printBoxLine(T_INFO + version + T_RESET, boxWidth, leftPadding);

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
                else selected = 5;
            } else if (arrow == 80 || arrow == 'B') {
                if (selected < 5) selected++;
                else selected = 1;
            }
        } else if (input == 13 || input == 10) {
            if (selected == 1) {
                clear();
                resetCursor();

                int maxPayment = std::min(totalChips, totalDebt);

                std::cout << std::string(leftPadding, ' ') << "╔" << repeatStr("═", boxWidth - 2) << "╗" << std::endl;

                std::string payTitle = " PAY DEBT ";
                printBoxLine(T_TITLE + payTitle + T_RESET, boxWidth, leftPadding);

                std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;

                printBoxLine("Chips: " + T_PRICE + formatNumber(totalChips) + T_RESET, boxWidth, leftPadding);
                printBoxLine("Debt: " + T_LOSS + formatNumber(totalDebt) + T_RESET, boxWidth, leftPadding);

                if (hasDebtCollectorsCut) {
                    printBoxLine("(Cut: 10% bonus)", boxWidth, leftPadding);
                }

                std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;

                if (maxPayment < 1) {
                    printBoxLine("You have no chips to pay with.", boxWidth, leftPadding);
                    std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;
                    std::string payHint = "Press Enter to return";
                    printBoxLine(payHint, boxWidth, leftPadding);
                    std::cout << std::string(leftPadding, ' ') << "╚" << repeatStr("═", boxWidth - 2) << "╝" << std::endl;
                    _getch();
                } else {
                    std::string prompt = "Enter amount to pay (1 - " + std::to_string(maxPayment) + ") or 0 to cancel:";
                    printBoxLine(prompt, boxWidth, leftPadding);

                    std::cout << std::string(leftPadding, ' ') << "╚" << repeatStr("═", boxWidth - 2) << "╝" << std::endl;
                    std::cout << std::string(leftPadding, ' ') << "> ";

                    int payment = 0;
                    if (readInt(payment)) {
                        if (payment >= 1 && payment <= maxPayment) {
                            int debtBefore = totalDebt;
                            int runStartDebt = getStartingDebt(prestigeLevel);

                            int effective = payment;
                            if (hasDebtCollectorsCut) effective = payment + payment / 10;
                            if (effective > totalDebt) effective = totalDebt;

                            totalChips = subClamped(totalChips, payment);
                            totalDebt = subClamped(totalDebt, effective);
                            totalDebtPaid = addClamped(totalDebtPaid, effective);

                            if (!hasAchievement("first_payment")) unlockAchievement("first_payment");
                            if (totalDebt < 1000 && !hasAchievement("almost_free")) unlockAchievement("almost_free");
                            if (debtBefore >= runStartDebt / 2 && totalDebt < runStartDebt / 2) {
                                if (!hasAchievement("halfway")) unlockAchievement("halfway");
                            }
                            if (totalDebtPaid >= 500000 && !hasAchievement("debt_specialist")) unlockAchievement("debt_specialist");

                            saveGame();

                            clear();
                            resetCursor();
                            std::cout << std::string(leftPadding, ' ') << "╔" << repeatStr("═", boxWidth - 2) << "╗" << std::endl;
                            std::cout << std::string(leftPadding, ' ') << "║" << std::string(boxWidth - 2, ' ') << "║" << std::endl;

                            std::string msg;
                            if (hasDebtCollectorsCut && effective > payment) {
                                msg = " Paid " + std::to_string(payment) + " (" + std::to_string(effective) + " off debt). ";
                            } else {
                                msg = " Paid " + std::to_string(payment) + " toward debt. ";
                            }
                            printBoxLine(T_WIN + msg + T_RESET, boxWidth, leftPadding);

                            std::string remaining = " Remaining debt: " + formatNumber(totalDebt) + " ";
                            printBoxLine(T_LOSS + remaining + T_RESET, boxWidth, leftPadding);

                            std::cout << std::string(leftPadding, ' ') << "║" << std::string(boxWidth - 2, ' ') << "║" << std::endl;
                            std::cout << std::string(leftPadding, ' ') << "╚" << repeatStr("═", boxWidth - 2) << "╝" << std::endl;
                            std::cout << std::string(leftPadding, ' ') << "Press Enter to continue...";
                            _getch();
                        }
                    }
                }
            } else if (selected == 2) {
                clear();
                resetCursor();
                
                bool inInventory = true;
                int invSelected = 1;
                
                while (inInventory) {
                    clear();
                    resetCursor();
                    
                    std::vector<int> ownedIds;
                    std::vector<std::string> ownedNames;
                    
                    if (hasLuckyCharm) { ownedIds.push_back(1); ownedNames.push_back("Lucky Charm"); }
                    if (hasLuckyStreak) { ownedIds.push_back(2); ownedNames.push_back("Lucky Streak"); }
                    if (cardCounterCount > 0) { ownedIds.push_back(3); ownedNames.push_back("Card Counter x" + std::to_string(cardCounterCount)); }
                    if (hasInsurancePolicy) { ownedIds.push_back(4); ownedNames.push_back("Insurance Policy"); }
                    if (hasHighRollerChip) { ownedIds.push_back(5); ownedNames.push_back("High Roller's Chip"); }
                    if (hasDebtCollectorsCut) { ownedIds.push_back(6); ownedNames.push_back("Debt Collector's Cut"); }
                    if (stackedDeckCount > 0) { ownedIds.push_back(7); ownedNames.push_back("Stacked Deck x" + std::to_string(stackedDeckCount)); }
                    if (mulliganCount > 0) { ownedIds.push_back(8); ownedNames.push_back("Mulligan x" + std::to_string(mulliganCount)); }
                    if (housesMercyCount > 0) { ownedIds.push_back(9); ownedNames.push_back("House's Mercy x" + std::to_string(housesMercyCount)); }
                    if (hasDealersCut) { ownedIds.push_back(10); ownedNames.push_back("The Dealer's Cut " + T_PRICE + "★" + T_RESET); }
                    if (iouCount > 0) { ownedIds.push_back(11); ownedNames.push_back("The IOU x" + std::to_string(iouCount) + " " + T_PRICE + "★" + T_RESET); }
                    
                    ownedIds.push_back(0);
                    ownedNames.push_back("Return");
                    
                    std::cout << std::string(leftPadding, ' ') << "╔" << repeatStr("═", boxWidth - 2) << "╗" << std::endl;
                    std::string invTitle = " INVENTORY ";
                    printBoxLine(T_TITLE + invTitle + T_RESET, boxWidth, leftPadding);
                    std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;

                    if (ownedIds.size() == 1) {
                        printBoxLine("No items owned.", boxWidth, leftPadding);
                    } else {
                        for (size_t i = 0; i < ownedNames.size(); ++i) {
                            bool selectedOption = invSelected == static_cast<int>(i) + 1;
                            int textLen = visibleLength(ownedNames[i]);
                            
                            if (selectedOption) {
                                std::string color = (i == ownedNames.size() - 1) ? T_LOSS : T_WIN;
                                std::string item = color + "► " + ownedNames[i] + " ◄" + T_RESET;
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
                                std::string displayText = repeatStr(" ", leftSpace) + ownedNames[i] + repeatStr(" ", rightSpace);
                                std::cout << std::string(leftPadding, ' ') << "║" << displayText << "║" << std::endl;
                            }
                        }
                    }
                    
                    std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;
                    std::string invHint = "Arrow keys to navigate | Enter to view details";
                    printBoxLine(invHint, boxWidth, leftPadding);
                    std::cout << std::string(leftPadding, ' ') << "╚" << repeatStr("═", boxWidth - 2) << "╝" << std::endl;

                    int invInput = _getch();
                    if (invInput == 224 || invInput == 27) {
                        int arrow = _getch();
                        if (invInput == 27 && arrow == 91) {
                            arrow = _getch();
                        }
                        if (arrow == 72 || arrow == 'A') {
                            if (invSelected > 1) invSelected--;
                            else invSelected = ownedNames.size();
                        } else if (arrow == 80 || arrow == 'B') {
                            if (invSelected < static_cast<int>(ownedNames.size())) invSelected++;
                            else invSelected = 1;
                        }
                    } else if (invInput == 13 || invInput == 10) {
                        int chosenId = ownedIds[invSelected - 1];
                        if (chosenId == 0) {
                            inInventory = false;
                        } else {
                            clear();
                            resetCursor();
                            std::cout << std::string(leftPadding, ' ') << "╔" << repeatStr("═", boxWidth - 2) << "╗" << std::endl;
                            std::string detailTitle = " ITEM DETAILS ";
                            printBoxLine(T_TITLE + detailTitle + T_RESET, boxWidth, leftPadding);
                            std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;

                            printItemDescription(chosenId, boxWidth, leftPadding);

                            std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;
                            std::string detailHint = "Press Enter to return";
                            printBoxLine(detailHint, boxWidth, leftPadding);
                            std::cout << std::string(leftPadding, ' ') << "╚" << repeatStr("═", boxWidth - 2) << "╝" << std::endl;
                            _getch();
                        }
                    }
                }
            } else if (selected == 3) {
                clear();
                resetCursor();
                std::cout << std::string(leftPadding, ' ') << "╔" << repeatStr("═", boxWidth - 2) << "╗" << std::endl;

                std::string statsTitle = " ADVANCED STATISTICS ";
                printBoxLine(T_TITLE + statsTitle + T_RESET, boxWidth, leftPadding);

                std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;

                printBoxLine("Biggest Win: " + T_WIN + std::to_string(biggestWin) + T_RESET, boxWidth, leftPadding);
                printBoxLine("Biggest Loss: " + T_LOSS + std::to_string(biggestLoss) + T_RESET, boxWidth, leftPadding);
                printBoxLine("Biggest Bet: " + T_PRICE + std::to_string(biggestBet) + T_RESET, boxWidth, leftPadding);

                int avgBet = gamesPlayed > 0 ? totalWagered / gamesPlayed : 0;
                printBoxLine("Average Bet: " + std::to_string(avgBet), boxWidth, leftPadding);

                int netProfit = totalChipsWon - totalChipsLost;
                std::string netDisplay = "Net Profit: ";
                netDisplay += (netProfit >= 0 ? T_WIN : T_LOSS);
                netDisplay += (netProfit >= 0 ? "+" : "") + std::to_string(netProfit) + T_RESET;
                printBoxLine(netDisplay, boxWidth, leftPadding);

                printBoxLine("Highest Chips: " + T_PRICE + std::to_string(highestChipsEver) + T_RESET, boxWidth, leftPadding);
                printBoxLine("Total Wagered: " + std::to_string(totalWagered), boxWidth, leftPadding);
                printBoxLine("Total Won: " + T_WIN + std::to_string(totalChipsWon) + T_RESET, boxWidth, leftPadding);
                printBoxLine("Total Lost: " + T_LOSS + std::to_string(totalChipsLost) + T_RESET, boxWidth, leftPadding);
                printBoxLine("Debt Paid: " + T_PRICE + std::to_string(totalDebtPaid) + T_RESET, boxWidth, leftPadding);

                std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;

                printBoxLine("Blackjacks: " + std::to_string(blackjacksHit), boxWidth, leftPadding);
                printBoxLine("Busts: " + std::to_string(playerBusts), boxWidth, leftPadding);
                printBoxLine("Dealer Busts: " + std::to_string(dealerBusts), boxWidth, leftPadding);
                printBoxLine("Pushes: " + std::to_string(pushes), boxWidth, leftPadding);
                printBoxLine("All-Ins: " + std::to_string(allInsMade), boxWidth, leftPadding);
                printBoxLine("Longest Loss Streak: " + std::to_string(longestLossStreak), boxWidth, leftPadding);

                std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;

                std::string statsHint = "Press Enter to return";
                printBoxLine(statsHint, boxWidth, leftPadding);

                std::cout << std::string(leftPadding, ' ') << "╚" << repeatStr("═", boxWidth - 2) << "╝" << std::endl;

                _getch();
            } else if (selected == 4) {
                clear();
                resetCursor();

                std::cout << std::string(leftPadding, ' ') << "╔" << repeatStr("═", boxWidth - 2) << "╗" << std::endl;
                std::string nameTitle = " CHANGE NAME ";
                printBoxLine(T_TITLE + nameTitle + T_RESET, boxWidth, leftPadding);
                std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;

                if (!hasBeatenGame) {
                    printBoxLine("Chips: " + T_PRICE + formatNumber(totalChips) + T_RESET, boxWidth, leftPadding);
                    std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;
                    printBoxLine(T_LOSS + "Clear your debt first." + T_RESET, boxWidth, leftPadding);
                    std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;
                    std::string nameHint = "Press Enter to return";
                    printBoxLine(nameHint, boxWidth, leftPadding);
                    std::cout << std::string(leftPadding, ' ') << "╚" << repeatStr("═", boxWidth - 2) << "╝" << std::endl;
                    _getch();
                } else if (playerName.empty()) {
                    printBoxLine("Chips: " + T_PRICE + formatNumber(totalChips) + T_RESET, boxWidth, leftPadding);
                    std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;
                    printBoxLine("You don't have a name yet.", boxWidth, leftPadding);
                    printBoxLine("Enter your name (8 chars max) or 0 to cancel:", boxWidth, leftPadding);
                    std::cout << std::string(leftPadding, ' ') << "╚" << repeatStr("═", boxWidth - 2) << "╝" << std::endl;
                    std::cout << std::string(leftPadding, ' ') << "> ";

                    std::string rawInput;
                    std::getline(std::cin, rawInput);

                    if (rawInput != "0" && !rawInput.empty()) {
                        std::string clean = sanitizeName(rawInput);
                        if (!clean.empty()) {
                            playerName = clean;
                            saveGame();

                            clear();
                            resetCursor();
                            std::cout << std::string(leftPadding, ' ') << "╔" << repeatStr("═", boxWidth - 2) << "╗" << std::endl;
                            std::cout << std::string(leftPadding, ' ') << "║" << std::string(boxWidth - 2, ' ') << "║" << std::endl;
                            printBoxLine(T_WIN + " Name set to " + playerName + " " + T_RESET, boxWidth, leftPadding);
                            std::cout << std::string(leftPadding, ' ') << "║" << std::string(boxWidth - 2, ' ') << "║" << std::endl;
                            std::cout << std::string(leftPadding, ' ') << "╚" << repeatStr("═", boxWidth - 2) << "╝" << std::endl;
                            std::cout << std::string(leftPadding, ' ') << "Press Enter to continue...";
                            _getch();
                        } else {
                            clear();
                            resetCursor();
                            std::cout << std::string(leftPadding, ' ') << "╔" << repeatStr("═", boxWidth - 2) << "╗" << std::endl;
                            std::cout << std::string(leftPadding, ' ') << "║" << std::string(boxWidth - 2, ' ') << "║" << std::endl;
                            printBoxLine(T_LOSS + " Invalid name. " + T_RESET, boxWidth, leftPadding);
                            std::cout << std::string(leftPadding, ' ') << "║" << std::string(boxWidth - 2, ' ') << "║" << std::endl;
                            std::cout << std::string(leftPadding, ' ') << "╚" << repeatStr("═", boxWidth - 2) << "╝" << std::endl;
                            std::cout << std::string(leftPadding, ' ') << "Press Enter to continue...";
                            _getch();
                        }
                    }
                } else {
                    int cost = getNameChangeCost(nameChangeCount);

                    printBoxLine("Current Name: " + T_SPECIAL + playerName + T_RESET, boxWidth, leftPadding);
                    printBoxLine("Chips: " + T_PRICE + formatNumber(totalChips) + T_RESET, boxWidth, leftPadding);

                    std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;

                    printBoxLine("Change cost: " + T_LOSS + std::to_string(cost) + T_RESET + " chips", boxWidth, leftPadding);

                    if (totalChips < cost) {
                        std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;
                        printBoxLine(T_LOSS + "Not enough chips." + T_RESET, boxWidth, leftPadding);
                        std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;
                        std::string nameHint = "Press Enter to return";
                        printBoxLine(nameHint, boxWidth, leftPadding);
                        std::cout << std::string(leftPadding, ' ') << "╚" << repeatStr("═", boxWidth - 2) << "╝" << std::endl;
                        _getch();
                    } else {
                        std::cout << std::string(leftPadding, ' ') << "╠" << repeatStr("═", boxWidth - 2) << "╣" << std::endl;
                        printBoxLine("Enter new name (8 chars max) or 0 to cancel:", boxWidth, leftPadding);
                        std::cout << std::string(leftPadding, ' ') << "╚" << repeatStr("═", boxWidth - 2) << "╝" << std::endl;
                        std::cout << std::string(leftPadding, ' ') << "> ";

                        std::string rawInput;
                        std::getline(std::cin, rawInput);

                        if (rawInput != "0" && !rawInput.empty()) {
                            std::string clean = sanitizeName(rawInput);
                            if (!clean.empty()) {
                                totalChips = subClamped(totalChips, cost);
                                nameChangeCount++;
                                playerName = clean;
                                saveGame();

                                clear();
                                resetCursor();
                                std::cout << std::string(leftPadding, ' ') << "╔" << repeatStr("═", boxWidth - 2) << "╗" << std::endl;
                                std::cout << std::string(leftPadding, ' ') << "║" << std::string(boxWidth - 2, ' ') << "║" << std::endl;
                                printBoxLine(T_WIN + " Name changed to " + playerName + " " + T_RESET, boxWidth, leftPadding);
                                printBoxLine(T_LOSS + " -" + std::to_string(cost) + " chips " + T_RESET, boxWidth, leftPadding);
                                std::cout << std::string(leftPadding, ' ') << "║" << std::string(boxWidth - 2, ' ') << "║" << std::endl;
                                std::cout << std::string(leftPadding, ' ') << "╚" << repeatStr("═", boxWidth - 2) << "╝" << std::endl;
                                std::cout << std::string(leftPadding, ' ') << "Press Enter to continue...";
                                _getch();
                            } else {
                                clear();
                                resetCursor();
                                std::cout << std::string(leftPadding, ' ') << "╔" << repeatStr("═", boxWidth - 2) << "╗" << std::endl;
                                std::cout << std::string(leftPadding, ' ') << "║" << std::string(boxWidth - 2, ' ') << "║" << std::endl;
                                printBoxLine(T_LOSS + " Invalid name. " + T_RESET, boxWidth, leftPadding);
                                std::cout << std::string(leftPadding, ' ') << "║" << std::string(boxWidth - 2, ' ') << "║" << std::endl;
                                std::cout << std::string(leftPadding, ' ') << "╚" << repeatStr("═", boxWidth - 2) << "╝" << std::endl;
                                std::cout << std::string(leftPadding, ' ') << "Press Enter to continue...";
                                _getch();
                            }
                        }
                    }
                }
            } else {
                inProfile = false;
            }
        }
    }
}
#include "cipher.h"
#include <iostream>
#include <string>
#include <sstream>

void printUsage(const char* progName) {
    std::cout << "Usage:\n"
              << "  " << progName << " encrypt <key> <text>\n"
              << "  " << progName << " decrypt <key> <text>\n"
              << "  " << progName << " interactive\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage(argv[0]);
        return 1;
    }

    std::string mode = argv[1];

    if (mode == "interactive") {
        std::cout << "=== VaultChip ===\n"
                  << "Commands: encrypt, decrypt, quit\n\n";

        std::string command;
        while (true) {
            std::cout << "> ";
            if (!std::getline(std::cin, command)) break;

            if (command == "quit" || command == "exit") break;

            if (command != "encrypt" && command != "decrypt") {
                std::cout << "Unknown command.\n";
                continue;
            }

            std::cout << "Key: ";
            std::string key;
            std::getline(std::cin, key);

            std::cout << "Text: ";
            std::string text;
            std::getline(std::cin, text);

            try {
                if (command == "encrypt") {
                    std::cout << "Result: " << VaultChip::encrypt(text, key) << "\n\n";
                } else {
                    std::cout << "Result: " << VaultChip::decrypt(text, key) << "\n\n";
                }
            } catch (const std::exception& e) {
                std::cout << "Error: " << e.what() << "\n\n";
            }
        }
        return 0;
    }

    if (argc < 4) {
        printUsage(argv[0]);
        return 1;
    }

    std::string key = argv[2];

    std::stringstream ss;
    for (int i = 3; i < argc; ++i) {
        if (i > 3) ss << " ";
        ss << argv[i];
    }
    std::string text = ss.str();

    try {
        if (mode == "encrypt") {
            std::cout << VaultChip::encrypt(text, key) << "\n";
        } else if (mode == "decrypt") {
            std::cout << VaultChip::decrypt(text, key) << "\n";
        } else {
            printUsage(argv[0]);
            return 1;
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
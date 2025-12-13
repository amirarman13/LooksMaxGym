#pragma once
#include <iostream>
#include <string>
#include <cstdlib>

class UIHelper {
public:
    // Clear the console screen
    static void clearScreen() {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif
    }

    // Display a header with border
    static void displayHeader(const std::string& title) {
        std::cout << "\n";
        std::cout << "╔════════════════════════════════════════════════╗\n";
        std::cout << "║";
        int padding = (48 - title.length()) / 2;
        for (int i = 0; i < padding; i++) std::cout << " ";
        std::cout << title;
        for (int i = 0; i < 48 - padding - title.length(); i++) std::cout << " ";
        std::cout << "║\n";
        std::cout << "╚════════════════════════════════════════════════╝\n";
        std::cout << "\n";
    }

    // Display a simple divider
    static void displayDivider() {
        std::cout << "------------------------------------------------\n";
    }

    // Display error message
    static void displayError(const std::string& message) {
        std::cout << "\n[ERROR] " << message << "\n\n";
    }

    // Display success message
    static void displaySuccess(const std::string& message) {
        std::cout << "\n[SUCCESS] " << message << "\n\n";
    }

    // Display info message
    static void displayInfo(const std::string& message) {
        std::cout << "\n[INFO] " << message << "\n\n";
    }

    // Wait for user to press enter
    static void waitForEnter() {
        std::cout << "\nPress ENTER to continue...";
        std::cin.ignore();
        std::cin.get();
    }

    // Get input with prompt
    static std::string getInput(const std::string& prompt) {
        std::string input;
        std::cout << prompt;
        std::getline(std::cin, input);
        return input;
    }

    // Get password input (still visible, but with prompt)
    static std::string getPassword(const std::string& prompt) {
        std::string password;
        std::cout << prompt;
        std::getline(std::cin, password);
        return password;
    }

    // Display menu options
    static void displayMenuOptions(const std::vector<std::string>& options) {
        for (size_t i = 0; i < options.size(); i++) {
            std::cout << "  [" << (i + 1) << "] " << options[i] << "\n";
        }
        std::cout << "\n";
    }

    // Get menu choice
    static int getMenuChoice(int maxChoice) {
        int choice;
        std::cout << "Enter your choice (1-" << maxChoice << "): ";
        
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            return -1;
        }
        
        std::cin.ignore(10000, '\n');
        
        if (choice < 1 || choice > maxChoice) {
            return -1;
        }
        
        return choice;
    }
};

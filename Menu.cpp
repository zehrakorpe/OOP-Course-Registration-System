

// Author: Zehra Korpe
// Date: 23.12.2026
// Menu class function implementations

#include "Menu.h"
#include <iostream>

using namespace std;

Menu::Menu(const string& menuTitle) {
    title = menuTitle;
}

void Menu::addOption(const string& option) {
    options.push_back(option);
}

void Menu::display() const {
    cout << "\n--- " << title << " ---" << endl;
    for (size_t i = 0; i < options.size(); i++) {
        cout << i + 1 << ". " << options[i] << endl;
    }
}

int Menu::getChoice() const {
    // avoid infinite loop if there are no options
    if (options.empty()) {
        return -1;
    }

    int choice;
    while (true) {
        cout << "Your choice: ";
        cin >> choice;

        // clear invalid input if non-numeric value is entered
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Please enter a valid number!" << endl;
            continue;
        }

        if (choice >= 1 && choice <= static_cast<int>(options.size())) {
            return choice;
        }

        cout << "Invalid choice! Please try again." << endl;
    }
}

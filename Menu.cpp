
// Yazar: Zehra Korpe
// Tarih: 23.12.2026
// Menu sinifi fonksiyonlari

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
    // secenek yoksa sonsuz donguye girmesin diye
    if (options.empty()) {
        return -1;
    }

    int choice;
    while (true) {
        cout << "Seciminiz: ";
        cin >> choice;

        // sayi yerine harf vb. girilirse temizle
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Lutfen gecerli bir sayi girin!" << endl;
            continue;
        }

        if (choice >= 1 && choice <= static_cast<int>(options.size())) {
            return choice;
        }

        cout << "Gecersiz secim! Tekrar deneyin." << endl;
    }
}

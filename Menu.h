// Yazar: Zehra Korpe
// Tarih: 23.12.2026
// Konsol menulerini nesne olarak tutan sinif

#ifndef MENU_H
#define MENU_H

#include <string>
#include <vector>

class Menu {
private:
    std::string title;
    std::vector<std::string> options;

public:
    Menu(const std::string& menuTitle);

    void addOption(const std::string& option);
    void display() const;
    int getChoice() const;
};

#endif

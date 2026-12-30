// Author: Zehra Korpe
// Date: 23.12.2026
// Class representing console menus as objects

#ifndef MENU_H
#define MENU_H

#include <string>
#include <vector>

class Department;

class Menu {
private:
    std::string title;
    std::vector<std::string> options;

public:
    Menu(const std::string& menuTitle);

    void addOption(const std::string& option);
    void display() const;
    int getChoice() const;
    bool administration(Department& dept);
};

#endif

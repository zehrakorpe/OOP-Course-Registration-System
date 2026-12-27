/**
 Kevser Nar
 27.12.2026
 User sinifinin uye fonksiyonlari
*/

#include "User.h"

User::User(int id, const std::string& name, const std::string& username, const std::string& password)
    : userID(id), name(name), username(username), password(password) {}

int User::getID() const {
    return userID;
}

std::string User::getName() const {
    return name;
}

std::string User::getUsername() const {
    return username;
}

bool User::checkAccount(const std::string& user, const std::string& pass) const {
    return (this->username == user && this->password == pass);
}

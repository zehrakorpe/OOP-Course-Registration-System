/**
 Kevser Nar
 27.12.2026
 Farkli kullanici turleri olmasina ragmen hepsi ortak ozelliklere sahip ve ayni
 islemleri bulunuyor bu yuzden kod tekrarini onleme amaciyla ortak yapiyi bir
 abstract base class icinde tanimladim
*/

#ifndef USER_H
#define USER_H

#include <string>

// Circular dependency'yi onlemek icin forward declaration kullandim
class Department;

class User {
protected:
    int userID;
    std::string name;
    std::string username;
    std::string password;

public:

    User(int id, const std::string& name, const std::string& username, const std::string& password);

    // Abstract base class oldugu icin destructor virtual olmalidir
    virtual ~User() = default;

    int getID() const;
    std::string getName() const;
    std::string getUsername() const;

    bool checkAccount(const std::string& user, const std::string& pass) const;

    // Pure virtual seklinde olamli cunku bunu zaten normal bir kullanici degil ogrenci
    // ya da hoca kullanir ve o kisimlari kendi doldurmalidir
    virtual std::string getRole() const = 0;
    virtual void showMenu(Department& dept) = 0;
    virtual void printProperties() const = 0;
};

#endif // USER_H

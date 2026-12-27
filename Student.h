/**
  Kevser Nar
  27.12.2026
  User sinifindan inheritance alarak ogrenciyi temsil etmek icin olusturuldu
*/

#ifndef STUDENT_H
#define STUDENT_H

#include "User.h"

class Student : public User {
private:
    int maxCredits;

public:
    // maxCredits 30 olarak aldim
    Student(int id, const std::string& name, const std::string& username, const std::string& password, int maxCredits = 30);
    ~Student() override = default;

    int getMaxCredits() const;

    // User sinifindan gelen pure virtual methodlari override ederek ogrenciye ozel
    // doldurmamizi sagliyor
    std::string getRole() const override;
    void showMenu(Department& dept) override;
    void printProperties() const override;
};

#endif // STUDENT_H

/**
  Kevser Nar
  27.12.2026
  Student.h gibi User sinifindan inheritance alarak bu sefer ogretim uyesini temsil etmek icin olusturuldu
*/

#ifndef INSTRUCTOR_H
#define INSTRUCTOR_H

#include "User.h"

class Instructor : public User {
private:
    std::string title;

public:
    Instructor(int id, const std::string& name, const std::string& username, const std::string& password, const std::string& title);
    ~Instructor() override = default;

    std::string getTitle() const;
    std::string getFullName() const; //Course sinifiyla entegrasyon saglayarak unvan ve ad-soyad birlestirmek icin ekledim

    std::string getRole() const override;
    void showMenu(Department& dept) override;
    void printProperties() const override;
};

#endif // INSTRUCTOR_H

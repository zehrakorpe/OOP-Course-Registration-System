/**
  Kevser Nar
  27.12.2026
  Student.cpp'de de oldugu gibi bu sefer oretim uyesinin bilgileini gostermek ve onun ozelinde
  konsol menu osturmak icin yazdim
*/

#include "Instructor.h"
#include "Department.h"
#include "Course.h"
#include <iostream>
#include <stdexcept>

Instructor::Instructor(int id, const std::string& name, const std::string& username, const std::string& password, const std::string& title)
    : User(id, name, username, password), title(title) {}

std::string Instructor::getTitle() const {
    return title;
}

std::string Instructor::getFullName() const {
    return title + " " + name;
}


std::string Instructor::getRole() const {
    return "Instructor";
}

void Instructor::printProperties() const {
    std::cout << "[Ogretim Elemani] ID: " << userID
              << " | " << title << " " << name << std::endl;
}

// hocanin sadece kendi verdigi dersleri listelemesini not girisini baslatmasini not
// girmesini notlari kesinlestirmesini ve not listesini yazdirmsini saglamak icin

void Instructor::showMenu(Department& dept) {
    int choice = 0;
    while (choice != 8) {
        std::cout << "\n--- Ogretim Elemani Menusu (" << title << " " << name << ") ---\n"
                  << "1. Derslerimi goster\n"
                  << "2. Degerlendirme ekle\n"
                  << "3. Notlandirma politikasini degistir\n"
                  << "4. Not girisini baslat\n"
                  << "5. Not gir\n"
                  << "6. Notlari kesinlestir\n"
                  << "7. Not listesini goster\n"
                  << "8. Oturumu kapat\n"
                  << "Seciminiz: ";
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Gecersiz secim, lutfen bir sayi giriniz.\n";
            continue;
        }

        try {
            if (choice == 1) {
                dept.listCoursesByInstructor(userID);
            }
            else if (choice == 4) {
                int courseID;
                std::cout << "Ders kimligi: ";
                std::cin >> courseID;
                Course* c = dept.findCourse(courseID);
                c->startGrading();
                std::cout << courseID << " numarali ders icin not girisi baslatildi.\n";
            }
            else if (choice == 5) {
                int courseID, studentID, index;
                double score;
                std::cout << "Ders ID: "; std::cin >> courseID;
                std::cout << "Ogrenci ID: "; std::cin >> studentID;
                std::cout << "Degerlendirme indexi (0'dan baslar): "; std::cin >> index;
                std::cout << "Not: "; std::cin >> score;
                Course* c = dept.findCourse(courseID);
                c->enterScore(studentID, index, score);
                std::cout << "Not basariyla kaydedildi.\n";
            }
            else if (choice == 6) {
                int courseID;
                std::cout << "Ders kimligi: ";
                std::cin >> courseID;
                Course* c = dept.findCourse(courseID);
                c->finalizeGrades();
                std::cout << "Notlar kesinlestirildi.\n";
            }
            else if (choice == 7) {
                int courseID;
                std::cout << "Ders kimligi: ";
                std::cin >> courseID;
                Course* c = dept.findCourse(courseID);
                c->printGradeList();
            }
            else if (choice == 2 || choice == 3) {
                // 1. ve 2. kisilere gore ekleme yapicam
                std::cout << "Bu islem diger grup uyelerinin siniflariyla entegrasyon asamasinda baglanacaktir.\n";
            }
            else if (choice == 8) {
                std::cout << "Oturum kapatiliyor...\n";
            }
            else {
                std::cout << "Gecersiz secim!\n";
            }
        } catch (const std::exception& e) {
            std::cout << "HATA: " << e.what() << "\n";
        }
    }
}

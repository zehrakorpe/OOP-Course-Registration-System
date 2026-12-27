/**
  Kevser Nar
  27.12.2026
  Ogrenci nesnesinin ozelliklerini yazdirip kredi sinirini kontrol ederek olusturmak
  ve ogrenci ozelinde konsol menu olusturmak icin yazdim
*/

#include "Student.h"
#include "Department.h"
#include "Course.h"
#include <iostream>
#include <stdexcept>

// Bilgileri User sinifina gonderip maxCreditsi kaydetmeyi ve 0 veya altinda bir kredi
// durumunda invalid_argument firlatip hatali nesne olusmasini engellemeyi amacladim
Student::Student(int id, const std::string& name, const std::string& username, const std::string& password, int maxCredits)
    : User(id, name, username, password), maxCredits(maxCredits) {
    if (maxCredits <= 0) {
        throw std::invalid_argument("Maksimum kredi 0'dan buyuk olmalidir.");
    }
}

int Student::getMaxCredits() const {
    return maxCredits;
}

std::string Student::getRole() const {
    return "Student";
}

void Student::printProperties() const {
    std::cout << "[Ogrenci] ID: " << userID
              << " | Ad Soyad: " << name
              << " | Max Kredi: " << maxCredits << std::endl;
}

void Student::showMenu(Department& dept) {
    int choice = 0;
    while (choice != 5) {
        std::cout << "\n--- Ogrenci Menusu (" << name << ") ---\n"
                  << "1. Dersleri listele\n"
                  << "2. Derse kaydol\n"
                  << "3. Dersi birak\n"
                  << "4. Derslerimi ve notlarimi goster\n"
                  << "5. Oturumu kapat\n"
                  << "Seciminiz: ";
        std::cin >> choice;

        // Hatali giris kontrolu
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Gecersiz secim, lutfen bir sayi giriniz.\n";
            continue;
        }

        try {
            if (choice == 1) {
                dept.listCourses();
            }
            else if (choice == 2) {
                int courseID;
                std::cout << "Kayit olunacak ders kimligi: ";
                std::cin >> courseID;
                dept.enroll(this, courseID);
                std::cout << "Islem basarili. Guncel toplam kredi: "
                          << dept.totalCredits(userID) << "/" << maxCredits << "\n";
            }
            else if (choice == 3) {
                int courseID;
                std::cout << "Birakilacak ders kimligi: ";
                std::cin >> courseID;
                Course* c = dept.findCourse(courseID);
                c->drop(userID);
                std::cout << courseID << " numarali dersten basariyla ayrildiniz.\n";
            }
            else if (choice == 4) {
                std::cout << "Toplam Kredi: " << dept.totalCredits(userID) << "/" << maxCredits << "\n";
                // course kismina gore ekleme olacak
                std::cout << "(Ders ve not detaylari Course entegrasyonu ile listelenecektir.)\n";
            }
            else if (choice == 5) {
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

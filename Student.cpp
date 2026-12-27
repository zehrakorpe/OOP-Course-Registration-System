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
        throw std::invalid_argument("Maximum credits must be greater than 0.");
    }
}

int Student::getMaxCredits() const {
    return maxCredits;
}

std::string Student::getRole() const {
    return "Student";
}

void Student::printProperties() const {
    std::cout << "[Student] ID: " << userID
              << " | Full Name: " << name
              << " | Current total credits: " << maxCredits << std::endl;
}

void Student::showMenu(Department& dept) {
    int choice = 0;
    while (choice != 5) {
        std::cout << "\n--- Student Menu (" << name << ") ---\n"
                  << "1. List Courses\n"
                  << "2. Enroll in a Course\n"
                  << "3. Drop a Course\n"
                  << "4. Transcript / Total Credits\n"
                  << "5. Logout\n"
                  << "Your choice: ";
        std::cin >> choice;

        // Hatali giris kontrolu
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid input, please enter a number.\n";
            continue;
        }

        try {
            if (choice == 1) {
                dept.listCourses();
            }
            else if (choice == 2) {
                int courseID;
                std::cout << "Course ID to enroll: ";
                std::cin >> courseID;
                dept.enroll(this, courseID);
                std::cout << "Enrollment successful. Current total credit: "
                          << dept.totalCredits(userID) << "/" << maxCredits << "\n";
            }
            else if (choice == 3) {
                int courseID;
                std::cout << "Course ID to drop: ";
                std::cin >> courseID;
                Course* c = dept.findCourse(courseID);
                c->drop(userID);
                std::cout << "Successfully dropped course " << courseID << ".\n";
            }
            else if (choice == 4) {
                std::cout << "Total Credits: " << dept.totalCredits(userID) << "/" << maxCredits << "\n";
                dept.printStudentTranscript(userID);
            }
            else if (choice == 5) {
                std::cout << "Logging out...\n";
            }
            else {
                std::cout << "Invalid choice!\n";
            }
        } catch (const std::exception& e) {
            std::cout << "ERROR: " << e.what() << "\n";
        }
    }
}

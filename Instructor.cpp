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
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"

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
    std::cout << "[Instructor] ID: " << userID
              << " | " << title << " " << name << std::endl;
}

// hocanin sadece kendi verdigi dersleri listelemesini not girisini baslatmasini not
// girmesini notlari kesinlestirmesini ve not listesini yazdirmsini saglamak icin

void Instructor::showMenu(Department& dept) {
    int choice = 0;
    while (choice != 8) {
        std::cout << "\n--- Instructor Menu (" << title << " " << name << ") ---\n"
                  << "1. List My Courses\n"
                  << "2. Add Assessment\n"
                  << "3. Change Grading Policy\n"
                  << "4. Open Grade Entry\n"
                  << "5. Enter Grade\n"
                  << "6. Finalize Grades\n"
                  << "7. Show Grade List\n"
                  << "8. Logout\n"
                  << "Your choice: ";
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid input, please enter a number.\n";
            continue;
        }

        try {
            if (choice == 1) {
                dept.listCoursesByInstructor(userID);
            }
            else if (choice == 4) {
                int courseID;
                std::cout << "Course ID: ";
                std::cin >> courseID;
                Course* c = dept.findCourse(courseID);
                c->startGrading();
                std::cout << "Grade entry started for course " << courseID << ".\n";
            }
            else if (choice == 5) {
                int courseID, studentID, index;
                double score;
                std::cout << "Course ID: "; std::cin >> courseID;
                std::cout << "Student ID: "; std::cin >> studentID;
                std::cout << "Assessment index (starts from 0): "; std::cin >> index;
                std::cout << "Score: "; std::cin >> score;
                Course* c = dept.findCourse(courseID);
                c->enterScore(studentID, index, score);
                std::cout << "Score saved successfully.\n";
            }
            else if (choice == 6) {
                int courseID;
                std::cout << "Course ID: ";
                std::cin >> courseID;
                Course* c = dept.findCourse(courseID);
                c->finalizeGrades();
                std::cout << "Grades finalized.\n";
            }
            else if (choice == 7) {
                int courseID;
                std::cout << "Course ID: ";
                std::cin >> courseID;
                Course* c = dept.findCourse(courseID);
                c->printGradeList();
            }
            else if (choice == 2) {
    int courseID, type;
    std::string assessName;
    double weight, extra;

    std::cout << "Course ID: ";
    std::cin >> courseID;
    Course* c = dept.findCourse(courseID);

    std::cout << "Assessment type (1: Exam, 2: Homework, 3: Project): ";
    std::cin >> type;
    std::cout << "Name: ";
    std::cin >> assessName;
    std::cout << "Weight (e.g. 0.4): ";
    std::cin >> weight;

    if (type == 1) {
        std::cout << "Minimum passing score (minScore): ";
        std::cin >> extra;
        c->addAssessment(new Exam(assessName, weight, extra));
        std::cout << "Exam added successfully.\n";
    }
    else if (type == 2) {
        std::cout << "Maximum score (maxScore): ";
        std::cin >> extra;
        c->addAssessment(new Homework(assessName, weight, extra));
        std::cout << "Homework added successfully.\n";
    }
    else if (type == 3) {
        std::cout << "Bonus limit (bonusLimit): ";
        std::cin >> extra;
        c->addAssessment(new Project(assessName, weight, extra));
        std::cout << "Project added successfully.\n";
    }
    else {
        std::cout << "Invalid assessment type!\n";
    }
}
else if (choice == 3) {
    int courseID, policyChoice;
    std::cout << "Course ID: ";
    std::cin >> courseID;
    Course* c = dept.findCourse(courseID);

    std::cout << "Grading policy (1: Letter Grade, 2: Pass/Fail): ";
    std::cin >> policyChoice;

    if (policyChoice == 1) {
        c->setPolicy(new LetterGrading());
        std::cout << "Letter grading policy selected.\n";
    }
    else if (policyChoice == 2) {
        c->setPolicy(new PassFailGrading());
        std::cout << "Pass/Fail grading policy selected.\n";
    }
    else {
        std::cout << "Invalid policy choice!\n";
    }
}

            else if (choice == 8) {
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

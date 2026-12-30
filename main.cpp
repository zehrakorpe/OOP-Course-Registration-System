// Author: Zehra Korpe
// Date: 28.12.2026
// Main file for the Course Registration and Grading System

#include <iostream>
#include <stdexcept>
#include <string>

#include "Department.h"
#include "Student.h"
#include "Instructor.h"
#include "Course.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "Menu.h"

void printLine(char ch = '-', int len = 50) {
    for (int i = 0; i < len; ++i) std::cout << ch;
    std::cout << "\n";
}

void printHeader(const std::string& title) {
    std::cout << "\n";
    printLine('=');
    std::cout << "  " << title << "\n";
    printLine('=');
}

int main() {
    Department dept("Computer Engineering");

    GradingPolicy* letterPolicy = new LetterGrading();
    GradingPolicy* passFailPolicy = new PassFailGrading();

    // instructors
    Instructor* ins1 = new Instructor(1, "Kemal Demir", "kdemir", "1234", "Dr.");
    Instructor* ins2 = new Instructor(2, "Nihal Kaya", "nkaya", "1234", "Prof. Dr.");
    dept.addUser(ins1);
    dept.addUser(ins2);

    // students
    Student* s1 = new Student(1001, "Deniz Aksoy", "daksoy", "12345", 30);
    Student* s2 = new Student(1002, "Eren Kurt", "ekurt", "12345", 30);
    Student* s3 = new Student(1003, "Irem Polat", "ipolat", "12345", 30);
    Student* s4 = new Student(1004, "Oguz Yilmaz", "oyilmaz", "12345", 30);
    Student* s5 = new Student(1005, "Can Yildiz", "canyildiz", "12345", 30);
    dept.addUser(s1);
    dept.addUser(s2);
    dept.addUser(s3);
    dept.addUser(s4);
    dept.addUser(s5);

    // courses and assessments (weights add up to 100)
    Course* c1 = new Course(101, "Object Oriented Programming I", 4, 30, ins1);
    c1->setPolicy(letterPolicy);
    c1->addAssessment(new Exam("Midterm", 30, 0));
    c1->addAssessment(new Homework("Homework", 20, 10));
    c1->addAssessment(new Exam("Final", 50, 40));
    dept.addCourse(c1);

    Course* c2 = new Course(102, "Data Structures", 4, 30, ins2);
    c2->setPolicy(letterPolicy);
    c2->addAssessment(new Exam("Midterm", 30, 0));
    c2->addAssessment(new Project("Project", 30, 10));
    c2->addAssessment(new Exam("Final", 40, 40));
    dept.addCourse(c2);

    Course* c3 = new Course(103, "Digital Design", 3, 25, ins1);
    c3->setPolicy(passFailPolicy);
    c3->addAssessment(new Exam("Midterm", 40, 0));
    c3->addAssessment(new Homework("Lab", 20, 100));
    c3->addAssessment(new Exam("Final", 40, 0));
    dept.addCourse(c3);

    Course* c4 = new Course(104, "Differential Equations", 3, 25, ins2);
    c4->setPolicy(passFailPolicy);
    c4->addAssessment(new Exam("Midterm", 35, 0));
    c4->addAssessment(new Homework("Quiz", 15, 10));
    c4->addAssessment(new Exam("Final", 50, 0));
    dept.addCourse(c4);

    // welcome banner
    std::cout << "+------------------------------------------------+\n";
    std::cout << "|     COURSE REGISTRATION & GRADING SYSTEM       |\n";
    std::cout << "|       Department of Computer Engineering       |\n";
    std::cout << "|               Academic Term 2026               |\n";
    std::cout << "+------------------------------------------------+\n";

    // main menu
    Menu mainMenu("Main Menu");
    mainMenu.addOption("Login to System");
    mainMenu.addOption("View Course Catalog");
    mainMenu.addOption("Administration System");
    mainMenu.addOption("Exit");

    int choice = 0;

    bool running=true;

    while (running && choice != 4) {
        std::cout << "\n";
        printLine('-');
        mainMenu.display();
        printLine('-');
        choice = mainMenu.getChoice();

        if (choice == 1) {
            std::string username, password;
            printHeader("USER LOGIN");
            std::cout << "  >> Username : ";
            std::cin >> username;
            std::cout << "  >> Password : ";
            std::cin >> password;

            try {
                User* currentUser = dept.login(username, password);
                printHeader("LOGIN SUCCESSFUL");
                std::cout << "  Welcome, " << currentUser->getName()
                          << " (" << currentUser->getRole() << ")\n";
                printLine('-');
                currentUser->showMenu(dept);
            } catch (const std::exception& e) {
                std::cout << "\n  [!] Error: " << e.what() << "\n";
            }
        } else if (choice == 2) {
            printHeader("COURSE CATALOG");
            dept.listCourses();
            printLine('=');
        } else if (choice == 3) {
            running=mainMenu.administration(dept);
        } else if (choice == 4) {
            std::cout << "\n+------------------------------------------------+\n";
            std::cout << "|    Thank you for using the system. Goodbye!    |\n";
            std::cout << "+------------------------------------------------+\n\n";
        } else {
            std::cout << "\n  [!] Invalid choice. Please enter 1, 2 or 3.\n";
        }
    }

    // users and courses are cleaned up in ~Department()
    delete letterPolicy;
    delete passFailPolicy;

    return 0;
}


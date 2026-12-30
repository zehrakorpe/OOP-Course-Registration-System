/**
  Kevser Nar
  27.12.2026
  Department sinifi arama giris dogrulama kredi hesabý ve ders kayit
  kurallari ile ilgili uye fonksiyonlari
*/

#include "Department.h"
#include "User.h"
#include "Student.h"
#include "Course.h"
#include "Instructor.h"
#include <iostream>
#include <stdexcept>

Department::Department(const std::string& name) : name(name) {}

Department::~Department() {
    // Bellek sizintisi onlemek icin pointerlari silmek icin
    // boylece memory leaki onlemeye calistim
    for (User* u : users) {
        delete u;
    }
    for (Course* c : courses) {
        delete c;
    }
}

std::string Department::getName() const {
    return name;
}

void Department::addUser(User* u) {
    if (u != nullptr) {
        users.push_back(u);
    }
}

void Department::addCourse(Course* c) {
    if (c != nullptr) {
        courses.push_back(c);
    }
}

User* Department::login(const std::string& user, const std::string& pass) const {
    for (User* u : users) {
        if (u->checkAccount(user, pass)) {
            return u;
        }
    }
    // Listedeki tum kullanicilari gezip checkAccount sorup esleseni dondurmesi gerek
    // eslesen yoksa bu kisimda runtime_error firlatir
    throw std::runtime_error("Invalid username or password!");
}

Course* Department::findCourse(int courseID) const {
    for (Course* c : courses) {
        if (c->getID() == courseID) {
            return c;
        }
    }
    // Benzer sekilde bu sefer dersleri gezer ID esleseni dondurur eslesmeyen
    // icin runtime_error firlatir
    throw std::runtime_error("Course with the given ID was not found!");
}

//Butun dersleri gezip ogrencinin kayitli oldugu tum derslerin
// kredisini toplar ve dondurur

int Department::totalCredits(int studentID) const {
    int total = 0;
    for (Course* c : courses) {
        // Course sinifina eklenmesi gerekenler
        if (c->isStudentEnrolled(studentID)) {
            total += c->getCredits();
        }
    }
    return total;
}

void Department::enroll(Student* s, int courseID) {
    if (s == nullptr) {
        throw std::invalid_argument("Invalid student!");
    }

    Course* c = findCourse(courseID); // Ders yoksa exception firlatir

    // Ogrencinin toplam kredisi maxCreditsi asmasiyla ilgli kontrol kismi
    int currentCredits = totalCredits(s->getID());
    if (currentCredits + c->getCredits() > s->getMaxCredits()) {
        throw std::runtime_error("Credit limit exceeded! You cannot enroll in this course.");
    }

    c->enroll(s);
}

void Department::listCourses() const {
    std::cout << "\n--- " << name << " Department Course List ---\n";
    for (Course* c : courses) {
        c->printProperties();
    }
}

void Department::listCoursesByInstructor(int instructorID) const {
    std::cout << "\n--- Your Courses ---\n";
    for (Course* c : courses) {
        if (c->getInstructorID() == instructorID) {
            c->printProperties();
        }
    }
}
void Department::printStudentTranscript(int studentID) const {
    bool found = false;
    for (Course* c : courses) {
        if (c->isStudentEnrolled(studentID)) {
            c->printStudentGrade(studentID);
            found = true;
        }
    }
    if (!found) {
        std::cout << "You are not enrolled in any courses yet.\n";
    }
}

Instructor* Department::findInstructor(int instructorID) const {

    for(User* u : users) {

        Instructor* ins=dynamic_cast<Instructor*>(u);

        if(ins != nullptr && ins->getID() == instructorID)
            return ins;
    }

    throw std::runtime_error("Instructor not found!");
}

bool Department::userExists(int id) const {

    for(User* u : users) {
        if(u->getID() == id)
            return true;
    }
    return false;
}

bool Department::courseExists(int id) const {

    for(Course* c : courses) {
        if(c->getID() == id)
            return true;
    }
    return false;
}


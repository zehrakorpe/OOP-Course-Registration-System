/**
   Kevser Nar
   27.12.2026
   Sistemdeki tum kullanicilari ve tum dersleri bir yerde toplamak ve aralarindaki
   islemleri yapan sinif arayuzunu tanimlama amaciyla yazdim
*/

#ifndef DEPARTMENT_H
#define DEPARTMENT_H

#include <string>
#include <vector>

class User;
class Student;
class Course;
class Instructor;

class Department {
private:
    std::string name;
    std::vector<User*> users;
    std::vector<Course*> courses;

public:
    Department(const std::string& name);
    ~Department();

    std::string getName() const;

    void addUser(User* u);
    void addCourse(Course* c);

    // bizden istenilen methodlari kullandim
    User* login(const std::string& user, const std::string& pass) const;
    Course* findCourse(int courseID) const;
    void enroll(Student* s, int courseID);
    int totalCredits(int studentID) const;

    // yardimci listeleme methodlari
    void listCourses() const;
    void listCoursesByInstructor(int instructorID) const;
    void printStudentTranscript(int studentID) const;

    Instructor* findInstructor(int instructorID) const;
    bool userExists(int id) const;
    bool courseExists(int id) const;

};

#endif // DEPARTMENT_H


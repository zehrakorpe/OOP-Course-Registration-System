//Name: Dılara Sunal
//Date: 26.12.2026
//File: Course.h

#ifndef COURSE_H
#define COURSE_H

#include "CourseStatus.h"
#include "Enrollment.h"

#include <vector>
#include <string>

class Assessment;
class Student;
class Instructor;
class GradingPolicy;




class Course
{
    public:
        Course(int courseID, std::string name, int credits, int capacity, Instructor* instructor);
        ~Course();

        int getID() const;
        int getCredits() const;
        int getInstructorID() const;
        bool isStudentEnrolled(int studentID) const;

        void addAssessment(Assessment* a);
        void setPolicy(GradingPolicy* p);

        void enroll(Student* s);
        void drop(int studentID);

        void startGrading();
        void enterScore(int studentID, int index, double score);
        void finalizeGrades();

        void printGradeList() const;
        void printProperties() const;
        void printStudentGrade(int studentID) const;


    private:
        int courseID;
        std::string name;
        int credits;
        int capacity;
        CourseStatus status;
        Instructor* instructor;
        std::vector<Assessment*> assessments;
        std::vector<Enrollment> enrollments;
        GradingPolicy* policy;

};

#endif // COURSE_H

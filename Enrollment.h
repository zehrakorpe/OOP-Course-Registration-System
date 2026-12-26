//Name: DÝlara //Name: DÝlara Sunal
//Date: 26.12.2026
//File: Enrollment.h
//Date: 26.12.2026
//File: Enrollment.h

#ifndef ENROLLMENT_H
#define ENROLLMENT_H

#include <vector>
#include <string>

class Student;
class Assessment;


class Enrollment
{
    public:
        Enrollment(Student* student, int assessmentCount);
        ~Enrollment();

        void setScore(int index, double score);
        double calculateAverage(const std::vector<Assessment*>& assessments);
        void setLetter(const std::string& g);

        Student* getStudent() const;
        double getScore(int index) const;
        double getAverage() const;
        std::string getLetterGrade() const;


    private:
        Student* student;
        std::vector<double> scores;
        double average;
        std::string letterGrade;
};

#endif // ENROLLMENT_H

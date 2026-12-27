//Name: Dılara SUNAL
//Date: 26.12.2026
//File: Course.cpp

#include "Course.h"
#include "Assessment.h"
#include "Student.h"
#include "Instructor.h"
#include "GradingPolicy.h"
#include "User.h"

#include <iostream>
#include <stdexcept>
#include <vector>
#include <string>
#include <iomanip>
#include <sstream>


//Constructor
Course::Course(int courseID, std::string name, int credits, int capacity, Instructor* instructor)
        :courseID(courseID), name(name), credits(credits), capacity(capacity),
        status(CourseStatus::Open), instructor(instructor), assessments(), enrollments(),
        policy(nullptr)
{

}
//Deconstructor
Course::~Course()
{

}
//Returns course ID
int Course::getID() const
{
    return courseID;
}
//Returns credits
int Course::getCredits()
{
        return credits;
}
//Returns instructor ID
int Course::getInstructorID() const
{
        return instructor->getID();
}
//Controls whether given studentID is enrolled to class or not
bool Course::isStudentEnrolled(int studentID)
{
        for(int i=0; i<enrollments.size(); i++) {
                if(enrollments[i].getStudent()->getID()==studentID)
                        return true;
        }
        
        return false;
}
//Adds assessments with weights
void Course::addAssessment(Assessment* a)
{
    if(a==nullptr)
        throw std::invalid_argument("Assessment pointer does not point anything!");

    if(status!=CourseStatus::Open)
        throw std::logic_error("Course status is not open!");

    double totalWeight=0;

    for(int i=0; i<assessments.size(); i++)
        totalWeight+=assessments[i]->getWeight();

    if(totalWeight+a->getWeight()>100)
        throw std::logic_error("Total of assessments weight cannot be over 100!");

    assessments.push_back(a);
}
//Sets the grading policy
void Course::setPolicy(GradingPolicy* p)
{
    if(p==nullptr)
        throw std::invalid_argument("Policy pointer does not point anything!");

    if(status!=CourseStatus::Open)
        throw std::logic_error("Course status is not open!");

    policy=p;
}
//Enrolls a student to the course
void Course::enroll(Student* s)
{
    if(s==nullptr)
        throw std::invalid_argument("Student pointer does not point anything!");

    if(status!=CourseStatus::Open)
        throw std::logic_error("Course status is not open!");

    for(int i=0; i<enrollments.size(); i++)
        if(enrollments[i].getStudent()==s)
            throw std::invalid_argument("Student is already enrolled!");

    if(enrollments.size()>=capacity)
        throw std::invalid_argument("Course capacity is full!");

    enrollments.emplace_back(s, assessments.size());
}
//Drops the course from student
void Course::drop(int studentID)
{
    if(status!=CourseStatus::Open)
        throw std::logic_error("Course status is not open!");

    for(int i=0; i<enrollments.size(); i++) {
        if(studentID==enrollments[i].getStudent()->getID()) {
            enrollments.erase(enrollments.begin()+i);
            return;
        }
    }

    throw std::invalid_argument("Student "+std::to_string(studentID)+" is not enrolled!");
}
//Starts grading if course status is open
void Course::startGrading()
{
    if(status!=CourseStatus::Open)
        throw std::logic_error("Course status is not open!");

    if(policy==nullptr)
        throw std::invalid_argument("Grading policy has not been determined!");

    double totalWeight=0;

    for(int i=0; i<assessments.size(); i++)
        totalWeight+=assessments[i]->getWeight();

    if(std::abs(totalWeight1-100)>1e-6)
        throw std::logic_error("Total of assessments weight is not 100!");

    status=CourseStatus::Grading;
}
//Enters score of an assesment if course status is grading
void Course::enterScore(int studentID, int index, double score)
{
    if(status!=CourseStatus::Grading)
        throw std::logic_error("Course status is not suitable!");

    if(index<0 || index>=assessments.size())
        throw std::out_of_range("Invalid index!");

    Enrollment* target=nullptr;

    for(int i=0; i<enrollments.size(); i++)
        if(studentID==enrollments[i].getStudent()->getID()) {
            target=&enrollments[i];
            break;
        }

    if(target==nullptr)
        throw std::invalid_argument("Student "+std::to_string(studentID)+
                                        " is not enrolled to class!");

    assessments[index]->validateScore(score);

    target->setScore(index, score);
}
//Calculates averages and letter grades if course status is grading
void Course::finalizeGrades()
{
    if(status!=CourseStatus::Grading)
        throw std::logic_error("Course status is not suitable!");


    for(int i=0; i<enrollments.size(); i++) {
        enrollments[i].calculateAverage(assessments);

        bool passed=true;

        for(int j=0; j<assessments.size(); j++) {
            if(!assessments[j]->isPassing(enrollments[i].getScore(j))) {
                passed=false;
                break;
            }
        }

        enrollments[i].setLetter(policy->letterFor(enrollments[i].getAverage(), passed));
    }

    status=CourseStatus::Finalized;
}

namespace {
//Displays the information centered
    void printCentered(std::string text, int width)
    {
        int left=(width-text.length())/2;
        int right=width-text.length()-left;

            std::cout<<std::string(left, ' ')<<text<<std::string(right, ' ');
    }
//Displays the information centered
    void printCentered(double value, int width)
    {
        std::ostringstream stream;
        stream<<fixed<<setprecision(2)<<value;

        printCentered(stream.str(), width);
    }
//Displays the scores, averages and letter grades of all students
void Course::printGradeList() const
{
    printCentered("StudentID", 12);
    printCentered("Name Surname", 20);


    for(int i=0; i<assessments.size(); i++)
        printCentered(assessments[i]->getName(), 12);

    printCentered("Average", 12);
    printCentered("Grade", 12);

    std::cout<<std::endl;

    for(int i=0; i<enrollments.size(); i++) {
        printCentered(std::to_string(enrollments[i].getStudent()->getID()), 12);
        printCentered(enrollments[i].getStudent()->getName(), 20);

        for(int j=0; j<assessments.size(); j++)
            printCentered(enrollments[i].getScore(j), 12);

        printCentered(enrollments[i].getAverage(), 12);
        printCentered(enrollments[i].getLetterGrade(), 12);

        std::cout<<std::endl;
    }
}
//Displays all properties of the course
void Course::printProperties() const
{
    if(instructor==nullptr)
        throw std::invalid_argument("No instructor!");

    std::cout<<left<<setw(13)<<"CourseID: "<<courseID<<std::endl;
    std::cout<<left<<setw(13)<<"Name: "<<name<<std::endl;
    std::cout<<left<<setw(13)<<"Credits: "<<credits<<std::endl;
    std::cout<<left<<setw(13)<<"Capacity: "<<capacity<<std::endl;
    std::cout<<left<<setw(13)<<"Instructor: "<<instructor->getFullName()<<std::endl;
    std::cout<<left<<setw(13)<<"Status: ";

    switch(status) {
        case CourseStatus::Open:
            std::cout<<"Open";
            break;

        case CourseStatus::Grading:
            std::cout<<"Grading";
            break;

        case CourseStatus::Finalized:
            std::cout<<"Finalized";
            break;
    }

    std::cout<<std::endl;
}
//Displays the given studentID's information
void Course::printStudentGrade(int studentID) const
{
        for(int i=0; i<enrollments.size(); i++) {
                if(enrollments[i].getStudent()->getID==studentID) {
                        std::cout<<"Student: "<<enrollments[i].getStudent()->getName()<<std::endl;

                        for(int j=0; j<assessments.size(); j++) {
                                std::cout<<assessments[j]->getName()<<": "<<enrollments[i].getScore(j)<<std::endl;
                        }

                        std::cout<<"Average: "<<enrollments[i].getAverage()<<std::endl;
                        std::cout<<"Letter Grade: "<<enrollments[i].getLetterGrade()<<std::endl;

                        return;
                }
        }

        throw std::invalid_argument("Student is not enrolled in this course!");
}

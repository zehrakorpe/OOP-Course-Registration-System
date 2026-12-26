//Name: Dılara Sunal
//Date: 26.12.2026
//File: Enrollment.cpp

#include "Enrollment.h"
#include "Assessment.h"

#include <stdexcept>


//Constructor
Enrollment::Enrollment(Student* student, int assessmentCount)
            :student(student), scores(assessmentCount, 0.0), average(0.0), letterGrade("")
{

}
//Deconstructor
Enrollment::~Enrollment()
{

}
//Sets a score
void Enrollment::setScore(int index, double score)
{
    if(index<0 || index>=scores.size())
        throw std::out_of_range("Invalid index!");

    scores[index]=score;
}
//Calculates average from assessments
double Enrollment::calculateAverage(const std::vector<Assessment*>& assessments)
{
    if(scores.size()!=assessments.size())
        throw std::logic_error("Mismatch of assignment and score count!");

    average=0.0;

    for(int i=0; i<assessments.size(); i++)
        average+=assessments[i]->contribution(scores[i]);

    if(average>100)
        average=100;

    return average;
}
//Sets letter grade
void  Enrollment::setLetter(const std::string& g)
{
    letterGrade=g;
}
//Returns student
Student* Enrollment::getStudent() const
{
    return student;
}
//Returns score
double Enrollment::getScore(int index) const
{
    if(index<0 || index>=scores.size())
        throw std::out_of_range("Invalid index!");    
            
    return scores[index];
}

double Enrollment::getAverage() const
{
    return average;
}

std::string Enrollment::getLetterGrade() const
{
    return letterGrade;
}



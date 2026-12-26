// Name: Berke Demirbas
// Date: 26.12.2026
// File: test.cpp

#include <iostream>
#include "Exam.h"
#include "Homework.h"
#include "Project.h"

using namespace std;

int main() {

    //Create assessment objects
    Exam exam("Midterm", 30, 40);
    Homework homework("Assignment", 20, 10);
    Project project("Final Project", 20, 10);

    //Test maximum scores
    cout << "Maximum Scores:" << endl;
    cout << "Exam: " << exam.getMaxScore() << endl;
    cout << "Homework: " << homework.getMaxScore() << endl;
    cout << "Project: " << project.getMaxScore() << endl;

    //Test contribution calculations
    cout << "\nContributions:" << endl;
    cout << "Exam: " << exam.contribution(70) << endl;
    cout << "Homework: " << homework.contribution(8) << endl;
    cout << "Project: " << project.contribution(105) << endl;

    //Test passing condition
    cout << "\nExam Passing Test:" << endl;
    cout << "Score 70: " << exam.isPassing(70) << endl;
    cout << "Score 35: " << exam.isPassing(35) << endl;

    //Test polymorphism
    cout << "\nPolymorphism Test:" << endl;

    Assessment* assessments[3] = {
        &exam, &homework, &project
    };

    for (int i = 0; i < 3; i++) {
        cout << assessments[i]->getMaxScore() << endl;
    }

    //Test invalid score
    cout << "\nException Test:" << endl;

    try {
        exam.contribution(120);
    }
    catch (const exception& e) {
        cout << "Invalid score detected." << endl;
    }

    cout << "\nTests completed." << endl;

    return 0;
}

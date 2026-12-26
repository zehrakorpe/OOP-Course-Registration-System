// Name: Berke Demirbas
// Date: 26.12.2026
// File: Exam.h

#ifndef EXAM_H
#define EXAM_H

#include "Assessment.h"

class Exam : public Assessment {
private:
	double minScore;
public:
	//Constructor
	Exam(string name, double weight, double minScore);

	//Returns the maximum score (100)
	double getMaxScore() const override;

	//Calculates the exam contribution
	double contribution(double score) const override;

	//Checks the minimum passing score
	bool isPassing(double score) const override;

};

#endif // !EXAM_H


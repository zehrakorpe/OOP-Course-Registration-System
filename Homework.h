// Name: Berke Demirbas
// Date: 26.12.2026
// File: Homework.h

#ifndef HOMEWORK_H
#define HOMEWORK_H

#include "Assessment.h"

class Homework : public Assessment {
private:
	double maxScore;
public:
	//Constructor
	Homework(string name, double weight, double maxScore);

	//Returns the maximum score
	double getMaxScore() const override;

	//Calculates the homework contribution
	double contribution(double score) const override;
};

#endif // !HOMEWORK_H


// Name: Berke Demirbas
// Date: 26.12.2026
// File: Project.h

#ifndef PROJECT_H
#define PROJECT_H

#include "Assessment.h"

class Project : public Assessment {
private:
	double bonusLimit;
public:
	//Constructor
	Project(string name, double weight, double bonusLimit);

	//Returns the maximum score including bonus
	double getMaxScore() const override;

	//Calculates the project contribution
	double contribution(double score) const override;
};

#endif // !PROJECT_H


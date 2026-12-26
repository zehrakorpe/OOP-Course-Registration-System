// Name: Berke Demirbas
// Date: 26.12.2026
// File: Project.cpp

#include "Project.h"
#include <stdexcept>

//Constructor
Project::Project(string name, double weight, double bonusLimit)
	: Assessment(name, weight) {
	if (bonusLimit < 0) {
		throw invalid_argument("Bonus limit cannot be negative.");
	}
	this->bonusLimit = bonusLimit;
}

//Returns the maximum score including bonus
double Project::getMaxScore() const {
	return 100 + bonusLimit;
}

//Calculates the project contribution
double Project::contribution(double score) const {
	validateScore(score);
	return weight * score / 100;
}
// Name: Berke Demirbas
// Date: 26.12.2026
// File: Homework.cpp

#include "Homework.h"
#include <stdexcept>

//Constructor
Homework::Homework(string name, double weight, double maxScore) 
	: Assessment(name, weight) {
		if (maxScore <= 0) {
			throw invalid_argument("Maximum score must be greater than 0.");
		}
		this->maxScore = maxScore;
	}

//Returns the maximum score
double Homework::getMaxScore() const {
	return maxScore;
}

//Calculates the homework contribution
double Homework::contribution(double score) const {
	validateScore(score);
	return weight * score / maxScore;
}
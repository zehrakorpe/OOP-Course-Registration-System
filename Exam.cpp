// Name: Berke Demirbas
// Date: 26.12.2026
// File: Exam.cpp

#include "Exam.h"
#include <stdexcept>

//Constructor
Exam::Exam(string name, double weight, double minScore) 
	: Assessment (name, weight) { 
	if (minScore < 0 || minScore > 100) {
		throw invalid_argument("Invalid minimum score.");
	}
	this->minScore = minScore;
}

//Returns the maximum score
double Exam::getMaxScore() const {
	return 100;
}

//Calculates the exam contribution
double Exam::contribution(double score) const {

	validateScore(score);
	return weight * score / 100;
}

//Checks if the student passed the exam
bool Exam::isPassing(double score) const {
	validateScore(score);
	return score >= minScore;
}
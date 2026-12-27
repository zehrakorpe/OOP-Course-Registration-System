// Name: Berke Demirbas
// Date: 26.12.2026
// File: Assessment.cpp

#include "Assessment.h"
#include <stdexcept>

//Sets the name and weight of the assessment
Assessment::Assessment(string name, double weight) {
	if (weight <= 0) {
		throw invalid_argument("Weight must be greater than 0");
	}
	this->name = name;
	this->weight = weight;
}

//Virtual Destructor
Assessment::~Assessment() {
}

//Returns the assessment name
string Assessment::getName() const {
	return name;
}

//Returns the assessment weight
double Assessment::getWeight() const {
	return weight;
}

//Checks if the score is valid
void Assessment::validateScore(double score) const {
	if (score < 0 || score > getMaxScore()) {
		throw out_of_range("Invalid score.");
	}
}

//All assessments pass by default
bool Assessment::isPassing(double score) const {
	return true;
}

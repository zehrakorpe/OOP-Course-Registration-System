// Name: Berke Demirbas
// Date: 26.12.2026
// File: Assessment.h

#ifndef ASSESSMENT_H
#define ASSESSMENT_H

#include <string>
using namespace std;

class Assessment {
protected:
	string name;
	double weight;
	
public:
	//Constructor
	Assessment(string name, double weight);

	//Destructor
	virtual ~Assessment();

    //Returns the assessment name
    string getName() const;

	//Returns the assessment weight
    double getWeight() const;

	//Returns the maximum score
	virtual double getMaxScore() const = 0;

	//Checks if the entered score is valid
	void validateScore(double score) const;

	//Calculates the contribution to the final grade
	virtual double contribution(double score) const = 0;

	//Checks if the student passed the assessment
	virtual bool isPassing(double score) const;

};


#endif // !ASSESSMENT_H


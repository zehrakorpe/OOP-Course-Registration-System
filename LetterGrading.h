// Author: Zehra Korpe
// Date: 23.12.2026
// Standard AA-FF letter grading policy

#ifndef LETTERGRADING_H
#define LETTERGRADING_H

#include "GradingPolicy.h"

class LetterGrading : public GradingPolicy {
public:
    // converts average to a letter grade between AA and FF
    std::string letterFor(double average, bool passed) const override;

    // returns the display name of the policy
    std::string getName() const override;
};

#endif


// Author: Zehra Korpe
// Date: 23.12.2026
// Abstract base class for grading policies

#ifndef GRADINGPOLICY_H
#define GRADINGPOLICY_H

#include <string>

class GradingPolicy {
public:
    // virtual destructor for proper cleanup of derived classes
    virtual ~GradingPolicy() = default;

    // returns the letter grade based on average and pass status
    virtual std::string letterFor(double average, bool passed) const = 0;

    // returns the display name of the grading policy
    virtual std::string getName() const = 0;
};

#endif

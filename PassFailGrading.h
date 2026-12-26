// Author: Zehra Korpe
// Date: 23.12.2026
// Pass/Fail (YT/YZ) grading policy

#ifndef PASSFAILGRADING_H
#define PASSFAILGRADING_H

#include "GradingPolicy.h"

class PassFailGrading : public GradingPolicy {
public:
    // returns YT or YZ based on average and pass status
    std::string letterFor(double average, bool passed) const override;

    // returns the display name of the policy
    std::string getName() const override;
};

#endif

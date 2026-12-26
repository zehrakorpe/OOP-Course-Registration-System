
// Author: Zehra Korpe
// Date: 23.12.2026
// PassFailGrading class function implementations

#include "PassFailGrading.h"
#include <cmath>

std::string PassFailGrading::letterFor(double average, bool passed) const {
    // round to 2 decimal places before checking
    double rounded = std::round(average * 100.0) / 100.0;

    // return YT if minimum requirement is met and average is at least 60
    if (passed && rounded >= 60.0) {
        return "YT";
    }
    return "YZ";
}

std::string PassFailGrading::getName() const {
    return "Pass/Fail (YT/YZ)";
}

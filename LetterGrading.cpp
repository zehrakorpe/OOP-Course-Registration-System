// Author: Zehra Korpe
// Date: 23.12.2026
// LetterGrading class function implementations

#include "LetterGrading.h"
#include <cmath>

std::string LetterGrading::letterFor(double average, bool passed) const {
    // return FF regardless of average if minimum requirement is not met
    if (!passed) {
        return "FF";
    }

    // round to 2 decimal places before determining letter grade
    double rounded = std::round(average * 100.0) / 100.0;

    if (rounded >= 90.0) return "AA";
    if (rounded >= 85.0) return "BA";
    if (rounded >= 80.0) return "BB";
    if (rounded >= 75.0) return "CB";
    if (rounded >= 70.0) return "CC";
    if (rounded >= 65.0) return "DC";
    if (rounded >= 60.0) return "DD";
    if (rounded >= 50.0) return "FD";
    return "FF";
}

std::string LetterGrading::getName() const {
    return "Letter Grade (AA-FF)";
}

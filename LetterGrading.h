// Yazar: Zehra Korpe
// Tarih: 23.12.2026
// AA-FF arasi standart harf notu politikasi

#ifndef LETTERGRADING_H
#define LETTERGRADING_H

#include "GradingPolicy.h"

class LetterGrading : public GradingPolicy {
public:
    // ortalamayi AA-FF arasi harf notuna cevirir
    std::string letterFor(double average, bool passed) const override;

    // politikanin adini dondurur
    std::string getName() const override;
};

#endif

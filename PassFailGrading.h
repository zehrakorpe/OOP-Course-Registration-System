// Yazar: Zehra Korpe
// Tarih: 23.12.2026
// YT/YZ (Gecti/Kaldi) notlandirma politikasi

#ifndef PASSFAILGRADING_H
#define PASSFAILGRADING_H

#include "GradingPolicy.h"

class PassFailGrading : public GradingPolicy {
public:
    // ortalamayi YT veya YZ olarak dondurur
    std::string letterFor(double average, bool passed) const override;

    // politikanin adini dondurur
    std::string getName() const override;
};

#endif

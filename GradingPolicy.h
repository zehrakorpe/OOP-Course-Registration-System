// Yazar: Zehra Korpe
// Tarih: 23.12.2026
// Notlandirma politikalari icin temel (abstract) sinif

#ifndef GRADINGPOLICY_H
#define GRADINGPOLICY_H

#include <string>

class GradingPolicy {
public:
    // alt siniflar duzgun silinsin diye virtual
    virtual ~GradingPolicy() = default;

    // ortalamaya ve baraja gore harf notunu dondurur
    virtual std::string letterFor(double average, bool passed) const = 0;

    // politikanin adini ekranda gostermek icin
    virtual std::string getName() const = 0;
};

#endif

// Yazar: Zehra Korpe
// Tarih: 23.12.2026
// PassFailGrading sinifi fonksiyonlari

#include "PassFailGrading.h"
#include <cmath>

std::string PassFailGrading::letterFor(double average, bool passed) const {
    // 2 ondaliga yuvarlayip kontrol ediyoruz
    double rounded = std::round(average * 100.0) / 100.0;

    // baraj gecildiyse ve ortalama en az 60 ise YT
    if (passed && rounded >= 60.0) {
        return "YT";
    }
    return "YZ";
}

std::string PassFailGrading::getName() const {
    return "Gecti/Kaldi (YT/YZ)";
}

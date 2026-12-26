// Yazar: Zehra Korpe
// Tarih: 25.12.2026
// GradingPolicy alt siniflari ve Menu sinifi icin test programi

#include <iostream>
#include "GradingPolicy.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "Menu.h"

using namespace std;

int main() {
    LetterGrading lg;
    PassFailGrading pf;

    // polymorphism kontrolu icin base class pointer'lari
    GradingPolicy* p1 = &lg;
    GradingPolicy* p2 = &pf;

    cout << "=== " << p1->getName() << " Testleri ===" << endl;
    cout << "92.00 (passed=true)  -> " << p1->letterFor(92.00, true)  << " (beklenen: AA)" << endl;
    cout << "89.995 (passed=true) -> " << p1->letterFor(89.995, true) << " (beklenen: AA)" << endl;
    cout << "89.994 (passed=true) -> " << p1->letterFor(89.994, true) << " (beklenen: BA)" << endl;
    cout << "67.00 (passed=true)  -> " << p1->letterFor(67.00, true)  << " (beklenen: DC)" << endl;
    cout << "60.00 (passed=true)  -> " << p1->letterFor(60.00, true)  << " (beklenen: DD)" << endl;
    cout << "59.99 (passed=true)  -> " << p1->letterFor(59.99, true)  << " (beklenen: FD)" << endl;
    cout << "45.00 (passed=true)  -> " << p1->letterFor(45.00, true)  << " (beklenen: FF)" << endl;
    // baraj gecilemezse ortalama yuksek olsa bile FF olmali
    cout << "85.00 (passed=false) -> " << p1->letterFor(85.00, false) << " (beklenen: FF)" << endl;

    cout << "\n=== " << p2->getName() << " Testleri ===" << endl;
    cout << "60.00 (passed=true)  -> " << p2->letterFor(60.00, true)  << " (beklenen: YT)" << endl;
    cout << "59.99 (passed=true)  -> " << p2->letterFor(59.99, true)  << " (beklenen: YZ)" << endl;
    cout << "80.00 (passed=false) -> " << p2->letterFor(80.00, false) << " (beklenen: YZ)" << endl;

    cout << "\n=== Menu Testi ===" << endl;
    Menu testMenu("Test Menusu");
    testMenu.addOption("Birinci secenek");
    testMenu.addOption("Ikinci secenek");
    testMenu.addOption("Cikis");

    testMenu.display();
    int secim = testMenu.getChoice();
    cout << "Secilen deger: " << secim << endl;

    return 0;
}

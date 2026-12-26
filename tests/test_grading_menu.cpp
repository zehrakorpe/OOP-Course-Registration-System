// Author: Zehra Korpe
// Date: 25.12.2026
// Test program for GradingPolicy subclasses and Menu class

#include <iostream>
#include "GradingPolicy.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "Menu.h"

using namespace std;

int main() {
    LetterGrading lg;
    PassFailGrading pf;

    // base class pointers to test polymorphism
    GradingPolicy* p1 = &lg;
    GradingPolicy* p2 = &pf;

    cout << "=== " << p1->getName() << " Tests ===" << endl;
    cout << "92.00 (passed=true)  -> " << p1->letterFor(92.00, true)  << " (expected: AA)" << endl;
    cout << "89.995 (passed=true) -> " << p1->letterFor(89.995, true) << " (expected: AA)" << endl;
    cout << "89.994 (passed=true) -> " << p1->letterFor(89.994, true) << " (expected: BA)" << endl;
    cout << "67.00 (passed=true)  -> " << p1->letterFor(67.00, true)  << " (expected: DC)" << endl;
    cout << "60.00 (passed=true)  -> " << p1->letterFor(60.00, true)  << " (expected: DD)" << endl;
    cout << "59.99 (passed=true)  -> " << p1->letterFor(59.99, true)  << " (expected: FD)" << endl;
    cout << "45.00 (passed=true)  -> " << p1->letterFor(45.00, true)  << " (expected: FF)" << endl;
    // must be FF if minimum requirement is not met even with a high average
    cout << "85.00 (passed=false) -> " << p1->letterFor(85.00, false) << " (expected: FF)" << endl;

    cout << "\n=== " << p2->getName() << " Tests ===" << endl;
    cout << "60.00 (passed=true)  -> " << p2->letterFor(60.00, true)  << " (expected: YT)" << endl;
    cout << "59.99 (passed=true)  -> " << p2->letterFor(59.99, true)  << " (expected: YZ)" << endl;
    cout << "80.00 (passed=false) -> " << p2->letterFor(80.00, false) << " (expected: YZ)" << endl;

    cout << "\n=== Menu Test ===" << endl;
    Menu testMenu("Test Menu");
    testMenu.addOption("First option");
    testMenu.addOption("Second option");
    testMenu.addOption("Exit");

    testMenu.display();
    int choice = testMenu.getChoice();
    cout << "Selected value: " << choice << endl;

    return 0;
}

/**
  Kevser Nar
  17.12.2026
  Kodlarin dogru calismasi durumunu kontrol edecek testler
*/

#include <iostream>
#include <stdexcept>
#include "User.h"
#include "Student.h"
#include "Instructor.h"
#include "Department.h"

int main() {
    std::cout << "=== User / Student / Instructor / Department Unit Tests ===\n\n";

    // Test 1: Dogru bilgiler ve araliktaki kredi siniri ile uygun nesnenin olustugu ve sonrasinda getRole
    //  getMaxCredits ve printProperties metohodlarinin sorunsuz calisip dogru degerleri dondurdugu uzerine
    std::cout << "[Test 1] Valid Student Creation:\n";
    try {
        Student s1(101, "Kevser Nar", "kevser", "1234", 20);
        std::cout << "Role: " << s1.getRole() << "\n";
        std::cout << "Max Credits: " << s1.getMaxCredits() << "\n";
        s1.printProperties();
        std::cout << "PASS\n\n";
    } catch (const std::exception& e) {
        std::cout << "FAIL: " << e.what() << "\n\n";
    }

    // Test 2: Gecersiz kredi degerinde olusturulmaya calisilan ogrenci durumunda
    // programin cokup cokmedigi uzerine
    std::cout << "[Test 2] Invalid Student Max Credits (0):\n";
    try {
        Student sBad(102, "Test Student", "test", "pass", 0);
        std::cout << "FAIL: Exception was not thrown!\n\n";
    } catch (const std::invalid_argument& e) {
        std::cout << "Caught expected exception: " << e.what() << "\n";
        std::cout << "PASS\n\n";
    }

    // Test 3: Dogru bilgilerle olusturulan nesnenin rolu tam adi ve ozelliklerinin
    // beklendigi uzere ekrana yazdirilip yazdirlmadigi uzerine
    std::cout << "[Test 3] Valid Instructor Creation:\n";
    try {
        Instructor i1(201, "Ahmet Yilmaz", "ahmet", "5678", "Dr.");
        std::cout << "Role: " << i1.getRole() << "\n";
        std::cout << "Full Name: " << i1.getFullName() << "\n";
        i1.printProperties();
        std::cout << "PASS\n\n";
    } catch (const std::exception& e) {
        std::cout << "FAIL: " << e.what() << "\n\n";
    }

    // Test 4: Department sinifinin login methoduna sistemde olmayan yanlis bir kullanici adý ve sifre gonderidiginde
    // fonksiyonun runtime_error firlatip firlatmamasi ve bunun catch ile duzgun yakalanip yakalanmamsi uzerine
    std::cout << "[Test 4] Department Login with Invalid Credentials:\n";
    try {
        Department dept("Computer Engineering");
        dept.login("wronguser", "wrongpass");
        std::cout << "FAIL: Exception was not thrown!\n\n";
    } catch (const std::runtime_error& e) {
        std::cout << "Caught expected exception: " << e.what() << "\n";
        std::cout << "PASS\n\n";
    }

    // Test 5: Department sinifinda findCourse methodu ile sistemde kayitli olmayan bir ders IDsi aratildiginda
    // ve dogal olarak bulunamadiginda beklenen runtime_error hatasinin firlatilip firlatilmadigi uzerine
    std::cout << "[Test 5] Department Find Non-Existent Course:\n";
    try {
        Department dept("Computer Engineering");
        dept.findCourse(999);
        std::cout << "FAIL: Exception was not thrown!\n\n";
    } catch (const std::runtime_error& e) {
        std::cout << "Caught expected exception: " << e.what() << "\n";
        std::cout << "PASS\n\n";
    }

    std::cout << "=== All unit tests completed ===\n";
    return 0;
}

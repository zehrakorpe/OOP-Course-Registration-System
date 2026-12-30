// Author: Zehra Korpe
// Date: 23.12.2026
// Menu class function implementations

//Administration System: Dilara Sunal

#include "Menu.h"
#include "Department.h"
#include "Student.h"
#include "Instructor.h"
#include "Course.h"
#include <iostream>

using namespace std;

Menu::Menu(const string& menuTitle) {
    title = menuTitle;
}

void Menu::addOption(const string& option) {
    options.push_back(option);
}

void Menu::display() const {
    cout << "\n--- " << title << " ---" << endl;
    for (size_t i = 0; i < options.size(); i++) {
        cout << i + 1 << ". " << options[i] << endl;
    }
}

int Menu::getChoice() const {
    // avoid infinite loop if there are no options
    if (options.empty()) {
        return -1;
    }

    int choice;
    while (true) {
        cout << "Your choice: ";
        cin >> choice;

        // clear invalid input if non-numeric value is entered
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Please enter a valid number!" << endl;
            continue;
        }

        if (choice >= 1 && choice <= static_cast<int>(options.size())) {
            return choice;
        }

        cout << "Invalid choice! Please try again." << endl;
    }
}

bool Menu::administration(Department& dept) {

    const string adminUsername="admin";
    const string adminPassword="admin";

    string username, password;

    cout << "\nAdmin username: ";
    cin >> username;
    cout << "Admin password: ";
    cin >> password;

    if(username!=adminUsername | password!=adminPassword) {
        cout << "Invalid username or password!" << endl;
        return true;
    }

    int choice;

    cout << "\n---ADMINISTRATION MENU---" << endl;
    cout << "1. Add a new student" << endl;
    cout << "2. Add a new instructor" << endl;
    cout << "3. Add a new course" << endl;
    cout << "4. Back to the main menu" << endl;
    cout << "5. Exit" << endl;
    cout << "\nYour choice: ";
    cin >> choice;
    cout << endl;

    try {
        switch (choice) {
            case 1:
                {
                string name, username, password;
                int id;

                cout << "Please enter student name surname: ";
                cin >> ws;
                getline(cin, name);
                cout << "Please enter student ID: ";
                cin >> id;
                cout << "Please enter student username: ";
                cin >> username;
                cout << "Please enter student password: ";
                cin >> password;

                if(id <= 0)
                    throw invalid_argument("Student ID must be positive!");

                if(dept.userExists(id))
                    throw invalid_argument("This user ID already exists!");

                if(username.empty() ||password.empty() || name.empty())
                    throw invalid_argument("Fields cannot be empty!");

                Student* s=new Student(id, name, username, password, 30);
                dept.addUser(s);

                cout << "\nStudent added successfully!\n" << endl;
                break;
                }


            case 2:
                {
                string name, title, username, password;
                int id;

                cout << "\nPlease enter instructor name surname: ";
                cin >> ws;
                getline(cin, name);
                cout << "Please enter instructor title: ";
                getline(cin, title);
                cout << "Please enter instructor ID:";
                cin >> id;
                cout << "Please enter instructor username: ";
                cin >> username;
                cout << "Please enter instructor password:";
                cin >> password;

                if(id <= 0)
                    throw invalid_argument("Instructor ID must be positive!");

                if(dept.userExists(id))
                    throw invalid_argument("This user ID already exists!");

                if(username.empty() ||password.empty() || name.empty() || title.empty())
                    throw invalid_argument("Fields cannot be empty!");

                Instructor* ins=new Instructor(id, name, username, password, title);
                dept.addUser(ins);

                cout << "\nInstructor added successfully!\n" << endl;
                break;
                }


            case 3:
                {
                string name;
                int id, credits, capacity, instructorID;

                cout << "\nPlease enter course name: ";
                cin >> ws;
                getline(cin, name);
                cout << "Please enter course ID: ";
                cin >> id;
                cout << "Please enter course credits:";
                cin >> credits;
                cout << "Please enter course capacity: ";
                cin >> capacity;
                cout << "Please enter course instructorID:";
                cin >> instructorID;

                if(id <= 0)
                    throw invalid_argument("Course ID must be positive!");

                if(dept.courseExists(id))
                    throw invalid_argument("This course ID already exists!");

                if(credits <= 0)
                    throw invalid_argument("Credits must be positive!");

                if(capacity <= 0)
                    throw invalid_argument("Capacity must be positive!");


                Instructor* ins=dept.findInstructor(instructorID);

                Course* c=new Course(id, name, credits, capacity, ins);
                dept.addCourse(c);

                cout << "\nCourse added successfully!\n" << endl;
                }
                break;

            case 4:
                cout << "\nReturning to main menu..." << endl;
                return true;

            case 5:
                cout << "\nExiting the program..." << endl;
                return false;

            default:
                cout << "Invalid choice!" << endl;
                return true;
            }
        }
        catch(const std::exception& e) {
            cout << "Error: " << e.what() <<endl;

    }

    return true;
}

        cout << "Invalid choice! Please try again." << endl;
    }
}

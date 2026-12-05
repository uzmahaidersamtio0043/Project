#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Student {
    int rollNo;
    string name;
    float marks[3];
    float total;
    float percentage;
    char grade;
};

Student students[100];
int count = 0;

// Calculate student result
void calculateResult(Student *ptr) {
    ptr->total = 0;

    for (int i = 0; i < 3; i++) {
        ptr->total += ptr->marks[i];
    }

    ptr->percentage = (ptr->total / 300) * 100;

    if (ptr->percentage >= 80)
        ptr->grade = 'A';
    else if (ptr->percentage >= 70)
        ptr->grade = 'B';
    else if (ptr->percentage >= 60)
        ptr->grade = 'C';
    else if (ptr->percentage >= 50)
        ptr->grade = 'D';
    else
        ptr->grade = 'F';
}

// Add student
void addStudent() {
    if (count >= 100) {
        cout << "Student limit reached!\n";
        return;
    }

    Student *ptr = &students[count];

    cout << "Enter Roll Number: ";
    cin >> ptr->rollNo;

    cout << "Enter Student Name: ";
    cin >> ptr->name;

    for (int i = 0; i < 3; i++) {
        cout << "Enter Marks of Subject "
             << i + 1 << ": ";
        cin >> ptr->marks[i];

        if (ptr->marks[i] < 0 ||
            ptr->marks[i] > 100) {
            cout << "Invalid Marks!\n";
            return;
        }
    }

    calculateResult(ptr);

    ofstream file("student_results.txt", ios::app);

    file << ptr->rollNo << " "
         << ptr->name << " "
         << ptr->total << " "
         << ptr->percentage << " "
         << ptr->grade << endl;

    file.close();

    count++;

    cout << "Student Record Added!\n";
}

// Recursive display
void displayStudents(int i) {
    if (i == count)
        return;

    cout << "\nRoll Number: "
         << students[i].rollNo;

    cout << "\nName: "
         << students[i].name;

    cout << "\nTotal: "
         << students[i].total;

    cout << "\nPercentage: "
         << students[i].percentage << "%";

    cout << "\nGrade: "
         << students[i].grade << endl;

    displayStudents(i + 1);
}

// Search student
void searchStudent() {
    int roll;

    cout << "Enter Roll Number: ";
    cin >> roll;

    Student *ptr = students;

    for (int i = 0; i < count; i++) {
        if ((ptr + i)->rollNo == roll) {
            cout << "Student Found!\n";
            cout << "Name: " << (ptr + i)->name;
            cout << "\nGrade: " << (ptr + i)->grade;
            cout << "\nPercentage: "
                 << (ptr + i)->percentage << "%\n";
            return;
        }
    }

    cout << "Student Not Found!\n";
}

int main() {
    int choice;

    do {
        cout << "\n===== STUDENT PERFORMANCE SYSTEM =====\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student\n";
        cout << "4. Exit\n";

        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudents(0);
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                cout << "Program Closed!\n";
                break;

            default:
                cout << "Invalid Choice!\n";
        }

    } while (choice != 4);

    return 0;
}

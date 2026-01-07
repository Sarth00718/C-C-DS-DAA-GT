#include <iostream>
#include <string>

using namespace std;

struct Student {
    int roll;
    string name;
    int mark;
    char grade;
};

int main() {
    int n;

    cout << "Enter the number of students: ";
    cin >> n;

    Student students[n];

    for (int i = 0; i < n; i++) {
        cout << "Enter the roll number of student " << i + 1 << ": ";
        cin >> students[i].roll;
        cout << "Enter the name of student " << i + 1 << ": ";
        cin.ignore();
        getline(cin, students[i].name);
        cout << "Enter the mark of student " << i + 1 << ": ";
        cin >> students[i].mark;

        if (students[i].mark > 90)
            students[i].grade = 'A';
        else if (students[i].mark > 80)
            students[i].grade = 'B';
        else if (students[i].mark >= 70)
            students[i].grade = 'C';
        else if (students[i].mark >= 60)
            students[i].grade = 'D';
        else if (students[i].mark >= 50)
            students[i].grade = 'E';
        else
            students[i].grade = 'F';
    }

    cout << "\n\nStudent Details:\n";
    cout << "Roll\tName\t\tMark\tGrade\n";
    for (int i = 0; i < n; i++) {
        cout << students[i].roll << "\t" << students[i].name << "\t\t" << students[i].mark << "\t" << students[i].grade << endl;
    }

    string s_name;
    cout << "\nEnter the name of the student to search: ";
    cin.ignore(); 
    getline(cin, s_name);

    bool flag = false;
    for (int i = 0; i < n; i++) {
        if (students[i].name == s_name) {
            cout << "\nStudent Found:\n";
            cout << "\tName\t\tMark\t\n";
            cout << "\t" << students[i].name << "\t\t" << students[i].mark << endl;
            flag = true;
            break;
        }
    }

    if (false) {
        cout << "\nStudent not found.\n";
    }
    return 0;
}
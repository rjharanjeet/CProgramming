#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

class Student {
    int rollNo;
    string name;
    string course;
    int age;

public:
    void input() 
    {
        cout << "Enter Roll No: ";
        cin >> rollNo;
        cin.ignore();
        cout << "Enter Name: ";
        getline(cin, name);
        cout << "Enter Course: ";
        getline(cin, course);
        cout << "Enter Age: ";
        cin >> age;
    }

    void display() const 
    {
        cout << left << setw(10) << rollNo
             << setw(20) << name
             << setw(15) << course
             << setw(5) << age << endl;
    }

    int getRollNo() const { return rollNo; }

    // Save student to file
    void save(ofstream &out) const {
        out << rollNo << "|" << name << "|" << course << "|" << age << "\n";
    }

    // Load student from file line
    bool load(const string &line) {
        size_t p1 = line.find("|");
        size_t p2 = line.find("|", p1 + 1);
        size_t p3 = line.find("|", p2 + 1);
        if (p1 == string::npos || p2 == string::npos || p3 == string::npos) return false;

        rollNo = stoi(line.substr(0, p1));
        name = line.substr(p1 + 1, p2 - p1 - 1);
        course = line.substr(p2 + 1, p3 - p2 - 1);
        age = stoi(line.substr(p3 + 1));
        return true;
    }
};

// Add student
void addStudent() {
    Student s;
    s.input();
    ofstream out("students.txt", ios::app);
    s.save(out);
    out.close();
    cout << "Student added successfully!\n";
}

// Display all students
void displayStudents() {
    ifstream in("students.txt");
    string line;
    cout << left << setw(10) << "RollNo" << setw(20) << "Name"
         << setw(15) << "Course" << setw(5) << "Age" << endl;
    cout << "-----------------------------------------------------------\n";
    while (getline(in, line)) {
        Student s;
        if (s.load(line)) s.display();
    }
    in.close();
}

// Search student
void searchStudent() {
    int roll;
    cout << "Enter Roll No to search: ";
    cin >> roll;
    ifstream in("students.txt");
    string line;
    bool found = false;
    while (getline(in, line)) {
        Student s;
        if (s.load(line) && s.getRollNo() == roll) {
            cout << "Student found:\n";
            s.display();
            found = true;
        }
    }
    if (!found) cout << "Student not found.\n";
    in.close();
}

// Update student
void updateStudent() {
    int roll;
    cout << "Enter Roll No to update: ";
    cin >> roll;
    ifstream in("students.txt");
    ofstream temp("temp.txt");
    string line;
    bool updated = false;

    while (getline(in, line)) {
        Student s;
        if (s.load(line)) {
            if (s.getRollNo() == roll) {
                cout << "Enter new details:\n";
                s.input();
                s.save(temp);
                updated = true;
            } else {
                s.save(temp);
            }
        }
    }
    in.close();
    temp.close();
    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (updated) cout << "Student updated successfully!\n";
    else cout << "Student not found.\n";
}

// Delete student
void deleteStudent() 
{
    int roll;
    cout << "Enter Roll No to delete: ";
    cin >> roll;
    ifstream in("students.txt");
    ofstream temp("temp.txt");
    string line;
    bool deleted = false;

    while (getline(in, line)) 
    {
        Student s;
        if (s.load(line)) 
        {
            if (s.getRollNo() == roll) 
            {
                deleted = true;
                continue; // skip writing this student
            }
            s.save(temp);
        }
    }
    in.close();
    temp.close();
    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (deleted) cout << "Student deleted successfully!\n";
    else cout << "Student not found.\n";
}

int main() 
{
    int choice;
    do 
    {
        cout << "\n--- Student Management System ---\n";
        cout << "1. Add Student\n2. Display Students\n3. Search Student\n";
        cout << "4. Update Student\n5. Delete Student\n6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) 
        {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 6);

    return 0;
}

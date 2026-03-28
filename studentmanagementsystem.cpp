#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits> // for numeric_limits
using namespace std;

// Student class
class Student {
public:
    int id;
    string name;
    float marks;

    void input() {
        while (true) {
            cout << "Enter Student ID: ";
            cin >> id;
            if(cin.fail()){
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input! Enter a number.\n";
                continue;
            }
            break;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear newline

        cout << "Enter Student Name: ";
        getline(cin, name);

        while (true) {
            cout << "Enter Marks: ";
            cin >> marks;
            if(cin.fail() || marks < 0){
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input! Enter a positive number.\n";
                continue;
            }
            break;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    void display() {
        cout << setw(5) << id
             << setw(20) << name
             << setw(8) << marks << endl;
    }
};

// File name
string filename = "students.txt";

// Function prototypes
void addStudent();
void displayAll();
void searchStudent();
void deleteStudent();
void updateStudent();

int main() {
    int choice;
    do {
        cout << "\n--- Student Management System ---\n";
        cout << "1. Add Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Search Student by ID\n";
        cout << "4. Update Student by ID\n";
        cout << "5. Delete Student by ID\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";

        cin >> choice;
        if(cin.fail()){
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = -1; // invalid choice
        }

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayAll(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 0: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice! Try again.\n";
        }

    } while(choice != 0);

    return 0;
}

// Add student
void addStudent() {
    ofstream fout(filename, ios::app);
    Student s;
    s.input();
    fout << s.id << "," << s.name << "," << s.marks << endl;
    fout.close();
    cout << "Student added successfully!\n";
}

// Display all students
void displayAll() {
    ifstream fin(filename);
    string line;
    cout << setw(5) << "ID" << setw(20) << "Name" << setw(8) << "Marks" << endl;
    cout << "--------------------------------------\n";

    while (getline(fin, line)) {
        size_t pos1 = line.find(',');
        size_t pos2 = line.rfind(',');
        if(pos1 == string::npos || pos2 == string::npos) continue;

        int id = stoi(line.substr(0, pos1));
        string name = line.substr(pos1 + 1, pos2 - pos1 - 1);
        float marks = stof(line.substr(pos2 + 1));
        cout << setw(5) << id << setw(20) << name << setw(8) << marks << endl;
    }
    fin.close();
}

// Search student by ID
void searchStudent() {
    int searchId;
    cout << "Enter Student ID to search: ";
    cin >> searchId;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    ifstream fin(filename);
    string line;
    bool found = false;

    while (getline(fin, line)) {
        size_t pos1 = line.find(',');
        size_t pos2 = line.rfind(',');
        int id = stoi(line.substr(0, pos1));
        string name = line.substr(pos1 + 1, pos2 - pos1 - 1);
        float marks = stof(line.substr(pos2 + 1));

        if (id == searchId) {
            cout << "\nStudent Found:\n";
            cout << "ID: " << id << "\nName: " << name << "\nMarks: " << marks << endl;
            found = true;
            break;
        }
    }
    if (!found)
        cout << "Student with ID " << searchId << " not found.\n";

    fin.close();
}

// Delete student by ID
void deleteStudent() {
    int delId;
    cout << "Enter Student ID to delete: ";
    cin >> delId;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    ifstream fin(filename);
    ofstream fout("temp.txt");
    string line;
    bool found = false;

    while (getline(fin, line)) {
        size_t pos1 = line.find(',');
        int id = stoi(line.substr(0, pos1));
        if (id != delId) {
            fout << line << endl;
        } else {
            found = true;
        }
    }

    fin.close();
    fout.close();
    remove(filename.c_str());
    rename("temp.txt", filename.c_str());

    if (found)
        cout << "Student deleted successfully!\n";
    else
        cout << "Student ID not found.\n";
}

// Update student by ID
void updateStudent() {
    int updId;
    cout << "Enter Student ID to update: ";
    cin >> updId;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    ifstream fin(filename);
    ofstream fout("temp.txt");
    string line;
    bool found = false;

    while (getline(fin, line)) {
        size_t pos1 = line.find(',');
        int id = stoi(line.substr(0, pos1));
        if (id == updId) {
            cout << "Enter new details:\n";
            Student s;
            s.input();
            fout << s.id << "," << s.name << "," << s.marks << endl;
            found = true;
        } else {
            fout << line << endl;
        }
    }

    fin.close();
    fout.close();
    remove(filename.c_str());
    rename("temp.txt", filename.c_str());

    if (found)
        cout << "Student updated successfully!\n";
    else
        cout << "Student ID not found.\n";
}

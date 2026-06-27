#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>

using namespace std;

class Student
{
public:
    int roll;
    char name[50];
    int age;
    char course[50];

    void input()
    {
        cout << "Enter Roll Number: ";
        cin >> roll;
        cin.ignore();

        cout << "Enter Name: ";
        cin.getline(name, 50);

        cout << "Enter Age: ";
        cin >> age;
        cin.ignore();

        cout << "Enter Course: ";
        cin.getline(course, 50);
    }

    void display()
    {
        cout << left << setw(10) << roll
             << setw(25) << name
             << setw(10) << age
             << setw(20) << course << endl;
    }
};

void addStudent()
{
    Student s;
    ofstream file("students.dat", ios::binary | ios::app);

    s.input();

    file.write((char*)&s, sizeof(s));

    file.close();

    cout << "\nStudent Added Successfully.\n";
}

void displayStudents()
{
    Student s;
    ifstream file("students.dat", ios::binary);

    if (!file)
    {
        cout << "No Records Found.\n";
        return;
    }

    cout << "\n--------------------------------------------------------------\n";
    cout << left << setw(10) << "Roll"
         << setw(25) << "Name"
         << setw(10) << "Age"
         << setw(20) << "Course" << endl;
    cout << "--------------------------------------------------------------\n";

    while (file.read((char*)&s, sizeof(s)))
    {
        s.display();
    }

    file.close();
}

void searchStudent()
{
    Student s;
    int roll;
    bool found = false;

    cout << "Enter Roll Number: ";
    cin >> roll;

    ifstream file("students.dat", ios::binary);

    while (file.read((char*)&s, sizeof(s)))
    {
        if (s.roll == roll)
        {
            cout << "\nStudent Found\n";
            cout << "Roll Number : " << s.roll << endl;
            cout << "Name        : " << s.name << endl;
            cout << "Age         : " << s.age << endl;
            cout << "Course      : " << s.course << endl;
            found = true;
            break;
        }
    }

    if (!found)
        cout << "Student Not Found.\n";

    file.close();
}

void updateStudent()
{
    Student s;
    int roll;
    bool found = false;

    cout << "Enter Roll Number to Update: ";
    cin >> roll;

    fstream file("students.dat", ios::binary | ios::in | ios::out);

    while (file.read((char*)&s, sizeof(s)))
    {
        if (s.roll == roll)
        {
            cout << "\nEnter New Details\n";
            s.input();

            file.seekp(-sizeof(s), ios::cur);
            file.write((char*)&s, sizeof(s));

            found = true;
            cout << "Record Updated Successfully.\n";
            break;
        }
    }

    if (!found)
        cout << "Record Not Found.\n";

    file.close();
}

void deleteStudent()
{
    Student s;
    int roll;
    bool found = false;

    cout << "Enter Roll Number to Delete: ";
    cin >> roll;

    ifstream file("students.dat", ios::binary);
    ofstream temp("temp.dat", ios::binary);

    while (file.read((char*)&s, sizeof(s)))
    {
        if (s.roll == roll)
        {
            found = true;
            continue;
        }

        temp.write((char*)&s, sizeof(s));
    }

    file.close();
    temp.close();

    remove("students.dat");
    rename("temp.dat", "students.dat");

    if (found)
        cout << "Record Deleted Successfully.\n";
    else
        cout << "Record Not Found.\n";
}

int main()
{
    int choice;

    do
    {
        cout << "\n=====================================\n";
        cout << " STUDENT MANAGEMENT SYSTEM\n";
        cout << "=====================================\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            addStudent();
            break;

        case 2:
            displayStudents();
            break;

        case 3:
            searchStudent();
            break;

        case 4:
            updateStudent();
            break;

        case 5:
            deleteStudent();
            break;

        case 6:
            cout << "Thank You!\n";
            break;

        default:
            cout << "Invalid Choice!\n";
        }

    } while (choice != 6);

    return 0;
}
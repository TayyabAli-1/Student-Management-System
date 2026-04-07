#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <limits>
using namespace std;

class Student
{
public:
    string name;
    int rollno;
    float marks;
    float tmarks;

    // Calculate percentage
    float getPercentage()
    {
        return (marks / tmarks) * 100;
    }

    void input()
    {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Student Name: ";
        getline(cin, name);

        // Roll number validation
        while (true)
        {
            cout << "Enter Roll Number: ";
            cin >> rollno;
            if (cin.fail())
            {
                cout << "Invalid input! Enter numbers only." << endl;
                cin.clear();
                cin.ignore(1000, '\n');
            }
            else
                break;
        }

        // Marks validation
        while (true)
        {
            cout << "Enter Marks: ";
            cin >> marks;

            while (marks < 0)
            {
                cout << "Invalid Marks ... Enter Correct Marks: ";
                cin >> marks;
            }

            if (cin.fail())
            {
                cout << "Invalid input!" << endl;
                cin.clear();
                cin.ignore(1000, '\n');
            }
            else
                break;
        }

        // Total marks validation
        while (true)
        {
            cout << "Enter Total Marks: ";
            cin >> tmarks;

            while (tmarks < marks)
            {
                cout << "Total Marks cannot be less than Marks. Enter again: ";
                cin >> tmarks;
            }

            if (cin.fail())
            {
                cout << "Invalid input!" << endl;
                cin.clear();
                cin.ignore(1000, '\n');
            }
            else
                break;
        }
    }

    void display()
    {
        cout << "Name: " << name << endl;
        cout << "Roll No: " << rollno << endl;
        cout << "Marks: " << marks << endl;
        cout << "Total Marks: " << tmarks << endl;
        cout << "Percentage: " << getPercentage() << "%" << endl;
    }
};

class StudentManager
{
public:
    vector<Student> students;
    vector<Student> backup; // backup for undo

    void backupData()
    {
        backup = students;
    }

    void restoreBackup()
    {
        students = backup;
        cout << "Previous state restored!" << endl;
    }

    void loadFromFile()
    {
        ifstream file("students.txt");
        if (!file)
            return;

        students.clear(); // prevent duplicate loading

        Student s;
        while (getline(file, s.name))
        {
            // Load roll, marks, and total marks
            file >> s.rollno >> s.marks >> s.tmarks;
            file.ignore(numeric_limits<streamsize>::max(), '\n');
            students.push_back(s);
        }

        file.close();
    }

    void saveToFile()
    {
        ofstream file("students.txt");

        for (Student &s : students)
        {
            file << s.name << endl;
            // Save all data including total marks
            file << s.rollno << " " << s.marks << " " << s.tmarks << endl;
        }

        file.close();
    }

    bool isDuplicate(int roll)
    {
        for (Student &s : students)
            if (s.rollno == roll)
                return true;
        return false;
    }

    static bool compare(Student a, Student b)
    {
        return a.marks > b.marks;
    }

    void sortStudents()
    {
        sort(students.begin(), students.end(), compare);
    }

    void addStudent()
    {
        Student s;
        s.input();

        if (isDuplicate(s.rollno))
        {
            cout << "Roll Number already exists!" << endl;
            return;
        }

        backupData();

        char confirm;
        cout << "Confirm adding student? (Y/N): ";
        cin >> confirm;

        if (confirm == 'Y' || confirm == 'y')
        {
            students.push_back(s);
            sortStudents();
            saveToFile();
            cout << "Student Added Successfully!" << endl;
        }
        else
        {
            cout << "Addition cancelled." << endl;
        }
    }

    void displayAll()
    {
        if (students.empty())
        {
            cout << "No students found!" << endl;
            return;
        }

        for (Student &s : students)
        {
            s.display();
            cout << "------------------" << endl;
        }
    }

    void search()
    {
        int roll;
        cout << "Enter Roll Number to search: ";
        cin >> roll;

        for (Student &s : students)
        {
            if (s.rollno == roll)
            {
                cout << "Student Found:" << endl;
                s.display();
                return;
            }
        }

        cout << "Student not found!" << endl;
    }

    void updateStudent()
    {
        int roll;
        cout << "Enter Roll Number to update: ";
        cin >> roll;

        for (int i = 0; i < students.size(); i++)
        {
            if (students[i].rollno == roll)
            {
                cout << "Student Found!" << endl;
                students[i].display();

                backupData();

                bool updating = true;
                while (updating)
                {
                    cout << "\n1. Name\n2. Roll No\n3. Marks\n4. Done\n5. Total Marks\n";
                    int choice;
                    cin >> choice;

                    switch (choice)
                    {
                    case 1:
                        cin.ignore();
                        cout << "Enter new name: ";
                        getline(cin, students[i].name);
                        break;

                    case 2:
                    {
                        int newRoll;
                        cout << "Enter new roll number: ";
                        cin >> newRoll;

                        if (newRoll != roll && isDuplicate(newRoll))
                            cout << "Roll number exists!" << endl;
                        else
                            students[i].rollno = newRoll;
                        break;
                    }

                    case 3:
                        cout << "Enter new marks: ";
                        cin >> students[i].marks;

                        while (students[i].marks < 0)
                        {
                            cout << "Invalid Marks. Enter again: ";
                            cin >> students[i].marks;
                        }
                        break;

                    case 5:
                        cout << "Enter total marks: ";
                        cin >> students[i].tmarks;

                        while (students[i].tmarks < students[i].marks)
                        {
                            cout << "Invalid Total Marks. Enter again: ";
                            cin >> students[i].tmarks;
                        }
                        break;

                    case 4:
                        updating = false;
                        break;

                    default:
                        cout << "Invalid choice!" << endl;
                    }
                }

                char confirm;
                cout << "Confirm changes? (Y/N): ";
                cin >> confirm;

                if (confirm == 'Y' || confirm == 'y')
                {
                    sortStudents();
                    saveToFile();
                    cout << "Updated successfully!" << endl;
                }
                else
                {
                    restoreBackup();
                    cout << "Update cancelled!" << endl;
                }
                return;
            }
        }

        cout << "Student not found!" << endl;
    }

    void deleteStudent()
    {
        int roll;
        cout << "Enter Roll Number to delete: ";
        cin >> roll;

        for (int i = 0; i < students.size(); i++)
        {
            if (students[i].rollno == roll)
            {
                backupData();

                char confirm;
                cout << "Confirm deletion? (Y/N): ";
                cin >> confirm;

                if (confirm == 'Y' || confirm == 'y')
                {
                    students.erase(students.begin() + i);
                    saveToFile();
                    cout << "Deleted successfully!" << endl;
                }
                else
                {
                    cout << "Deletion cancelled!" << endl;
                }
                return;
            }
        }

        cout << "Student not found!" << endl;
    }
};

int main()
{
    StudentManager sm;
    sm.loadFromFile();

    int choice;
    do
    {
        cout << "\n===== MENU =====" << endl;
        cout << "1. Add Student\n2. Display All\n3. Search\n4. Update\n5. Delete\n0. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        if (cin.fail())
        {
            cout << "Invalid input!" << endl;
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        switch (choice)
        {
        case 1: sm.addStudent(); break;
        case 2: sm.displayAll(); break;
        case 3: sm.search(); break;
        case 4: sm.updateStudent(); break;
        case 5: sm.deleteStudent(); break;
        case 0: cout << "Exiting..." << endl; break;
        default: cout << "Invalid choice!" << endl;
        }

    } while (choice != 0);

    return 0;
}

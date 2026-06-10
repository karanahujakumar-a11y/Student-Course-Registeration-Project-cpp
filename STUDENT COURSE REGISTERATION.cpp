#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Student {
    string name;
    int id;
    char gender;
    string courses[3];
    int marks[3];
    float total_average; 
    float gpa;
};

// Cleanly overwrites the files with the current status of active students
void saveToFile(Student s[], int size) {
    ofstream Name("name.txt");
    ofstream Id("id.txt");
    ofstream Gender("gender.txt");
    ofstream Gpa("gpa.txt");
    ofstream Courses("courses.txt");

    for (int i = 0; i < size; i++) {
        if (s[i].id != -1) { 
            Name << s[i].name << endl;
            Id << s[i].id << endl;
            Gender << s[i].gender << endl;
            Gpa << s[i].gpa << endl;
            for (int j = 0; j < 3; j++) {
                Courses << s[i].courses[j] << " " << s[i].marks[j] << endl;
            }
            Courses << "Average: " << s[i].total_average << endl;
        }
    }
}

int main() {
    string name, need;
    int choice, f_id;
    Student s[3];

    // Initialize all student IDs to -1 to flag them as "empty slots"
    for(int i = 0; i < 3; i++) {
        s[i].id = -1;
    }

    cout << "----------------------------------STUDENT COURSE REGISTRATION----------------------------------" << endl;

    // Initial population of the 3 slots
    for (int i = 0; i < 3; i++) {
        cout << "\n--- Entering Data for Student " << i + 1 << " ---" << endl;
        cout << "Enter Student name: ";
        cin >> ws;  // Clear leftover newlines safely
        getline(cin, s[i].name);
        cout << "Enter Student id: ";
        cin >> s[i].id;
        cout << "Enter the Student gender (M/F): ";
        cin >> s[i].gender;
        cout << "Enter the Student gpa: ";
        cin >> s[i].gpa;

        int sum = 0;
        for (int j = 0; j < 3; j++) {
            cout << " Enter course " << j + 1 << " name: ";
            cin >> s[i].courses[j];
            cout << " Enter the marks of " << s[i].courses[j] << " out of 100: ";
            cin >> s[i].marks[j];
            sum += s[i].marks[j];
        }
        s[i].total_average = sum / 3.0; 
    }
    
    saveToFile(s, 3);

    do {
        cout << "\n================================ MENU ================================" << endl;
        cout << " Press 1 to Search Someone through name " << endl;
        cout << " Press 2 to Update information " << endl;
        cout << " Press 3 to Delete information " << endl;
        cout << " Press 4 to INSERT INFORMATION (Fill deleted slots) " << endl;
        cout << " Press 5 to Exit " << endl;
        cout << " ENTER YOUR CHOICE : ";
        cin >> choice;

        if (choice == 1) {
            cout << "\n--- SEARCH BY NAME ---" << endl;
            cout << "ENTER NAME TO SEARCH: ";
            cin >> ws;  
            getline(cin, name);
                
            bool found = false;
            for (int i = 0; i < 3; i++) {
                if (s[i].id != -1 && s[i].name == name) {
                    cout << "\nStudent Found:" << endl;
                    cout << "ID: " << s[i].id << "\tName: " << s[i].name << "\tGender: " << s[i].gender << "\tGPA: " << s[i].gpa << endl;
                    cout << "Overall Courses Average: " << s[i].total_average << " MARKS" << endl;
                    found = true;
                }
            }
            if(!found) cout << "No active student found with that name." << endl;
        }

        if (choice == 2) {
            cout << "\n--- UPDATE INFORMATION ---" << endl;
            cout << "ENTER NAME WHOSE INFORMATION YOU WANT TO CHANGE: ";
            cin >> ws;
            getline(cin, need);

            bool updated = false;
            for (int i = 0; i < 3; i++) {
                if (s[i].id != -1 && s[i].name == need) {
                    cout << "\nEnter updated student name: ";
                    cin >> ws;
                    getline(cin, s[i].name);
                    cout << "Enter updated student id: ";
                    cin >> s[i].id;
                    cout << "Enter updated student gender: ";
                    cin >> s[i].gender;
                    cout << "Enter updated student gpa: ";
                    cin >> s[i].gpa;

                    int sum = 0;
                    for (int j = 0; j < 3; j++) {
                        cout << " Enter new course " << j + 1 << " name: ";
                        cin >> s[i].courses[j];
                        cout << " Enter new marks out of 100: ";
                        cin >> s[i].marks[j];
                        sum += s[i].marks[j];
                    }
                    s[i].total_average = sum / 3.0;
                    saveToFile(s, 3);
                    cout << "\nInformation updated successfully!" << endl;
                    updated = true;
                    break;
                }
            }
            if (!updated) cout << "Student not found or inactive." << endl;
        }

        if (choice == 3) {
            cout << "\n--- DELETE INFORMATION ---" << endl;
            cout << "ENTER THE STUDENT'S ID TO DELETE: ";
            cin >> f_id;

            bool found = false;
            for (int i = 0; i < 3; i++) {
                if (s[i].id == f_id) {
                    s[i].id = -1; 
                    saveToFile(s, 3); 
                    cout << "Student record deleted successfully.\n";
                    found = true;
                    break;
                }
            }
            if (!found) cout << "Student with ID " << f_id << " not found!\n";
        }

        if (choice == 4) {
            cout << "\n--- INSERT INFORMATION ---" << endl;
            bool inserted = false;
            for (int i = 0; i < 3; i++) {
                if (s[i].id == -1) { 
                    cout << "Enter student name: ";
                    cin >> ws;
                    getline(cin, s[i].name);
                    cout << "Enter student id: ";
                    cin >> s[i].id;
                    cout << "Enter student gender: ";
                    cin >> s[i].gender;
                    cout << "Enter student gpa: ";
                    cin >> s[i].gpa;

                    int sum = 0;
                    for (int j = 0; j < 3; j++) {
                        cout << " Enter course name: ";
                        cin >> s[i].courses[j];
                        cout << " Enter marks: ";
                        cin >> s[i].marks[j];
                        sum += s[i].marks[j];
                    }
                    s[i].total_average = sum / 3.0;
                    saveToFile(s, 3);
                    cout << "\nSTUDENT INFORMATION INSERTED SUCCESSFULLY!!" << endl;
                    inserted = true;
                    break;
                }
            }
            if (!inserted) cout << "No space available! (Max 3 students reached)" << endl;
        }

        if (choice == 5) {
            cout << "\nExiting Program. Goodbye!" << endl;
        }

    } while (choice != 5);

    return 0;
}
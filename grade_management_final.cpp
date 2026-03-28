#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cstring>
#include <limits>
using namespace std;

// ─────────────────────────────────────────
//  Student Class
// ─────────────────────────────────────────
class Student {
public:
    char name[30];
    int roll;
    float marks[5];
    float gpa;
    char grade[3];

    Student() {}

    Student(const char n[], int r, float m[]) {
        strncpy(name, n, 29);
        name[29] = '\0';
        roll = r;
        for (int i = 0; i < 5; i++) marks[i] = m[i];
        calculateGPA();
    }

    void calculateGPA() {
        float total = 0;
        for (int i = 0; i < 5; i++) total += marks[i];
        gpa = total / 5.0f;

        if      (gpa >= 90) strcpy(grade, "A+");
        else if (gpa >= 80) strcpy(grade, "A");
        else if (gpa >= 70) strcpy(grade, "B");
        else if (gpa >= 60) strcpy(grade, "C");
        else                strcpy(grade, "F");
    }

    void display() const {
        cout << fixed << setprecision(1);
        cout << "\n┌─────────────────────────────┐";
        cout << "\n  Name    : " << name;
        cout << "\n  Roll No : " << roll;
        cout << "\n  Marks   : ";
        for (int i = 0; i < 5; i++)
            cout << marks[i] << (i < 4 ? ", " : "");
        cout << "\n  GPA     : " << gpa;
        cout << "\n  Grade   : " << grade;
        cout << "\n└─────────────────────────────┘";
    }
};

// ─────────────────────────────────────────
//  File Constants
// ─────────────────────────────────────────
const string MAIN_FILE = "students.dat";
const string TEMP_FILE = "temp.dat";

// ─────────────────────────────────────────
//  Search by Roll
// ─────────────────────────────────────────
int search(int roll) {
    Student s;
    ifstream fin(MAIN_FILE, ios::binary);
    while (fin.read((char*)&s, sizeof(s))) {
        if (s.roll == roll) {
            fin.close();
            return 1;
        }
    }
    fin.close();
    return 0;
}

// ─────────────────────────────────────────
//  Search by Name
// ─────────────────────────────────────────
void searchByName(const char searchName[]) {
    Student s;
    ifstream fin(MAIN_FILE, ios::binary);
    int found = 0;

    while (fin.read((char*)&s, sizeof(s))) {
        if (strcmp(s.name, searchName) == 0) {
            s.display();
            found = 1;
        }
    }
    fin.close();

    if (!found)
        cout << "\n[!] No student found with name: " << searchName << "\n";
}

// ─────────────────────────────────────────
//  Insert
// ─────────────────────────────────────────
void insertStudent(Student s) {
    if (search(s.roll)) {
        cout << "\n[!] Roll no. already exists. Use a different roll no.\n";
        return;
    }
    ofstream fout(MAIN_FILE, ios::binary | ios::app);
    fout.write((char*)&s, sizeof(s));
    fout.close();
    cout << "\n[✓] Student added successfully.\n";
}

// ─────────────────────────────────────────
//  Read All
// ─────────────────────────────────────────
void readAll() {
    Student s;
    ifstream fin(MAIN_FILE, ios::binary);
    int count = 0;

    cout << "\n===== ALL STUDENTS =====";
    while (fin.read((char*)&s, sizeof(s))) {
        s.display();
        count++;
    }
    fin.close();

    if (count == 0)
        cout << "\n[!] No records found.\n";
    else
        cout << "\nTotal students: " << count << "\n";
}

// ─────────────────────────────────────────
//  Delete
// ─────────────────────────────────────────
void deleteStudent(int roll) {
    if (!search(roll)) {
        cout << "\n[!] Student not found.\n";
        return;
    }
    Student s;
    ifstream fin(MAIN_FILE, ios::binary);
    ofstream fout(TEMP_FILE, ios::binary);

    while (fin.read((char*)&s, sizeof(s))) {
        if (s.roll != roll)
            fout.write((char*)&s, sizeof(s));
    }
    fin.close();
    fout.close();

    remove(MAIN_FILE.c_str());
    rename(TEMP_FILE.c_str(), MAIN_FILE.c_str());
    cout << "\n[✓] Student deleted.\n";
}

// ─────────────────────────────────────────
//  Update
// ─────────────────────────────────────────
void updateStudent(int roll) {
    if (!search(roll)) {
        cout << "\n[!] Student not found.\n";
        return;
    }
    Student s;
    ifstream fin(MAIN_FILE, ios::binary);
    ofstream fout(TEMP_FILE, ios::binary);

    while (fin.read((char*)&s, sizeof(s))) {
        if (s.roll == roll) {
            cout << "\nEnter new marks for 5 subjects:\n";
            for (int i = 0; i < 5; i++) {
                cout << "  Subject " << i + 1 << ": ";
                cin >> s.marks[i];
            }
            s.calculateGPA();
            cout << "\n[✓] GPA recalculated: " << s.gpa
                 << " (" << s.grade << ")\n";
        }
        fout.write((char*)&s, sizeof(s));
    }
    fin.close();
    fout.close();

    remove(MAIN_FILE.c_str());
    rename(TEMP_FILE.c_str(), MAIN_FILE.c_str());
    cout << "\n[✓] Record updated.\n";
}

// ─────────────────────────────────────────
//  Class Summary + Sorted Leaderboard
// ─────────────────────────────────────────
void classSummary() {
    // FIX 2: added fixed << setprecision(1)
    cout << fixed << setprecision(1);

    Student s;
    ifstream fin(MAIN_FILE, ios::binary);

    float totalGPA = 0, highest = -1, lowest = 101;
    char topName[30], bottomName[30];
    int count = 0;

    float leaderboard[100][2];
    int lb_count = 0;

    while (fin.read((char*)&s, sizeof(s))) {
        totalGPA += s.gpa;

        if (s.gpa > highest) {
            highest = s.gpa;
            strcpy(topName, s.name);
        }
        if (s.gpa < lowest) {
            lowest = s.gpa;
            strcpy(bottomName, s.name);
        }

        leaderboard[lb_count][0] = (float)s.roll;
        leaderboard[lb_count][1] = s.gpa;
        lb_count++;
        count++;
    }
    fin.close();

    if (count == 0) {
        cout << "\n[!] No data available.\n";
        return;
    }

    // Bubble sort — descending GPA
    for (int i = 0; i < lb_count - 1; i++) {
        for (int j = i + 1; j < lb_count; j++) {
            if (leaderboard[i][1] < leaderboard[j][1]) {
                swap(leaderboard[i][0], leaderboard[j][0]);
                swap(leaderboard[i][1], leaderboard[j][1]);
            }
        }
    }

    cout << "\n===== CLASS SUMMARY =====";
    cout << "\n  Total Students : " << count;
    cout << "\n  Average GPA    : " << totalGPA / count;
    cout << "\n  Top Scorer     : " << topName    << " (" << highest << ")";
    cout << "\n  Needs Support  : " << bottomName << " (" << lowest  << ")";
    cout << "\n\n  --- Leaderboard (Sorted by GPA) ---";
    for (int i = 0; i < lb_count; i++) {
        cout << "\n  Rank " << i + 1
             << "  |  Roll: " << (int)leaderboard[i][0]
             << "  |  GPA: "  << leaderboard[i][1];
    }
    cout << "\n";
}

// ─────────────────────────────────────────
//  Input Helper
// ─────────────────────────────────────────
Student inputStudent() {
    char name[30];
    int roll;
    float marks[5];

    cout << "\n  Enter name    : ";
    // FIX 1: reliable cin.ignore()
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.getline(name, 30);

    cout << "  Enter roll no : ";
    cin >> roll;

    cout << "  Enter marks for 5 subjects:\n";
    for (int i = 0; i < 5; i++) {
        cout << "    Subject " << i + 1 << ": ";
        cin >> marks[i];
    }

    return Student(name, roll, marks);
}

// ─────────────────────────────────────────
//  Main Menu
// ─────────────────────────────────────────
int main() {
    int choice;

    cout << "\n╔══════════════════════════════════╗";
    cout << "\n║  Grade Management System  v2.0   ║";
    cout << "\n╚══════════════════════════════════╝\n";

    do {
        cout << "\n  1. Add Student";
        cout << "\n  2. View All Students";
        cout << "\n  3. Update Student Marks";
        cout << "\n  4. Delete Student";
        cout << "\n  5. Class Summary & Leaderboard";
        cout << "\n  6. Search by Name";
        cout << "\n  0. Exit";
        cout << "\n\n  Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: insertStudent(inputStudent()); break;
            case 2: readAll();                     break;
            case 3: {
                int r;
                cout << "\n  Enter roll no to update: ";
                cin >> r;
                updateStudent(r);
                break;
            }
            case 4: {
                int r;
                cout << "\n  Enter roll no to delete: ";
                cin >> r;
                deleteStudent(r);
                break;
            }
            case 5: classSummary(); break;
            case 6: {
                char name[30];
                cout << "\n  Enter name to search: ";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cin.getline(name, 30);
                searchByName(name);
                break;
            }
            // FIX 3: explicit exit case
            case 0: cout << "\n[✓] Goodbye!\n"; break;
            default: cout << "\n[!] Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}
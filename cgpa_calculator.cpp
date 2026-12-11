/*
 * GPA & CGPA Calculator
 * ---------------------
 * - Takes the number of semesters and, for each semester, the number of courses
 * - For every course: reads the letter grade and the credit hours
 * - Calculates total credits and total grade points (grade point x credit hours)
 * - Computes the semester GPA and the running / overall CGPA
 * - Displays every course's grade and the final CGPA
 *
 * Grading scale: 4.0 scale (edit the GRADE_TABLE below to match your university)
 */

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;

// ----------------------------------------------------------------------------
// Grade table: letter grade -> grade points. Change these to suit your scale.
// ----------------------------------------------------------------------------
struct GradeEntry {
    const char *letter;
    double points;
};

const GradeEntry GRADE_TABLE[] = {
    {"A+", 4.0}, {"A", 4.0},  {"A-", 3.7},
    {"B+", 3.3}, {"B", 3.0},  {"B-", 2.7},
    {"C+", 2.3}, {"C", 2.0},  {"C-", 1.7},
    {"D+", 1.3}, {"D", 1.0},  {"F", 0.0}};

const int GRADE_COUNT = sizeof(GRADE_TABLE) / sizeof(GRADE_TABLE[0]);

// ----------------------------------------------------------------------------
// Data structures
// ----------------------------------------------------------------------------
struct Course {
    string grade;        // letter grade, e.g. "B+"
    double gradePoints;  // numeric value of the grade, e.g. 3.3
    double creditHours;  // credit hours of the course
    double weighted;     // gradePoints * creditHours
};

struct Semester {
    vector<Course> courses;
    double totalCredits = 0.0;
    double totalPoints = 0.0;  // sum of (grade points x credit hours)
    double gpa = 0.0;
};

// ----------------------------------------------------------------------------
// Input helpers (all of them re-prompt until the input is valid)
// ----------------------------------------------------------------------------
void clearLine() { cin.ignore(numeric_limits<streamsize>::max(), '\n'); }

void exitOnEOF() {
    if (cin.eof()) {
        cout << "\nInput ended unexpectedly. Exiting.\n";
        exit(1);
    }
}

int readInt(const string &prompt, int lo, int hi) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            clearLine();
            if (value >= lo && value <= hi) return value;
        } else {
            exitOnEOF();
            cin.clear();
            clearLine();
        }
        cout << "  Invalid input. Enter a whole number between " << lo
             << " and " << hi << ".\n";
    }
}

double readCredits(const string &prompt, double lo, double hi) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            clearLine();
            if (value > lo && value <= hi) return value;
        } else {
            exitOnEOF();
            cin.clear();
            clearLine();
        }
        cout << "  Invalid input. Credit hours must be greater than " << lo
             << " and at most " << hi << ".\n";
    }
}

// Reads a letter grade, returns its grade points and stores the cleaned grade.
double readGrade(const string &prompt, string &gradeOut) {
    while (true) {
        cout << prompt;
        string input;
        if (!(cin >> input)) {
            exitOnEOF();
            cin.clear();
        }
        clearLine();

        transform(input.begin(), input.end(), input.begin(),
                  [](unsigned char c) { return toupper(c); });

        for (int i = 0; i < GRADE_COUNT; ++i) {
            if (input == GRADE_TABLE[i].letter) {
                gradeOut = input;
                return GRADE_TABLE[i].points;
            }
        }
        cout << "  Invalid grade. Valid grades: ";
        for (int i = 0; i < GRADE_COUNT; ++i)
            cout << GRADE_TABLE[i].letter << (i + 1 < GRADE_COUNT ? ", " : "\n");
    }
}

// ----------------------------------------------------------------------------
// Core logic
// ----------------------------------------------------------------------------
Semester readSemester(int semesterNo) {
    Semester sem;

    cout << "\n=========== SEMESTER " << semesterNo << " ===========\n";
    int numCourses = readInt("Number of courses taken: ", 1, 20);

    for (int i = 1; i <= numCourses; ++i) {
        cout << "\n-- Course " << i << " --\n";
        Course c;
        c.gradePoints = readGrade("  Grade (e.g. A, B+, C-, F): ", c.grade);
        c.creditHours = readCredits("  Credit hours: ", 0.0, 10.0);
        c.weighted = c.gradePoints * c.creditHours;

        sem.totalCredits += c.creditHours;
        sem.totalPoints += c.weighted;
        sem.courses.push_back(c);
    }

    // Semester GPA = total grade points / total credits
    sem.gpa = sem.totalPoints / sem.totalCredits;  // totalCredits > 0 guaranteed
    return sem;
}

void displaySemester(const Semester &sem, int semesterNo) {
    cout << "\n--------- Semester " << semesterNo << " Report ---------\n";
    cout << left << setw(10) << "Course" << setw(8) << "Grade" << right
         << setw(14) << "Grade Points" << setw(10) << "Credits" << setw(16)
         << "Points x Credit" << "\n";
    cout << string(58, '-') << "\n";

    cout << fixed << setprecision(2);
    for (size_t i = 0; i < sem.courses.size(); ++i) {
        const Course &c = sem.courses[i];
        cout << left << setw(10) << (i + 1) << setw(8) << c.grade << right
             << setw(14) << c.gradePoints << setw(10) << c.creditHours
             << setw(16) << c.weighted << "\n";
    }

    cout << string(58, '-') << "\n";
    cout << "Total Credits       : " << sem.totalCredits << "\n";
    cout << "Total Grade Points  : " << sem.totalPoints << "\n";
    cout << "Semester GPA        : " << sem.gpa << "\n";
}

int main() {
    cout << "====================================\n";
    cout << "        GPA & CGPA CALCULATOR       \n";
    cout << "====================================\n";

    int numSemesters = readInt("How many semesters do you want to enter? ", 1, 12);

    vector<Semester> semesters;
    double cumulativeCredits = 0.0;
    double cumulativePoints = 0.0;
    vector<double> runningCgpa;  // CGPA after each semester

    for (int s = 1; s <= numSemesters; ++s) {
        Semester sem = readSemester(s);
        displaySemester(sem, s);

        cumulativeCredits += sem.totalCredits;
        cumulativePoints += sem.totalPoints;
        double cgpaSoFar = cumulativePoints / cumulativeCredits;
        runningCgpa.push_back(cgpaSoFar);

        cout << "CGPA after Semester " << s << " : " << fixed << setprecision(2)
             << cgpaSoFar << "\n";

        semesters.push_back(sem);
    }

    // ---------------- Final summary ----------------
    cout << "\n\n============= FINAL SUMMARY =============\n";
    cout << left << setw(10) << "Semester" << right << setw(10) << "Credits"
         << setw(14) << "Grade Pts" << setw(8) << "GPA" << setw(8) << "CGPA"
         << "\n";
    cout << string(50, '-') << "\n";

    cout << fixed << setprecision(2);
    for (size_t i = 0; i < semesters.size(); ++i) {
        cout << left << setw(10) << (i + 1) << right << setw(10)
             << semesters[i].totalCredits << setw(14) << semesters[i].totalPoints
             << setw(8) << semesters[i].gpa << setw(8) << runningCgpa[i] << "\n";
    }
    cout << string(50, '-') << "\n";

    double finalCgpa = cumulativePoints / cumulativeCredits;
    cout << "Total Credits (all semesters)      : " << cumulativeCredits << "\n";
    cout << "Total Grade Points (all semesters) : " << cumulativePoints << "\n";
    cout << "FINAL CGPA                         : " << finalCgpa << "\n";
    cout << "=========================================\n";

    return 0;
}
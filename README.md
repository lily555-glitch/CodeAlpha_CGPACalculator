# CodeAlpha_CGPACalculator

A console-based **GPA and CGPA calculator** written in C++.

The program takes the number of semesters, then for each semester the number of courses. For every course it reads a letter grade and the credit hours, and it calculates the semester GPA and the overall CGPA.

## Features

- Input for any number of semesters (1-12) and courses (1-20 per semester)
- Per-course grade, grade points, credit hours and weighted points (grade points x credit hours)
- Total credits and total grade points for each semester
- Semester GPA and running CGPA after every semester
- Final summary table with the overall CGPA
- Input validation: invalid grades, non-numeric input and zero or negative credits are rejected and re-asked
- Grades are case-insensitive (`b+` and `B+` both work)

## How it works

```
Semester GPA = Total grade points / Total credits
CGPA         = Total grade points (all semesters) / Total credits (all semesters)
Grade points = Grade value x Credit hours
```

CGPA is credit-weighted. It is not the plain average of the semester GPAs.

## Grading scale (4.0)

| Grade | Points | Grade | Points |
|-------|--------|-------|--------|
| A+ | 4.0 | C+ | 2.3 |
| A  | 4.0 | C  | 2.0 |
| A- | 3.7 | C- | 1.7 |
| B+ | 3.3 | D+ | 1.3 |
| B  | 3.0 | D  | 1.0 |
| B- | 2.7 | F  | 0.0 |

To use a different scale, edit the `GRADE_TABLE` array at the top of `cgpa_calculator.cpp`.

## Build and run

Requires a C++ compiler such as `g++`.

```
g++ -std=c++11 -Wall -o cgpa cgpa_calculator.cpp
```

Windows (PowerShell):

```
.\cgpa
```

macOS / Linux:

```
./cgpa
```

## Sample run

Input: 3 semesters

| Semester | Courses (grade / credits) |
|----------|---------------------------|
| 1 | A+ / 4, B / 3, B- / 2 |
| 2 | A- / 3, C+ / 4, B+ / 3, D / 2 |
| 3 | A / 4, B+ / 3 |

Output summary:

| Semester | Credits | Grade Points | GPA | CGPA |
|----------|---------|--------------|-----|------|
| 1 | 9  | 30.40 | 3.38 | 3.38 |
| 2 | 12 | 32.20 | 2.68 | 2.98 |
| 3 | 7  | 25.90 | 3.70 | 3.16 |

**Final CGPA: 3.16**

## Project structure

```
CodeAlpha_CGPACalculator/
├── cgpa_calculator.cpp   # complete source code
└── README.md
```

## Author

Your Name

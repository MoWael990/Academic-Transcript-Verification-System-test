# Academic Transcript Verification System

CS212 – Data Structures, final project.

A menu-driven C++ console application that checks the GPA written on a submitted transcript against the grades stored in the system. It uses four data structures written by hand (no STL containers): a linked list, a binary search tree, a queue and a stack.

## Team

| Name | University ID | CRN | Part |
| --- | --- | --- | --- |
| Mohamed Wael Mohamed | 200065702 | 7240 | Queue (`queue.h`) |
| Yousef Mohamed Mohamed Medhat | 200068630 | 7236 | Linked list (`records.h`) |
| Yusuf Yasser Muhammad | 200069214 | 7240 | Binary search tree (`bst.h`) |
| Abdelrahman Ahmed Hussien | 200078451 | 7240 | Main program (`main.cpp`) |
| Omar Mohamed Nour Aldin Zare | 200091801 | 7236 | Stack (`stack.h`) |

## Files

| File | Content |
| --- | --- |
| `main.cpp` | Menu, input validation, CRUD menus, ranking, verification and undo scenarios |
| `records.h` | Linked list of students, each with a linked list of subjects; GPA calculation |
| `bst.h` | Binary search tree indexed by student ID |
| `queue.h` | Queue of pending verification requests (FIFO) |
| `stack.h` | Stack of recent verification decisions (LIFO) |

The headers contain function definitions, so the project is compiled as one source file: `main.cpp`.

## Setup

You need a C++ compiler. The project was tested with g++ using `-std=c++17`. No other libraries are needed.

1. Copy all five files (`main.cpp`, `records.h`, `bst.h`, `queue.h`, `stack.h`) into the same folder.
2. Open a terminal in that folder.

## Compile

```
g++ -std=c++17 -o transcript main.cpp
```

With Visual Studio: create an empty C++ console project, add the five files, and build. Only `main.cpp` must be a source file; the `.h` files are headers.

## Run

```
./transcript          # Linux / macOS
transcript.exe        # Windows
```

Three sample students are loaded at start-up:

| ID | Name | Department | Subjects | GPA |
| --- | --- | --- | --- | --- |
| 200050 | Ahmed Ali | CS | Data Structures 92, Math 85 | 3.85 |
| 200030 | Mona Samir | IS | Data Structures 95 | 4.00 |
| 200070 | Karim Adel | AI | Math 72 | 2.70 |

Data is kept in memory only. Everything is lost when you exit.

## Using the program

Type the number of an option and press Enter.

| Option | Action |
| --- | --- |
| 1 | Add a student (ID, name, department) |
| 2 | Add a subject with a grade (0 to 100) to a student |
| 3 | Update a student's name and department |
| 4 | Update the grade of a subject |
| 5 | Delete a student and all of their subjects |
| 6 | Delete a subject of a student |
| 7 | Search a transcript by student ID |
| 8 | Display all students (list order) |
| 9 | Display students sorted by ID (tree inorder) |
| 10 | Ranking by GPA (insertion sort) |
| 11 | Submit a verification request (student ID and the GPA written on the transcript) |
| 12 | Show pending requests |
| 13 | Process the next request |
| 14 | Show recent decisions, newest first |
| 15 | Undo the last decision |
| 0 | Exit |

### Scenario 1: detect a fake transcript

1. Choose **11** and enter a student ID and the GPA written on the transcript (0 to 4).
2. Choose **12** to see the queue of pending requests.
3. Choose **13** to process the oldest request. The system finds the student in the tree, computes the real GPA from the grades, and prints VERIFIED when the two GPAs differ by less than 0.01, otherwise REJECTED. An unknown ID or a student with no subjects is rejected.
4. Choose **14** to see the stored decisions.

### Scenario 2: undo and review again

Choose **15**. The newest decision is removed from the stack and its request goes back to the end of the queue, ready to be processed again with option 13.

### GPA scale

| Grade | 90+ | 85+ | 80+ | 75+ | 70+ | 65+ | 60+ | below 60 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Points | 4.0 | 3.7 | 3.3 | 3.0 | 2.7 | 2.4 | 2.0 | 0.0 |

The GPA is the average of the grade points of a student's subjects.

### Input rules

- Student ID: a whole number from 1 to 999999999.
- Grade: a number from 0 to 100. Claimed GPA: a number from 0 to 4.
- Names and departments cannot be empty.
- Invalid input is refused with a message and the program asks again.

## Documentation and tests

The full project documentation (data model, Big-O analysis, 36 test cases with expected and actual results, screenshots, limitations) is in the documentation file in this repository.

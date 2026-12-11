// Academic Transcript Verification System - CS212
#include <iostream>
#include <iomanip>
#include <string>
#include <cstdlib>
#include <cmath>
#include <limits>
#include "records.h"
#include "bst.h"
#include "queue.h"
#include "stack.h"
using namespace std;

Node* root = nullptr;

// ---------- Input validation ----------
void checkInputClosed() {
    if (cin.eof()) exit(0);
}

double readNumber(string prompt, double low, double high) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value && cin.peek() == '\n' && value >= low && value <= high) {
            cin.ignore();
            return value;
        }
        checkInputClosed();
        cout << "Invalid input. Enter a number from " << (long long)low
             << " to " << (long long)high << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int readInt(string prompt, int low, int high) {
    while (true) {
        double value = readNumber(prompt, low, high);
        if (value == (int)value) return (int)value;
        cout << "Enter a whole number.\n";
    }
}

int readID() {
    return readInt("Student ID: ", 1, 999999999);
}

string readText(string prompt) {
    string text;
    while (true) {
        cout << prompt;
        getline(cin, text);
        checkInputClosed();
        if (text.find_first_not_of(" \t") != string::npos) return text;
        cout << "This field cannot be empty.\n";
    }
}

// Ask for an ID and search the BST
Student* askForStudent() {
    Student* s = searchNode(root, readID());
    if (s == nullptr) cout << "Student not found.\n";
    return s;
}

void createStudent(int id, string name, string dept) {
    root = insertNode(root, insertStudent(id, name, dept));
}

// ---------- Menu operations ----------
void addStudentMenu() {
    int id = readID();
    if (searchNode(root, id) != nullptr) {
        cout << "This ID already exists.\n";
        return;
    }
    string name = readText("Name: ");
    string dept = readText("Department: ");
    createStudent(id, name, dept);
    cout << "Student added.\n";
}

void addSubjectMenu() {
    Student* s = askForStudent();
    if (s == nullptr) return;
    string name = readText("Subject name: ");
    if (findSubject(s, name) != nullptr) {
        cout << "Subject already exists.\n";
        return;
    }
    addSubject(s, name, readNumber("Grade (0-100): ", 0, 100));
    cout << "Subject added.\n";
}

void updateStudentMenu() {
    Student* s = askForStudent();
    if (s == nullptr) return;
    s->name = readText("New name: ");
    s->department = readText("New department: ");
    cout << "Student updated.\n";
}

void updateGradeMenu() {
    Student* s = askForStudent();
    if (s == nullptr) return;
    Subject* sub = findSubject(s, readText("Subject name: "));
    if (sub == nullptr) {
        cout << "Subject not found.\n";
        return;
    }
    sub->grade = readNumber("New grade (0-100): ", 0, 100);
    cout << "Grade updated.\n";
}

void deleteStudentMenu() {
    int id = readID();
    if (searchNode(root, id) == nullptr) {
        cout << "Student not found.\n";
        return;
    }
    root = deleteNode(root, id);   // remove from the tree first
    removeStudent(id);             // then free the record
    cout << "Student deleted.\n";
}

void deleteSubjectMenu() {
    Student* s = askForStudent();
    if (s == nullptr) return;
    if (removeSubject(s, readText("Subject name: "))) cout << "Subject deleted.\n";
    else cout << "Subject not found.\n";
}

// Insertion sort on an array of pointers (the list itself is not changed) - O(n^2)
void rankingMenu() {
    int n = countStudents();
    if (n == 0) {
        cout << "No students.\n";
        return;
    }
    Student** arr = new Student*[n];
    Student* current = head;
    for (int i = 0; i < n; i++, current = current->next)
        arr[i] = current;

    for (int i = 1; i < n; i++) {
        Student* key = arr[i];
        int j = i - 1;
        while (j >= 0 && calculateGPA(arr[j]) < calculateGPA(key)) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }

    for (int i = 0; i < n; i++) {
        cout << i + 1 << ") ";
        printStudent(arr[i]);
    }
    delete[] arr;
}

// ---------- Scenario 1: detect a fake transcript ----------
void submitRequestMenu() {
    int id = readID();     // unknown IDs are allowed: they get rejected later
    enqueue(id, readNumber("GPA written on the transcript (0-4): ", 0, 4));
    cout << "Request added to the queue.\n";
}

void processRequest() {
    Request r;
    if (!isQueueEmpty())
        cout << "Processing ID: " << peekQueue()->studentID << endl;
    if (!dequeue(r)) {
        cout << "No pending requests.\n";
        return;
    }
    Student* s = searchNode(root, r.studentID);
    double actual = -1;
    bool verified = false;
    if (s != nullptr && s->subjects != nullptr) {
        actual = calculateGPA(s);
        verified = fabs(actual - r.claimedGPA) < 0.01;
    } else if (s != nullptr) {
        cout << "This student has no subjects.\n";
    }
    push(r.studentID, r.claimedGPA, actual, verified);
    printDecision(Decision{ r.studentID, r.claimedGPA, actual, verified, nullptr });
}

// ---------- Scenario 2: undo the last decision and review it again ----------
void undoDecision() {
    Decision d;
    if (!isStackEmpty()) {
        cout << "Undoing: ";
        printDecision(*peekStack());
    }
    if (!pop(d)) {
        cout << "Nothing to undo.\n";
        return;
    }
    enqueue(d.studentID, d.claimedGPA);
    cout << "Decision removed. The request is back in the queue.\n";
}

void loadSampleData() {
    createStudent(200050, "Ahmed Ali", "CS");
    createStudent(200030, "Mona Samir", "IS");
    createStudent(200070, "Karim Adel", "AI");
    addSubject(searchNode(root, 200050), "Data Structures", 92);
    addSubject(searchNode(root, 200050), "Math", 85);
    addSubject(searchNode(root, 200030), "Data Structures", 95);
    addSubject(searchNode(root, 200070), "Math", 72);
}

void showMenu() {
    cout << "\n===== Academic Transcript Verification =====\n"
         << " 1. Add student          9. Display sorted by ID\n"
         << " 2. Add subject         10. Ranking by GPA\n"
         << " 3. Update student      11. Submit verification request\n"
         << " 4. Update grade        12. Show pending requests\n"
         << " 5. Delete student      13. Process next request\n"
         << " 6. Delete subject      14. Show recent decisions\n"
         << " 7. Search transcript   15. Undo last decision\n"
         << " 8. Display all          0. Exit\n";
}

int main() {
    cout << fixed << setprecision(2);
    loadSampleData();

    int choice;
    do {
        showMenu();
        choice = readInt("Choice: ", 0, 15);
        switch (choice) {
        case 1: addStudentMenu(); break;
        case 2: addSubjectMenu(); break;
        case 3: updateStudentMenu(); break;
        case 4: updateGradeMenu(); break;
        case 5: deleteStudentMenu(); break;
        case 6: deleteSubjectMenu(); break;
        case 7: { Student* s = askForStudent(); if (s) printTranscript(s); break; }
        case 8: displayStudents(); break;
        case 9:
            if (root == nullptr) cout << "No students.\n";
            else inorder(root);
            break;
        case 10: rankingMenu(); break;
        case 11: submitRequestMenu(); break;
        case 12: displayQueue(); break;
        case 13: processRequest(); break;
        case 14: displayStack(); break;
        case 15: undoDecision(); break;
        }
    } while (choice != 0);

    clearTree(root);
    clearStudents();
    clearQueue();
    clearStack();
    return 0;
}
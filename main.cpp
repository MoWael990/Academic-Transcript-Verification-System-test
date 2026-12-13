
#include <iostream>11
#include <iomanip>
#include <string>
#include <cstdlib>
#include <cmath>
#include "records.h"
#include "bst.h"
#include "queue.h"
#include "stack.h"
using namespace std;

Node* root = nullptr;


Student* askForStudent() {
    int id;
    cout << "Student ID: ";
    cin >> id;

    Student* s = searchNode(root, id);
    if (s == nullptr) cout << "Student not found.\n";
    return s;
}

void createStudent(int id, string name, string dept) {
    root = insertNode(root, insertStudent(id, name, dept));
}


void addStudentMenu() {
    int id;
    string name, dept;

    cout << "Student ID: ";
    cin >> id;

    if (searchNode(root, id) != nullptr) {
        cout << "This ID already exists.\n";
        return;
    }

    cout << "Name: ";
    cin >> ws;
    getline(cin, name);

    cout << "Department: ";
    getline(cin, dept);

    createStudent(id, name, dept);
    cout << "Student added.\n";
}

void addSubjectMenu() {
    Student* s = askForStudent();
    if (s == nullptr) return;

    string name;
    double grade;

    cout << "Subject name: ";
    cin >> ws;
    getline(cin, name);

    if (findSubject(s, name) != nullptr) {
        cout << "Subject already exists.\n";
        return;
    }

    cout << "Grade (0-100): ";
    cin >> grade;

    addSubject(s, name, grade);
    cout << "Subject added.\n";
}

void updateStudentMenu() {
    Student* s = askForStudent();
    if (s == nullptr) return;

    cout << "New name: ";
    cin >> ws;
    getline(cin, s->name);

    cout << "New department: ";
    getline(cin, s->department);

    cout << "Student updated.\n";
}

void updateGradeMenu() {
    Student* s = askForStudent();
    if (s == nullptr) return;

    string name;
    double grade;

    cout << "Subject name: ";
    cin >> ws;
    getline(cin, name);

    Subject* sub = findSubject(s, name);

    if (sub == nullptr) {
        cout << "Subject not found.\n";
        return;
    }

    cout << "New grade (0-100): ";
    cin >> grade;

    sub->grade = grade;
    cout << "Grade updated.\n";
}

void deleteStudentMenu() {
    int id;

    cout << "Student ID: ";
    cin >> id;

    if (searchNode(root, id) == nullptr) {
        cout << "Student not found.\n";
        return;
    }

    root = deleteNode(root, id);
    removeStudent(id);

    cout << "Student deleted.\n";
}

void deleteSubjectMenu() {
    Student* s = askForStudent();
    if (s == nullptr) return;

    string name;

    cout << "Subject name: ";
    cin >> ws;
    getline(cin, name);

    if (removeSubject(s, name))
        cout << "Subject deleted.\n";
    else
        cout << "Subject not found.\n";
}

void rankingMenu() {
    int n = countStudents();

    if (n == 0) {
        cout << "No students.\n";
        return;
    }

    Student** arr = new Student * [n];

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

void submitRequestMenu() {
    int id;
    double gpa;

    cout << "Student ID: ";
    cin >> id;

    cout << "GPA written on the transcript (0-4): ";
    cin >> gpa;

    enqueue(id, gpa);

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
    }
    else if (s != nullptr) {
        cout << "This student has no subjects.\n";
    }

    push(r.studentID, r.claimedGPA, actual, verified);

    printDecision(Decision{
        r.studentID, r.claimedGPA, actual, verified, nullptr
        });
}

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

        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            addStudentMenu();
            break;

        case 2:
            addSubjectMenu();
            break;

        case 3:
            updateStudentMenu();
            break;

        case 4:
            updateGradeMenu();
            break;

        case 5:
            deleteStudentMenu();
            break;

        case 6:
            deleteSubjectMenu();
            break;

        case 7: {
            Student* s = askForStudent();
            if (s) printTranscript(s);
            break;
        }

        case 8:
            displayStudents();
            break;

        case 9:
            if (root == nullptr)
                cout << "No students.\n";
            else
                inorder(root);
            break;

        case 10:
            rankingMenu();
            break;

        case 11:
            submitRequestMenu();
            break;

        case 12:
            displayQueue();
            break;

        case 13:
            processRequest();
            break;

        case 14:
            displayStack();
            break;

        case 15:
            undoDecision();
            break;
        }

    } while (choice != 0);

    clearTree(root);
    root = nullptr;

    clearStudents();
    clearQueue();
    clearStack();

    return 0;
}

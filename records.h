// Linked List: students, and a linked list of subjects inside each student
#pragma once
#include <string>
using namespace std;

struct Subject {
    string name;
    double grade;           // 0 - 100
    Subject* next;
};

struct Student {
    int id;
    string name;
    string department;
    Subject* subjects;      // head of this student's subjects
    Student* next;
};

Student* head = nullptr;    // first student

Student* insertStudent(int id, string name, string dept);
bool removeStudent(int id);
Subject* findSubject(Student* s, string name);
void addSubject(Student* s, string name, double grade);
bool removeSubject(Student* s, string name);
double calculateGPA(Student* s);
int countStudents();
void printStudent(Student* s);
void printTranscript(Student* s);
void displayStudents();
void clearStudents();

// ---------- Implementation ----------
#include <iostream>


// Insert at the end of the list - O(n)
Student* insertStudent(int id, string name, string dept) {
    Student* newStudent = new Student{ id, name, dept, nullptr, nullptr };
    if (head == nullptr) {
        head = newStudent;
    } else {
        Student* current = head;
        while (current->next != nullptr)
            current = current->next;
        current->next = newStudent;
    }
    return newStudent;
}

static void freeSubjects(Student* s) {
    while (s->subjects != nullptr) {
        Subject* temp = s->subjects;
        s->subjects = temp->next;
        delete temp;
    }
}

// Delete a student and his subjects - O(n)
bool removeStudent(int id) {
    Student* current = head;
    Student* previous = nullptr;
    while (current != nullptr && current->id != id) {
        previous = current;
        current = current->next;
    }
    if (current == nullptr) return false;

    if (previous == nullptr) head = current->next;
    else previous->next = current->next;

    freeSubjects(current);
    delete current;
    return true;
}

// Linear search in the subjects list - O(m)
Subject* findSubject(Student* s, string name) {
    Subject* current = s->subjects;
    while (current != nullptr && current->name != name)
        current = current->next;
    return current;
}

void addSubject(Student* s, string name, double grade) {
    Subject* newSubject = new Subject{ name, grade, nullptr };
    if (s->subjects == nullptr) {
        s->subjects = newSubject;
        return;
    }
    Subject* current = s->subjects;
    while (current->next != nullptr)
        current = current->next;
    current->next = newSubject;
}

bool removeSubject(Student* s, string name) {
    Subject* current = s->subjects;
    Subject* previous = nullptr;
    while (current != nullptr && current->name != name) {
        previous = current;
        current = current->next;
    }
    if (current == nullptr) return false;

    if (previous == nullptr) s->subjects = current->next;
    else previous->next = current->next;
    delete current;
    return true;
}

static double gradeToPoints(double grade) {
    if (grade >= 90) return 4.0;
    if (grade >= 85) return 3.7;
    if (grade >= 80) return 3.3;
    if (grade >= 75) return 3.0;
    if (grade >= 70) return 2.7;
    if (grade >= 65) return 2.4;
    if (grade >= 60) return 2.0;
    return 0.0;
}

// Average of grade points - O(m)
double calculateGPA(Student* s) {
    double total = 0;
    int count = 0;
    for (Subject* c = s->subjects; c != nullptr; c = c->next) {
        total += gradeToPoints(c->grade);
        count++;
    }
    return count == 0 ? 0.0 : total / count;
}

int countStudents() {
    int count = 0;
    for (Student* c = head; c != nullptr; c = c->next)
        count++;
    return count;
}

void printStudent(Student* s) {
    cout << "ID: " << s->id << " | Name: " << s->name
         << " | Dept: " << s->department
         << " | GPA: " << calculateGPA(s) << endl;
}

void printTranscript(Student* s) {
    printStudent(s);
    if (s->subjects == nullptr)
        cout << "  No subjects yet.\n";
    for (Subject* c = s->subjects; c != nullptr; c = c->next)
        cout << "  - " << c->name << " : " << c->grade << endl;
}

void displayStudents() {
    if (head == nullptr) {
        cout << "No students.\n";
        return;
    }
    for (Student* c = head; c != nullptr; c = c->next)
        printStudent(c);
}

void clearStudents() {
    while (head != nullptr)
        removeStudent(head->id);
}
// Stack: recent verification decisions (LIFO)
#pragma once
#include <iostream>
using namespace std;

struct Decision {
    int studentID;
    double claimedGPA;
    double actualGPA;       // -1 if the student was not found
    bool verified;
    Decision* next;
};

static Decision* top = nullptr;

bool isStackEmpty() { return top == nullptr; }

// Look at the latest decision without removing it - O(1)
Decision* peekStack() { return top; }

// Add on the top - O(1)
void push(int id, double claimedGPA, double actualGPA, bool verified) {
    top = new Decision{ id, claimedGPA, actualGPA, verified, top };
}

// Remove from the top - O(1)
bool pop(Decision& out) {
    if (isStackEmpty()) return false;
    Decision* temp = top;
    out = *temp;
    top = top->next;
    delete temp;
    return true;
}

void printDecision(const Decision& d) {
    cout << "ID: " << d.studentID << " | Claimed: " << d.claimedGPA;
    if (d.actualGPA < 0) cout << " | Actual: not found";
    else cout << " | Actual: " << d.actualGPA;
    cout << " | " << (d.verified ? "VERIFIED" : "REJECTED") << endl;
}

void displayStack() {
    if (isStackEmpty()) {
        cout << "No decisions yet.\n";
        return;
    }
    for (Decision* c = top; c != nullptr; c = c->next)
        printDecision(*c);
}

void clearStack() {
    Decision d;
    while (pop(d)) {}
}
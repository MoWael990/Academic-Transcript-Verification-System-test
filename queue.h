// Queue: pending verification requests (FIFO)
#pragma once
#include <iostream>
using namespace std;

struct Request {
    int studentID;
    double claimedGPA;      // GPA written on the submitted transcript
    Request* next;
};

static Request* front = nullptr;
static Request* rear = nullptr;

bool isQueueEmpty() { return front == nullptr; }

// Look at the first request without removing it - O(1)
Request* peekQueue() { return front; }

// Add at the rear - O(1)
void enqueue(int id, double claimedGPA) {
    Request* r = new Request{ id, claimedGPA, nullptr };
    if (rear == nullptr) {
        front = rear = r;
    } else {
        rear->next = r;
        rear = r;
    }
}

// Remove from the front - O(1)
bool dequeue(Request& out) {
    if (isQueueEmpty()) return false;
    Request* temp = front;
    out = *temp;
    front = front->next;
    if (front == nullptr) rear = nullptr;
    delete temp;
    return true;
}

void displayQueue() {
    if (isQueueEmpty()) {
        cout << "No pending requests.\n";
        return;
    }
    int order = 1;
    for (Request* c = front; c != nullptr; c = c->next)
        cout << order++ << ") ID: " << c->studentID
             << " | Claimed GPA: " << c->claimedGPA << endl;
}

void clearQueue() {
    Request r;
    while (dequeue(r)) {}
}
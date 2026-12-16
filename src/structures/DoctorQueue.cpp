
#include <stdexcept>
#include "../../include/structures/DoctorQueue.h"

using namespace std;

// Constructor
DoctorQueue::DoctorQueue()
    : front(nullptr), rear(nullptr), count(0) {
}

// Add an available doctor to the queue
void DoctorQueue::addDoctor(Doctor doctor) {

    if (!doctor.isAvailable) {
        return;
    }

    Node* newNode = new Node(doctor);

    if (rear == nullptr) {
        front = newNode;
        rear = newNode;
    }
    else {
        rear->next = newNode;
        rear = newNode;
    }

    count++;
}

// Return the next doctor without removing
Doctor DoctorQueue::getNextDoctor() const {

    if (isEmpty()) {
        throw runtime_error("No available doctors.");
    }

    return front->data;
}

// Remove the next doctor
void DoctorQueue::removeNextDoctor() {

    if (isEmpty()) {
        throw runtime_error("No available doctors.");
    }

    Node* temp = front;

    front = front->next;

    if (front == nullptr) {
        rear = nullptr;
    }

    delete temp;
    count--;
}

// Check if queue is empty
bool DoctorQueue::isEmpty() const {
    return front == nullptr;
}

// Return number of doctors
int DoctorQueue::size() const {
    return count;
}

// Destructor
DoctorQueue::~DoctorQueue() {

    while (front != nullptr) {

        Node* temp = front;
        front = front->next;

        delete temp;
    }

    rear = nullptr;
    count = 0;
}

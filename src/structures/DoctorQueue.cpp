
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

bool DoctorQueue::removeDoctor(int doctorID) {
    Node* current = front;
    Node* previous = nullptr;

    while (current != nullptr) {
        if (current->data.doctorID == doctorID) {
            if (previous == nullptr) {
                front = current->next;
            } else {
                previous->next = current->next;
            }

            if (rear == current) {
                rear = previous;
            }

            delete current;
            count--;
            return true;
        }

        previous = current;
        current = current->next;
    }

    return false;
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

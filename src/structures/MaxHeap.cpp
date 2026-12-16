
#include <iostream>
#include <stdexcept>
#include "../../include/structures/MaxHeap.h"

using namespace std;

// Constructor
MaxHeap::MaxHeap() {
}

// Check if heap is empty
bool MaxHeap::isEmpty() const {
    return heap.empty();
}

// Return number of patients
int MaxHeap::size() const {
    return heap.size();
}

// Insert a patient
void MaxHeap::insert(Patient patient) {

    heap.push_back(patient);

    heapifyUp(heap.size() - 1);
}

// Return highest-priority patient without removing
Patient MaxHeap::getMax() const {

    if (isEmpty()) {
        throw runtime_error("Heap is empty.");
    }

    return heap[0];
}

// Remove and return highest-priority patient
Patient MaxHeap::extractMax() {

    if (isEmpty()) {
        throw runtime_error("Heap is empty.");
    }

    Patient highestPriorityPatient = heap[0];

    heap[0] = heap.back();
    heap.pop_back();

    if (!isEmpty()) {
        heapifyDown(0);
    }

    return highestPriorityPatient;
}

// Restore heap upwards
void MaxHeap::heapifyUp(int index) {

    while (index > 0) {

        int parent = (index - 1) / 2;

        if (heap[index].currentPriority <= heap[parent].currentPriority) {
            break;
        }

        swap(heap[index], heap[parent]);

        index = parent;
    }
}

// Restore heap downwards
void MaxHeap::heapifyDown(int index) {

    int largest = index;

    while (true) {

        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (left < size() &&
            heap[left].currentPriority > heap[largest].currentPriority) {
            largest = left;
        }

        if (right < size() &&
            heap[right].currentPriority > heap[largest].currentPriority) {
            largest = right;
        }

        if (largest == index) {
            break;
        }

        swap(heap[index], heap[largest]);

        index = largest;
    }
}

// Update patient priority
bool MaxHeap::updatePriority(int patientID, double newPriority) {

    for (int i = 0; i < size(); i++) {

        if (heap[i].patientID == patientID) {

            double oldPriority = heap[i].currentPriority;

            heap[i].currentPriority = newPriority;

            if (newPriority > oldPriority) {
                heapifyUp(i);
            }
            else {
                heapifyDown(i);
            }

            return true;
        }
    }

    return false;
}

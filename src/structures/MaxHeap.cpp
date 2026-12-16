#include <stdexcept>
#include <utility>
#include "../../include/structures/MaxHeap.h"

using namespace std;

// Constructor
MaxHeap::MaxHeap() = default;

bool MaxHeap::isEmpty() const {
    return heap.empty();
}

int MaxHeap::size() const {
    return static_cast<int>(heap.size());
}

// Compare
bool MaxHeap::hasHigherPriority(const Patient& first, const Patient& second) const {
    if (first.currentPriority != second.currentPriority) {
        return first.currentPriority > second.currentPriority;
    }

    if (first.arrivalTime != second.arrivalTime) {
        return first.arrivalTime < second.arrivalTime;
    }

    return first.patientID < second.patientID;
}

// Insert
void MaxHeap::insert(const Patient& patient) {
    heap.push_back(patient);
    heapifyUp(size() - 1);
}

Patient MaxHeap::getMax() const {
    if (isEmpty()) {
        throw runtime_error("No waiting patients.");
    }

    return heap.front();
}

// Extract
Patient MaxHeap::extractMax() {
    if (isEmpty()) {
        throw runtime_error("No waiting patients.");
    }

    Patient highestPriorityPatient = heap.front();
    heap.front() = heap.back();
    heap.pop_back();

    if (!isEmpty()) {
        heapifyDown(0);
    }

    return highestPriorityPatient;
}

// Restore
void MaxHeap::heapifyUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;

        if (!hasHigherPriority(heap[index], heap[parent])) {
            break;
        }

        swap(heap[index], heap[parent]);
        index = parent;
    }
}

void MaxHeap::heapifyDown(int index) {
    while (true) {
        int largest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (left < size() && hasHigherPriority(heap[left], heap[largest])) {
            largest = left;
        }

        if (right < size() && hasHigherPriority(heap[right], heap[largest])) {
            largest = right;
        }

        if (largest == index) {
            break;
        }

        swap(heap[index], heap[largest]);
        index = largest;
    }
}

// Update
bool MaxHeap::updatePriority(int patientID, double newPriority) {
    for (int i = 0; i < size(); i++) {
        if (heap[i].patientID == patientID) {
            Patient updatedPatient = heap[i];
            updatedPatient.currentPriority = newPriority;
            return updatePatient(updatedPatient);
        }
    }

    return false;
}

bool MaxHeap::updatePatient(const Patient& patient) {
    for (int i = 0; i < size(); i++) {
        if (heap[i].patientID == patient.patientID) {
            Patient oldPatient = heap[i];
            heap[i] = patient;

            if (hasHigherPriority(heap[i], oldPatient)) {
                heapifyUp(i);
            } else if (hasHigherPriority(oldPatient, heap[i])) {
                heapifyDown(i);
            }

            return true;
        }
    }

    return false;
}

// Search
bool MaxHeap::getPatientByID(int patientID, Patient& patient) const {
    for (const Patient& current : heap) {
        if (current.patientID == patientID) {
            patient = current;
            return true;
        }
    }

    return false;
}
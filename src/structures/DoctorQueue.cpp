
#include <stdexcept>
#include "../../include/structures/DoctorQueue.h"

using namespace std;

// Constructor
DoctorQueue::DoctorQueue() {
}

// Add doctor to queue
void DoctorQueue::addDoctor(Doctor doctor) {

    if (doctor.isAvailable) {
        doctors.push(doctor);
    }
}

// Return the next available doctor
Doctor DoctorQueue::getNextDoctor() {

    if (isEmpty()) {
        throw runtime_error("No available doctors.");
    }

    return doctors.front();
}

// Remove the next available doctor
void DoctorQueue::removeNextDoctor() {

    if (isEmpty()) {
        throw runtime_error("No available doctors.");
    }

    doctors.pop();
}

// Check if queue is empty
bool DoctorQueue::isEmpty() const {

    return doctors.empty();
}

// Return number of available doctors
int DoctorQueue::size() const {

    return doctors.size();
}

#include <algorithm>
#include <stdexcept>
#include <vector>
#include "../../include/modules/TriageManager.h"

using namespace std;

namespace {
    const int MAX_WAITING_TIME = 60;
}

TriageManager::TriageManager(MaxHeap& heap) : patientHeap(heap) {}

// Priority
double TriageManager::calculatePriority(Patient patient) {
    if (patient.waitingTime >= MAX_WAITING_TIME) {
        return 1000.0 + patient.waitingTime;
    }

    return patient.severityLevel * 100.0 + patient.waitingTime;
}

// Register
void TriageManager::addPatient(Patient patient) {
    patient.waitingTime = 0;
    patient.currentPriority = calculatePriority(patient);
    patient.status = "Waiting";

    Patient existingPatient;
    if (patientHeap.getPatientByID(patient.patientID, existingPatient)) {
        patientHeap.updatePatient(patient);
    } else {
        patientHeap.insert(patient);
    }
}

// Retrieve
Patient TriageManager::getNextPatient() {
    return patientHeap.getMax();
}

// Process
Patient TriageManager::processNextPatient() {
    return patientHeap.extractMax();
}

// Severity
bool TriageManager::updatePatientSeverity(int patientID, int newSeverity) {
    if (newSeverity < 1 || newSeverity > 5) {
        return false;
    }

    Patient patient;
    if (!patientHeap.getPatientByID(patientID, patient)) {
        return false;
    }

    patient.severityLevel = newSeverity;
    patient.currentPriority = calculatePriority(patient);
    return patientHeap.updatePatient(patient);
}

// Waiting
void TriageManager::refreshWaitingTimes(int currentTime) {
    if (currentTime < 0) {
        throw invalid_argument("Current time cannot be negative.");
    }

    vector<Patient> patients;
    patients.reserve(patientHeap.size());

    while (!patientHeap.isEmpty()) {
        Patient patient = patientHeap.extractMax();
        patient.waitingTime = max(0, currentTime - patient.arrivalTime);
        patient.currentPriority = calculatePriority(patient);
        patients.push_back(patient);
    }

    for (const Patient& patient : patients) {
        patientHeap.insert(patient);
    }
}

bool TriageManager::isEmpty() const {
    return patientHeap.isEmpty();
}
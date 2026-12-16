
#include "../../include/modules/PatientManager.h"

// Constructor
PatientManager::PatientManager(PatientList& list)
    : patientList(list) {
}

// Register a new patient
bool PatientManager::registerPatient(Patient patient) {

    // Prevent duplicate patient IDs
    if (patientList.searchPatient(patient.patientID)) {
        return false;
    }

    patientList.insertPatient(patient);

    return true;
}

// Search for a patient
bool PatientManager::searchPatient(int patientID) {

    return patientList.searchPatient(patientID);
}

// Display all patients
void PatientManager::displayPatients() {

    patientList.displayPatients();
}

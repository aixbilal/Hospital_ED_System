#include <iostream>
#include "../../include/modules/HospitalSystem.h"

using namespace std;

// Constructor
HospitalSystem::HospitalSystem()
    : patientManager(patientList),
      triageManager(patientHeap),
      resourceManager(doctorQueue) {}

bool HospitalSystem::addDoctor(const Doctor& doctor) {
    return resourceManager.addDoctor(doctor);
}

bool HospitalSystem::addTreatmentRoom(const TreatmentRoom& room) {
    return resourceManager.addTreatmentRoom(room);
}

bool HospitalSystem::setDoctorAvailability(int doctorID, bool available) {
    return resourceManager.setDoctorAvailability(doctorID, available);
}

bool HospitalSystem::setTreatmentRoomAvailability(int roomID, bool available) {
    return resourceManager.setTreatmentRoomAvailability(roomID, available);
}

// Register
bool HospitalSystem::registerPatient(Patient patient) {
    if (patient.patientID <= 0 || patient.arrivalTime < 0 ||
        patient.severityLevel < 1 || patient.severityLevel > 5 ||
        patient.treatmentRequired.empty()) {
        return false;
    }

    patient.waitingTime = 0;
    patient.currentPriority = 0.0;
    patient.status = "Waiting";

    if (!patientManager.registerPatient(patient)) {
        return false;
    }

    triageManager.addPatient(patient);

    Patient queuedPatient;
    if (patientHeap.getPatientByID(patient.patientID, queuedPatient)) {
        patientList.updatePatient(queuedPatient);
    }

    return true;
}

// Severity
bool HospitalSystem::updatePatientSeverity(int patientID, int newSeverity) {
    Patient patient;

    if (!patientList.getPatientByID(patientID, patient) ||
        patient.status != "Waiting") {
        return false;
    }

    if (!triageManager.updatePatientSeverity(patientID, newSeverity)) {
        return false;
    }

    if (patientHeap.getPatientByID(patientID, patient)) {
        return patientList.updatePatient(patient);
    }

    return false;
}

void HospitalSystem::displayPatients() const {
    patientList.displayPatients();
}

bool HospitalSystem::getPatient(int patientID, Patient& patient) const {
    return patientList.getPatientByID(patientID, patient);
}

// Process
void HospitalSystem::processNextPatient(int currentTime) {
    if (currentTime < 0) {
        cout << "Current time cannot be negative.\n";
        return;
    }

    if (triageManager.isEmpty()) {
        cout << "No patients are waiting.\n";
        return;
    }

    triageManager.refreshWaitingTimes(currentTime);

    for (const Patient& patient : patientList.getAllPatients()) {
        if (patient.status == "Waiting") {
            Patient updatedPatient;
            if (patientHeap.getPatientByID(patient.patientID, updatedPatient)) {
                patientList.updatePatient(updatedPatient);
            }
        }
    }

    if (!resourceManager.areResourcesAvailable()) {
        cout << "No available doctor and treatment room combination.\n";
        return;
    }

    Patient patient = triageManager.processNextPatient();
    int roomID = resourceManager.assignTreatmentRoom();

    if (roomID == -1) {
        triageManager.addPatient(patient);
        cout << "No treatment room is available.\n";
        return;
    }

    Doctor doctor = resourceManager.assignDoctor();
    patient.status = "In Treatment";
    patientList.updatePatient(patient);

    activeTreatments.push_back({patient.patientID, doctor, roomID});

    cout << "Patient " << patient.patientID << " sent for treatment.\n"
         << "Doctor: " << doctor.doctorName << " (ID " << doctor.doctorID << ")\n"
         << "Treatment Room: " << roomID << '\n';
}

// Complete
void HospitalSystem::completeTreatment(int patientID) {
    for (size_t i = 0; i < activeTreatments.size(); i++) {
        if (activeTreatments[i].patientID == patientID) {
            Patient patient;

            if (!patientList.getPatientByID(patientID, patient)) {
                cout << "Patient record not found.\n";
                return;
            }

            patient.status = "Completed";
            patientList.updatePatient(patient);
            resourceManager.releaseDoctor(activeTreatments[i].doctor);
            resourceManager.releaseTreatmentRoom(activeTreatments[i].roomID);
            activeTreatments.erase(activeTreatments.begin() + static_cast<long>(i));

            cout << "Treatment completed for patient " << patientID << ".\n";
            return;
        }
    }

    cout << "No active treatment found for patient " << patientID << ".\n";
}

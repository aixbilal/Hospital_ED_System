#ifndef HOSPITALSYSTEM_H
#define HOSPITALSYSTEM_H

#include "PatientManager.h"
#include "TriageManager.h"
#include "ResourceManager.h"
#include <vector>

class HospitalSystem {
private:
    struct TreatmentAssignment {
        int patientID;
        Doctor doctor;
        int roomID;
    };

    PatientList patientList;
    MaxHeap patientHeap;
    DoctorQueue doctorQueue;

    PatientManager patientManager;
    TriageManager triageManager;
    ResourceManager resourceManager;
    std::vector<TreatmentAssignment> activeTreatments;

public:
    HospitalSystem();

    bool addDoctor(const Doctor& doctor);
    bool addTreatmentRoom(const TreatmentRoom& room);
    bool setDoctorAvailability(int doctorID, bool available);
    bool setTreatmentRoomAvailability(int roomID, bool available);

    bool registerPatient(Patient patient);
    bool updatePatientSeverity(int patientID, int newSeverity);

    void displayPatients() const;
    bool getPatient(int patientID, Patient& patient) const;
    void processNextPatient(int currentTime);
    void completeTreatment(int patientID);
};

#endif


#ifndef HOSPITALSYSTEM_H
#define HOSPITALSYSTEM_H

#include "PatientManager.h"
#include "TriageManager.h"
#include "ResourceManager.h"

class HospitalSystem {

private:

    PatientList patientList;
    MaxHeap patientHeap;
    DoctorQueue doctorQueue;

    PatientManager patientManager;
    TriageManager triageManager;
    ResourceManager resourceManager;

public:

    HospitalSystem();

    void addDoctor(Doctor doctor);
    void addTreatmentRoom(TreatmentRoom room);

    bool registerPatient(Patient patient);

    void displayPatients();

    void processNextPatient();

    void completeTreatment(int patientID);
};

#endif

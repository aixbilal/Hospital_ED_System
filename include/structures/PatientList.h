#ifndef PATIENTLIST_H
#define PATIENTLIST_H

#include "../models/Patient.h"
#include <vector>

class PatientList {
private:
    struct Node {
        Patient data;
        Node* next;

        Node(const Patient& patient) : data(patient), next(nullptr) {}
    };

    Node* head;
    Node* tail;

public:
    PatientList();
    ~PatientList();

    PatientList(const PatientList&) = delete;
    PatientList& operator=(const PatientList&) = delete;

    void insertPatient(const Patient& patient);
    void displayPatients() const;
    bool searchPatient(int patientID) const;
    bool getPatientByID(int patientID, Patient& patient) const;
    bool updatePatient(const Patient& patient);
    std::vector<Patient> getAllPatients() const;
};

#endif
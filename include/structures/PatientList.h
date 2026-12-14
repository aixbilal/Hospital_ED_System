
#ifndef PATIENTLIST_H
#define PATIENTLIST_H

#include "../models/Patient.h"

class PatientList {

private:

    struct Node {
        Patient data;
        Node* next;

        Node(Patient patient)
            : data(patient), next(nullptr) {
        }
    };

    Node* head;
    Node* tail;
public:

    PatientList();
    ~PatientList();

    // Prevent unsafe copying
    PatientList(const PatientList&) = delete;
    PatientList& operator=(const PatientList&) = delete;

    void insertPatient(Patient patient);
    void displayPatients();
    bool searchPatient(int patientID);
};

#endif

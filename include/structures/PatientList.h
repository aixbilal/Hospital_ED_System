#ifndef PATIENTLIST_H
#define PATIENTLIST_H

#include "../models/Patient.h"

class PatientList {

private:

    struct Node {
        Patient data;
        Node* next;

        Node(Patient patient) {
            data = patient;
            next = nullptr;
        }
    };

    Node* head;
    Node* tail;

public:

    PatientList();

    void insertPatient(Patient patient);
    void displayPatients();
    bool searchPatient(int patientID);
};

#endif
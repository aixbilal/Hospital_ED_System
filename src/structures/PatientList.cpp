
#include <iostream>
#include "../../include/structures/PatientList.h"

using namespace std;

// Constructor
PatientList::PatientList()
    : head(nullptr), tail(nullptr) {
}

// Insert a patient at the end
void PatientList::insertPatient(Patient patient) {

    Node* newNode = new Node(patient);

    if (head == nullptr) {
        head = newNode;
        tail = newNode;
    }
    else {
        tail->next = newNode;
        tail = newNode;
    }
}

// Display all patients
void PatientList::displayPatients() {

    Node* current = head;

    if (current == nullptr) {
        cout << "No patients in the list." << endl;
        return;
    }

    while (current != nullptr) {

        cout << "Patient ID: "
             << current->data.patientID << endl;

        cout << "Severity: "
             << current->data.severityLevel << endl;

        cout << "Status: "
             << current->data.status << endl;

        cout << "-------------------" << endl;

        current = current->next;
    }
}

// Search for a patient by ID
bool PatientList::searchPatient(int patientID) {

    Node* current = head;

    while (current != nullptr) {

        if (current->data.patientID == patientID) {
            return true;
        }

        current = current->next;
    }

    return false;
}

// Destructor
PatientList::~PatientList() {

    Node* current = head;

    while (current != nullptr) {

        Node* temp = current;
        current = current->next;

        delete temp;
    }

    head = nullptr;
    tail = nullptr;
}

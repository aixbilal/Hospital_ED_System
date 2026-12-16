#include <iostream>
#include "../../include/structures/PatientList.h"

using namespace std;

// Constructor
PatientList::PatientList() : head(nullptr), tail(nullptr) {}

// Insert
void PatientList::insertPatient(const Patient& patient) {
    Node* newNode = new Node(patient);

    if (head == nullptr) {
        head = newNode;
        tail = newNode;
    } else {
        tail->next = newNode;
        tail = newNode;
    }
}

// Display
void PatientList::displayPatients() const {
    if (head == nullptr) {
        cout << "No patients registered.\n";
        return;
    }

    const Node* current = head;

    while (current != nullptr) {
        const Patient& patient = current->data;
        cout << "Patient ID: " << patient.patientID << '\n'
             << "Arrival Time: " << patient.arrivalTime << '\n'
             << "Severity: " << patient.severityLevel << '\n'
             << "Treatment: " << patient.treatmentRequired << '\n'
             << "Priority: " << patient.currentPriority << '\n'
             << "Waiting Time: " << patient.waitingTime << '\n'
             << "Status: " << patient.status << '\n'
             << "--------------------\n";
        current = current->next;
    }
}

// Search
bool PatientList::searchPatient(int patientID) const {
    Patient patient;
    return getPatientByID(patientID, patient);
}

// Retrieve
bool PatientList::getPatientByID(int patientID, Patient& patient) const {
    const Node* current = head;

    while (current != nullptr) {
        if (current->data.patientID == patientID) {
            patient = current->data;
            return true;
        }
        current = current->next;
    }

    return false;
}

// Update
bool PatientList::updatePatient(const Patient& patient) {
    Node* current = head;

    while (current != nullptr) {
        if (current->data.patientID == patient.patientID) {
            current->data = patient;
            return true;
        }
        current = current->next;
    }

    return false;
}

// Collect
vector<Patient> PatientList::getAllPatients() const {
    vector<Patient> patients;
    const Node* current = head;

    while (current != nullptr) {
        patients.push_back(current->data);
        current = current->next;
    }

    return patients;
}

// Destructor
PatientList::~PatientList() {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }

    tail = nullptr;
}

#include <iostream>
#include "../include/models/Patient.h"
#include "../include/models/Doctor.h"
#include "../include/structures/PatientList.h"
#include "../include/structures/MaxHeap.h"
#include "../include/structures/DoctorQueue.h"

using namespace std;

int main() {

    // 1. Test PatientList
    cout << "\n===== PATIENT LIST TEST =====\n";

    PatientList patientList;

    Patient p1(1, 10, 3, "General Checkup", 30, 0, "Waiting");
    Patient p2(2, 11, 5, "Emergency Surgery", 50, 0, "Waiting");

    patientList.insertPatient(p1);
    patientList.insertPatient(p2);

    patientList.displayPatients();

    cout << "Search Patient 2: "
         << (patientList.searchPatient(2) ? "Found" : "Not Found")
         << endl;


    // 2. Test MaxHeap
    cout << "\n===== MAX HEAP TEST =====\n";

    MaxHeap patientHeap;

    patientHeap.insert(p1);
    patientHeap.insert(p2);

    cout << "Highest Priority Patient: "
         << patientHeap.getMax().patientID << endl;

    Patient treatedPatient = patientHeap.extractMax();

    cout << "Extracted Patient: "
         << treatedPatient.patientID << endl;

    cout << "Remaining Patients: "
         << patientHeap.size() << endl;

    MaxHeap updateHeap;
    Patient olderPatient(20, 10, 1, "General Care", 100.0, 0, "Waiting");
    Patient newerPatient(21, 10, 1, "General Care", 100.0, 0, "Waiting");
    updateHeap.insert(olderPatient);
    updateHeap.insert(newerPatient);
    newerPatient.arrivalTime = 5;
    updateHeap.updatePatient(newerPatient);
    if (updateHeap.getMax().patientID != 21) {
        cerr << "Heap tie-break update failed." << endl;
        return 1;
    }

    // 3. Test DoctorQueue
    cout << "\n===== DOCTOR QUEUE TEST =====\n";

    DoctorQueue doctorQueue;

    Doctor d1(101, "Dr. Ahmed", true);
    Doctor d2(102, "Dr. Sara", true);

    doctorQueue.addDoctor(d1);
    doctorQueue.addDoctor(d2);

    cout << "Next Available Doctor: "
         << doctorQueue.getNextDoctor().doctorName << endl;

    doctorQueue.removeNextDoctor();

    cout << "Remaining Doctors: "
         << doctorQueue.size() << endl;

    return 0;
}

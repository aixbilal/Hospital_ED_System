
#include <iostream>

#include "../include/models/Patient.h"
#include "../include/structures/PatientList.h"
#include "../include/modules/PatientManager.h"

using namespace std;

int main() {

    PatientList patientList;

    PatientManager manager(patientList);

    Patient p1(1, 10, 3, "General Checkup", 30, 0, "Waiting");
    Patient p2(2, 11, 5, "Emergency Surgery", 50, 0, "Waiting");

    cout << "===== PATIENT MANAGER TEST =====" << endl;

    cout << "\nRegister Patient 1: "
         << (manager.registerPatient(p1) ? "Success" : "Failed") << endl;

    cout << "Register Patient 2: "
         << (manager.registerPatient(p2) ? "Success" : "Failed") << endl;

    cout << "Register Duplicate Patient 1: "
         << (manager.registerPatient(p1) ? "Success" : "Rejected") << endl;

    cout << "\nSearch Patient 2: "
         << (manager.searchPatient(2) ? "Found" : "Not Found") << endl;

    cout << "\n===== ALL PATIENTS =====" << endl;

    manager.displayPatients();

    return 0;
}

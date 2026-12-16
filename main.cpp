#include <iostream>
#include <limits>
#include <string>
#include "include/modules/HospitalSystem.h"

using namespace std;

bool readInteger(const string& prompt, int& value) {
    while (true) {
        cout << prompt;
        if (cin >> value) {
            return true;
        }
        if (cin.eof()) {
            return false;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter a number.\n";
    }
}

bool readText(const string& prompt, string& value) {
    cout << prompt;
    if (!getline(cin >> ws, value)) {
        return false;
    }
    return true;
}

int main() {
    HospitalSystem hospital;
    int choice = -1;

    // Menu
    while (choice != 0) {
        cout << "\nHospital Emergency Department\n"
             << "1. Add Doctor\n"
             << "2. Add Treatment Room\n"
             << "3. Register Patient\n"
             << "4. Process Next Patient\n"
             << "5. Complete Treatment\n"
             << "6. Update Patient Severity\n"
             << "7. Display Patients\n"
             << "8. Change Doctor Availability\n"
             << "9. Change Room Availability\n"
             << "0. Exit\n";

        if (!readInteger("Choice: ", choice)) {
            break;
        }

        if (choice == 1) {
            int id;
            string name;
            if (!readInteger("Doctor ID: ", id) || !readText("Doctor Name: ", name)) {
                break;
            }

            if (hospital.addDoctor(Doctor(id, name, true))) {
                cout << "Doctor added.\n";
            } else {
                cout << "Doctor ID is invalid or already registered.\n";
            }
        } else if (choice == 2) {
            int id;
            if (!readInteger("Room ID: ", id)) {
                break;
            }
            if (id <= 0) {
                cout << "Room ID must be positive.\n";
            } else {
                if (hospital.addTreatmentRoom(TreatmentRoom(id, true))) {
                    cout << "Room added.\n";
                } else {
                    cout << "Room ID is already registered.\n";
                }
            }
        } else if (choice == 3) {
            int id;
            int arrivalTime;
            int severity;
            string treatment;

            if (!readInteger("Patient ID: ", id) ||
                !readInteger("Arrival Time (minutes): ", arrivalTime) ||
                !readInteger("Severity (1-5, 5 is critical): ", severity) ||
                !readText("Treatment Required: ", treatment)) {
                break;
            }

            Patient patient(id, arrivalTime, severity, treatment, 0.0, 0, "Waiting");
            if (hospital.registerPatient(patient)) {
                cout << "Patient registered.\n";
            } else {
                cout << "Invalid patient details or duplicate patient ID.\n";
            }
        } else if (choice == 4) {
            int currentTime;
            if (!readInteger("Current Time (minutes): ", currentTime)) {
                break;
            }
            hospital.processNextPatient(currentTime);
        } else if (choice == 5) {
            int patientID;
            if (!readInteger("Patient ID: ", patientID)) {
                break;
            }
            hospital.completeTreatment(patientID);
        } else if (choice == 6) {
            int patientID;
            int severity;
            if (!readInteger("Patient ID: ", patientID) ||
                !readInteger("New Severity (1-5): ", severity)) {
                break;
            }

            if (hospital.updatePatientSeverity(patientID, severity)) {
                cout << "Severity updated.\n";
            } else {
                cout << "Patient not found, not waiting, or severity is invalid.\n";
            }
        } else if (choice == 7) {
            hospital.displayPatients();
        } else if (choice == 8) {
            int id;
            int available;
            if (!readInteger("Doctor ID: ", id) ||
                !readInteger("Available (1 yes, 0 no): ", available)) {
                break;
            }
            if (available != 0 && available != 1) {
                cout << "Availability must be 1 or 0.\n";
            } else if (hospital.setDoctorAvailability(id, available == 1)) {
                cout << "Doctor availability updated.\n";
            } else {
                cout << "Doctor not found, already in that state, or in treatment.\n";
            }
        } else if (choice == 9) {
            int id;
            int available;
            if (!readInteger("Room ID: ", id) ||
                !readInteger("Available (1 yes, 0 no): ", available)) {
                break;
            }
            if (available != 0 && available != 1) {
                cout << "Availability must be 1 or 0.\n";
            } else if (hospital.setTreatmentRoomAvailability(id, available == 1)) {
                cout << "Room availability updated.\n";
            } else {
                cout << "Room not found, already in that state, or in treatment.\n";
            }
        } else if (choice != 0) {
            cout << "Invalid choice.\n";
        }
    }

    return 0;
}

#include <iostream>
#include "include/models/Patient.h"
#include "include/models/Doctor.h"
#include "include/models/TreatmentRoom.h"

using namespace std;

int main() {

    // Test Patient
    Patient patient1(101, 10, 3, "Emergency Care", 8.5, 15, "Waiting");

    cout << "--- Patient Test ---" << endl;
    cout << "ID: " << patient1.patientID << endl;
    cout << "Treatment: " << patient1.treatmentRequired << endl;

    // Test Doctor
    Doctor doctor1(201, "Ali", true);

    cout << "\n--- Doctor Test ---" << endl;
    cout << "ID: " << doctor1.doctorID << endl;
    cout << "Name: " << doctor1.doctorName << endl;
    cout << "Available: " << doctor1.isAvailable << endl;

    // Test Treatment Room
    TreatmentRoom room1(301, true);

    cout << "\n--- Treatment Room Test ---" << endl;
    cout << "Room ID: " << room1.roomID << endl;
    cout << "Available: " << room1.isAvailable << endl;

    return 0;
}
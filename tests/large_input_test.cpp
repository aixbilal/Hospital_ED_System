#include <cassert>
#include <iostream>
#include "../include/structures/PatientList.h"
#include "../include/structures/MaxHeap.h"

int main() {
    const int patientCount = 5000;

    PatientList patientList;
    MaxHeap patientHeap;

    for (int i = 1; i <= patientCount; i++) {
        Patient patient(
            i,
            i,
            (i % 5) + 1,
            "General Care",
            static_cast<double>(i),
            0,
            "Waiting"
        );

        patientList.insertPatient(patient);
        patientHeap.insert(patient);
    }

    assert(static_cast<int>(patientList.getAllPatients().size()) == patientCount);
    assert(patientHeap.size() == patientCount);
    assert(patientHeap.getMax().patientID == patientCount);

    Patient searched;

    assert(patientList.getPatientByID(2500, searched));
    assert(searched.patientID == 2500);

    assert(patientHeap.getPatientByID(2500, searched));

    for (int expectedID = patientCount; expectedID >= 1; expectedID--) {
        Patient current = patientHeap.extractMax();
        assert(current.patientID == expectedID);
    }

    assert(patientHeap.isEmpty());

    Patient emptySearch;
    assert(!patientList.getPatientByID(patientCount + 1, emptySearch));

    std::cout << "Large input tests passed for "
              << patientCount << " patients.\n";

    return 0;
}
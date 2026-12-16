#include <cassert>
#include <iostream>
#include "../include/modules/TriageManager.h"

int main() {
    MaxHeap heap;
    TriageManager triage(heap);

    Patient patient1(101, 10, 3, "Emergency Care", 0.0, 0, "Waiting");
    Patient patient2(102, 11, 2, "General Care", 0.0, 0, "Waiting");

    triage.addPatient(patient1);
    triage.addPatient(patient2);

    assert(!triage.isEmpty());
    assert(heap.size() == 2);
    assert(triage.getNextPatient().patientID == 101);

    triage.refreshWaitingTimes(20);

    Patient first = triage.getNextPatient();
    assert(first.patientID == 101);
    assert(first.waitingTime == 10);
    assert(first.currentPriority == 310.0);

    Patient second;
    assert(heap.getPatientByID(102, second));
    assert(second.waitingTime == 9);
    assert(second.currentPriority == 209.0);

    assert(triage.updatePatientSeverity(102, 5));
    assert(!triage.updatePatientSeverity(102, 6));
    assert(!triage.updatePatientSeverity(999, 4));
    assert(triage.getNextPatient().patientID == 102);

    Patient processed = triage.processNextPatient();
    assert(processed.patientID == 102);
    assert(triage.getNextPatient().patientID == 101);

    triage.processNextPatient();
    assert(triage.isEmpty());

    MaxHeap arrivalHeap;
    TriageManager arrivalTriage(arrivalHeap);
    arrivalTriage.addPatient(Patient(151, 0, 3, "General Care", 0.0, 0, "Waiting"));
    arrivalTriage.addPatient(Patient(152, 20, 5, "Emergency Care", 0.0, 0, "Waiting"));
    arrivalTriage.refreshWaitingTimes(20);
    assert(arrivalTriage.getNextPatient().patientID == 152);

    MaxHeap waitingHeap;
    TriageManager waitingTriage(waitingHeap);

    waitingTriage.addPatient(Patient(201, 0, 1, "General Care", 0.0, 0, "Waiting"));
    waitingTriage.addPatient(Patient(202, 59, 5, "Emergency Care", 0.0, 0, "Waiting"));
    waitingTriage.refreshWaitingTimes(60);

    Patient longWaitingPatient = waitingTriage.getNextPatient();
    assert(longWaitingPatient.patientID == 201);
    assert(longWaitingPatient.waitingTime == 60);
    assert(longWaitingPatient.currentPriority == 1060.0);

    std::cout << "Triage manager tests passed.\n";
    return 0;
}
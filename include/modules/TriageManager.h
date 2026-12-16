
#ifndef TRIAGEMANAGER_H
#define TRIAGEMANAGER_H

#include "../structures/MaxHeap.h"

class TriageManager {

private:

    MaxHeap& patientHeap;

    double calculatePriority(Patient patient);

public:

    TriageManager(MaxHeap& heap);

    void addPatient(Patient patient);
    Patient getNextPatient();
    Patient processNextPatient();

    bool updatePatientSeverity(int patientID, int newSeverity);
    void refreshWaitingTimes(int currentTime);

    bool isEmpty() const;
};

#endif

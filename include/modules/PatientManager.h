
#ifndef PATIENTMANAGER_H
#define PATIENTMANAGER_H

#include "../structures/PatientList.h"

class PatientManager {

private:

    PatientList& patientList;

public:

    PatientManager(PatientList& list);

    bool registerPatient(Patient patient);
    bool searchPatient(int patientID);
    void displayPatients();
};

#endif

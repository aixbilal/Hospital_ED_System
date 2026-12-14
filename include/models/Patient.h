#ifndef PATIENT_H
#define PATIENT_H

#include <string>

class Patient {
public:

    int patientID;
    int arrivalTime;
    int severityLevel;

    std::string treatmentRequired;
    double currentPriority;

    int waitingTime;
    std::string status;

    // Default constructor
    Patient()
        : patientID(0),
          arrivalTime(0),
          severityLevel(0),
          treatmentRequired(""),
          currentPriority(0.0),
          waitingTime(0),
          status("Waiting") {
    }

    // Parameterized constructor
    Patient(int patientID, int arrivalTime, int severityLevel, std::string treatmentRequired, double currentPriority, int waitingTime, std::string status)

        : patientID(patientID),
          arrivalTime(arrivalTime),
          severityLevel(severityLevel),
          treatmentRequired(treatmentRequired),
          currentPriority(currentPriority),
          waitingTime(waitingTime),
          status(status) {
    }
};

#endif
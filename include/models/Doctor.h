#ifndef DOCTOR_H
#define DOCTOR_H

#include<string>

class Doctor{
    public:
        int doctorID;
        std::string doctorName;
        bool isAvailable;
        bool isInTreatment;

        Doctor()
            :doctorID(0),
             doctorName(""),
             isAvailable(true),
             isInTreatment(false){
             }

        Doctor(int doctorID, std::string doctorName, bool isAvailable)
             :doctorID(doctorID),
              doctorName(doctorName),
              isAvailable(isAvailable),
              isInTreatment(false){
              }
};

#endif

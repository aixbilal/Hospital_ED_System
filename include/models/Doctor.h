#ifndef DOCTOR_H
#define DOCTOR_H

#include<string>

class Doctor{
    public:
        int doctorID;
        std::string doctorName;
        bool isAvailable;

        Doctor()
            :doctorID(0),
             doctorName(""),
             isAvailable(true){
             }

        Doctor(int doctorID, std::string doctorName, bool isAvailable)
             :doctorID(doctorID),
              doctorName(doctorName),
              isAvailable(isAvailable){
              }
};

#endif
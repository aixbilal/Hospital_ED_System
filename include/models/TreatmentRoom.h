#ifndef TREATMENTROOM_H
#define TREATMENTROOM_H

#include<string>
class TreatmentRoom{
    public:
        int roomID;
        bool isAvailable;
        bool isInTreatment;

    TreatmentRoom()
                :roomID(0),
                 isAvailable(true),
                 isInTreatment(false){
                 }

    TreatmentRoom(int roomID,bool isAvailable)
                :roomID(roomID),
                 isAvailable(isAvailable),
                 isInTreatment(false){
                 }
};

#endif

#ifndef TREATMENTROOM_H
#define TREATMENTROOM_H

#include<string>
class TreatmentRoom{
    public:
        int roomID;
        bool isAvailable;

    TreatmentRoom()
                :roomID(0),
                 isAvailable(true){
                 }

    TreatmentRoom(int roomID,bool isAvailable)
                :roomID(roomID),
                 isAvailable(isAvailable){
                 }
};

#endif
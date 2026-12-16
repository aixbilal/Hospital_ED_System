
#ifndef RESOURCEMANAGER_H
#define RESOURCEMANAGER_H

#include "../structures/DoctorQueue.h"
#include "../models/TreatmentRoom.h"
#include <vector>

class ResourceManager {

private:

    DoctorQueue& doctorQueue;
    std::vector<TreatmentRoom> treatmentRooms;

public:

    ResourceManager(DoctorQueue& doctors);

    void addTreatmentRoom(TreatmentRoom room);

    bool areResourcesAvailable() const;

    Doctor assignDoctor();
    int assignTreatmentRoom();

    void releaseDoctor(Doctor doctor);
    void releaseTreatmentRoom(int roomID);
};

#endif

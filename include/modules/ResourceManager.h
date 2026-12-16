#ifndef RESOURCEMANAGER_H
#define RESOURCEMANAGER_H

#include "../structures/DoctorQueue.h"
#include "../models/TreatmentRoom.h"
#include <vector>

class ResourceManager {
private:
    DoctorQueue& doctorQueue;
    std::vector<Doctor> registeredDoctors;
    std::vector<TreatmentRoom> treatmentRooms;

public:
    ResourceManager(DoctorQueue& doctors);

    bool addDoctor(const Doctor& doctor);
    bool addTreatmentRoom(const TreatmentRoom& room);
    bool setDoctorAvailability(int doctorID, bool available);
    bool setTreatmentRoomAvailability(int roomID, bool available);

    bool areResourcesAvailable() const;

    Doctor assignDoctor();
    int assignTreatmentRoom();

    void releaseDoctor(const Doctor& doctor);
    void releaseTreatmentRoom(int roomID);
};

#endif

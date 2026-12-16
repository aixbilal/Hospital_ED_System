#include "../../include/modules/ResourceManager.h"

using namespace std;

ResourceManager::ResourceManager(DoctorQueue& doctors) : doctorQueue(doctors) {}

// Register
bool ResourceManager::addDoctor(const Doctor& doctor) {
    if (doctor.doctorID <= 0) {
        return false;
    }

    for (const Doctor& current : registeredDoctors) {
        if (current.doctorID == doctor.doctorID) {
            return false;
        }
    }

    registeredDoctors.push_back(doctor);

    if (doctor.isAvailable) {
        doctorQueue.addDoctor(doctor);
    }

    return true;
}

// Rooms
bool ResourceManager::addTreatmentRoom(const TreatmentRoom& room) {
    if (room.roomID <= 0) {
        return false;
    }

    for (const TreatmentRoom& current : treatmentRooms) {
        if (current.roomID == room.roomID) {
            return false;
        }
    }

    treatmentRooms.push_back(room);
    return true;
}

bool ResourceManager::setDoctorAvailability(int doctorID, bool available) {
    for (Doctor& doctor : registeredDoctors) {
        if (doctor.doctorID == doctorID) {
            if (doctor.isInTreatment || doctor.isAvailable == available) {
                return false;
            }

            if (available) {
                doctor.isAvailable = true;
                doctorQueue.addDoctor(doctor);
            } else {
                doctorQueue.removeDoctor(doctorID);
                doctor.isAvailable = false;
            }
            return true;
        }
    }
    return false;
}

bool ResourceManager::setTreatmentRoomAvailability(int roomID, bool available) {
    for (TreatmentRoom& room : treatmentRooms) {
        if (room.roomID == roomID) {
            if (room.isInTreatment || room.isAvailable == available) {
                return false;
            }
            room.isAvailable = available;
            return true;
        }
    }
    return false;
}

// Availability
bool ResourceManager::areResourcesAvailable() const {
    if (doctorQueue.isEmpty()) {
        return false;
    }

    for (const TreatmentRoom& room : treatmentRooms) {
        if (room.isAvailable) {
            return true;
        }
    }

    return false;
}

// Assign
Doctor ResourceManager::assignDoctor() {
    Doctor doctor = doctorQueue.getNextDoctor();
    doctorQueue.removeNextDoctor();
    doctor.isAvailable = false;

    for (Doctor& current : registeredDoctors) {
        if (current.doctorID == doctor.doctorID) {
            current.isAvailable = false;
            current.isInTreatment = true;
            doctor.isInTreatment = true;
            break;
        }
    }

    return doctor;
}

int ResourceManager::assignTreatmentRoom() {
    for (TreatmentRoom& room : treatmentRooms) {
        if (room.isAvailable) {
            room.isAvailable = false;
            room.isInTreatment = true;
            return room.roomID;
        }
    }

    return -1;
}

// Release
void ResourceManager::releaseDoctor(const Doctor& doctor) {
    for (Doctor& current : registeredDoctors) {
        if (current.doctorID == doctor.doctorID && current.isInTreatment) {
            current.isInTreatment = false;
            current.isAvailable = true;
            doctorQueue.addDoctor(current);
            return;
        }
    }
}

void ResourceManager::releaseTreatmentRoom(int roomID) {
    for (TreatmentRoom& room : treatmentRooms) {
        if (room.roomID == roomID && room.isInTreatment) {
            room.isInTreatment = false;
            room.isAvailable = true;
            return;
        }
    }
}

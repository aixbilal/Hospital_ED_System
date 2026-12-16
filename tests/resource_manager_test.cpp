#include <cassert>
#include <iostream>
#include <stdexcept>
#include "../include/modules/ResourceManager.h"

int main() {
    DoctorQueue doctorQueue;
    ResourceManager resources(doctorQueue);

    Doctor doctor1(201, "Ali Khan", true);
    Doctor doctor2(202, "Sara Ahmed", true);

    assert(resources.addDoctor(doctor1));
    assert(resources.addDoctor(doctor2));
    assert(!resources.addDoctor(doctor1));
    assert(!resources.addDoctor(Doctor(0, "Invalid", true)));

    assert(resources.addTreatmentRoom(TreatmentRoom(301, true)));
    assert(resources.addTreatmentRoom(TreatmentRoom(302, true)));
    assert(!resources.addTreatmentRoom(TreatmentRoom(301, true)));
    assert(!resources.addTreatmentRoom(TreatmentRoom(0, true)));

    assert(resources.areResourcesAvailable());

    int room1 = resources.assignTreatmentRoom();
    assert(room1 == 301);

    Doctor assigned1 = resources.assignDoctor();
    assert(assigned1.doctorID == 201);
    assert(assigned1.isAvailable == false);
    assert(resources.areResourcesAvailable());

    int room2 = resources.assignTreatmentRoom();
    assert(room2 == 302);

    Doctor assigned2 = resources.assignDoctor();
    assert(assigned2.doctorID == 202);
    assert(!resources.areResourcesAvailable());

    bool threw = false;

    try {
        resources.assignDoctor();
    } catch (const std::runtime_error&) {
        threw = true;
    }

    assert(threw);

    resources.releaseDoctor(assigned1);
    resources.releaseTreatmentRoom(room1);

    assert(resources.areResourcesAvailable());

    Doctor assignedAgain = resources.assignDoctor();
    assert(assignedAgain.doctorID == 201);
    assert(resources.assignTreatmentRoom() == 301);

    resources.releaseDoctor(assignedAgain);
    resources.releaseTreatmentRoom(301);
    resources.releaseDoctor(assigned2);
    resources.releaseTreatmentRoom(302);

    assert(resources.areResourcesAvailable());
    assert(resources.setDoctorAvailability(202, false));
    assert(doctorQueue.size() == 1);
    assert(!resources.setDoctorAvailability(202, false));
    assert(resources.setDoctorAvailability(202, true));
    assert(doctorQueue.size() == 2);
    assert(!resources.setDoctorAvailability(999, true));
    assert(resources.setTreatmentRoomAvailability(302, false));
    assert(resources.setTreatmentRoomAvailability(302, true));
    assert(!resources.setTreatmentRoomAvailability(999, true));

    std::cout << "Resource manager tests passed.\n";
    return 0;
}

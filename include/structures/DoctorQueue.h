
#ifndef DOCTORQUEUE_H
#define DOCTORQUEUE_H

#include <queue>
#include "../models/Doctor.h"

class DoctorQueue {

private:

    std::queue<Doctor> doctors;

public:

    DoctorQueue();

    void addDoctor(Doctor doctor);
    Doctor getNextDoctor();
    void removeNextDoctor();

    bool isEmpty() const;
    int size() const;
};

#endif

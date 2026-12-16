
#ifndef DOCTORQUEUE_H
#define DOCTORQUEUE_H

#include "../models/Doctor.h"

class DoctorQueue {

private:

    struct Node {
        Doctor data;
        Node* next;

        Node(Doctor doctor)
            : data(doctor), next(nullptr) {
        }
    };

    Node* front;
    Node* rear;
    int count;

public:

    DoctorQueue();
    ~DoctorQueue();

    // Prevent unsafe copying
    DoctorQueue(const DoctorQueue&) = delete;
    DoctorQueue& operator=(const DoctorQueue&) = delete;

    void addDoctor(Doctor doctor);
    Doctor getNextDoctor() const;
    void removeNextDoctor();
    bool removeDoctor(int doctorID);

    bool isEmpty() const;
    int size() const;
};

#endif

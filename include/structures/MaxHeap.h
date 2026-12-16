#ifndef MAXHEAP_H
#define MAXHEAP_H

#include <vector>
#include "../models/Patient.h"

class MaxHeap {
private:
    std::vector<Patient> heap;

    void heapifyUp(int index);
    void heapifyDown(int index);
    bool hasHigherPriority(const Patient& first, const Patient& second) const;

public:
    MaxHeap();

    bool isEmpty() const;
    int size() const;

    void insert(const Patient& patient);
    Patient getMax() const;
    Patient extractMax();

    bool updatePriority(int patientID, double newPriority);
    bool updatePatient(const Patient& patient);
    bool getPatientByID(int patientID, Patient& patient) const;
};

#endif
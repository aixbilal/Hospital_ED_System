
#ifndef MAXHEAP_H
#define MAXHEAP_H

#include <vector>
#include "../models/Patient.h"

class MaxHeap {

private:

    std::vector<Patient> heap;

    void heapifyUp(int index);
    void heapifyDown(int index);

public:

    MaxHeap();

    bool isEmpty() const;
    int size() const;

    void insert(Patient patient);
    Patient getMax() const;
    Patient extractMax();

    bool updatePriority(int patientID, double newPriority);
};

#endif

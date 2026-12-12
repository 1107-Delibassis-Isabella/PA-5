#ifndef EMERGENCYHEAP_H
#define EMERGENCYHEAP_H

#include "Emergency.h"
#include <vector>



class EmergencyHeap {
    private:
        vector<Emergency> heap;
        void heapifyUp(int index);
        void heapifyDown(int index);
    public:
        void insert(const Emergency& emergency);
        Emergency peek() const;
        Emergency removeMax();
        bool empty() const;
        int size() const;
        void display() const;
};
#endif
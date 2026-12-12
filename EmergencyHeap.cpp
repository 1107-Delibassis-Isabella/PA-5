#include "EmergencyHeap.h"
#include <utility>

void EmergencyHeap::heapifyUp(int index) {
    if (index < 0 || index >= heap.size()) { //leaves the function if the index is out of bounds
            cout << "Out of bounds index for heaping up" << endl;
            return;
        } 
    
    if (index == 0) { //Checks if the index is 0, which means that heaping up is unnecessary because that means that it is at the top of the tree
        return;
    }
    while (heap[((index-1)/2)].priority < heap[index].priority) { //Will check if the value from the parameter index is greater than its parent above
        swap(heap[index], heap[(index-1)/2]); //will swap the current index's value with the old parent value
        index = (index-1)/2; //changes the index to be the parent index
    }
}

void EmergencyHeap::heapifyDown(int index) {
   while (true) {
        int left = 2 * index + 1; //left child
        int right = 2 * index + 2; //right child
        int largest = index; //will act as the parent

        if (index < 0 || index > heap.size()) { //leaves the function if the index is out of bounds
            cout << "Out of bounds index for heaping down" << endl;
            return;
        } 

        if (left < (heap.size()) && heap[left].priority > heap[largest].priority) {
            largest = left; //Checks if the left child's priority is higher than its parent priority
        }

        if (right < (heap.size()) && heap[right].priority > heap[largest].priority) {
            largest = right; //Checks if the right child's priority is higher than its parent's priority
        }

        if (largest == index) { //Checks if the index is the at the top of the heap
            return;
        }

        swap(heap[index], heap[largest]); //swaps the current index, left or right child, heap with the parent heap
        index = largest; //changes the index to be the parent index
    }

}

void EmergencyHeap::insert(const Emergency& emergency) {
    if (heap.empty()) {
        heap.push_back(emergency); //checks and sees if the heap is empty and if so, then will push back the emergency value and return
        return;
    }
    heap.push_back(emergency); //pushes back the emergency value to the end of the heap and will heapify up which will take care of where the emergency value will go
    heapifyUp(heap.size()-1);
}

Emergency EmergencyHeap::peek() const {
    if (heap.empty()) {
        throw runtime_error("Heap is empty"); //returns error if heap is still empty
    }
    return heap[0]; //Returns the top heap
}

Emergency EmergencyHeap::removeMax() {
    if (heap.empty()) {
        throw runtime_error("Heap is empty"); //returns error if heap is still empty
    }
    Emergency max = heap[0]; //maxHeap will be at the top of the heap tree
    heap[0] = heap.back(); //makes the last element be temporarily the maxHeap
    heap.pop_back(); //removes the last element from the heap
    if (!heap.empty()) {
        heapifyDown(0); //Will take care of where the new node will be
    }

    return max; //returns the maxHeap that was removed
}

bool EmergencyHeap::empty() const {
    return heap.empty(); //checks to see if heap is empty
}

int EmergencyHeap::size() const {
    return heap.size(); //returns the size of the maxHeap tree
}

void EmergencyHeap::display() const {
    for (int i = 0; i < heap.size(); i++) {
        cout << "Call " << heap[i].callID << ": " << heap[i].description << " Priority " << heap[i].priority << endl;
    }
    cout << endl;
}
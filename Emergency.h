#ifndef EMERGENCY_H
#define EMERGENCY_H

#include <string>
#include <iostream>
using namespace std;

struct Emergency {
    int callID;
    string location;
    string description;
    int priority;
};
#endif
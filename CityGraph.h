#ifndef CITYGRAPH_H
#define CITYGRAPH_H

#include "Route.h"
#include "EmergencyHeap.h"
#include <queue>
#include <string>
#include <iostream>
using namespace std;

struct Edge {
    int destination;
    int weight;
};
class CityGraph {
    private: 
        vector<string> locations;
        vector<vector<Edge>> adjacencyList;

        void dfsHelper(int start, vector<bool>& visited, vector<int>& result) const;
    public:
        int addLocation(const string& name);
        void addRoad(int from, int to, int travelTime);
        void display() const;
        vector<int> BFS(int start) const;
        vector<int> DFS(int start) const;
        bool pathExists(int start, int destination) const;

        void removeRoad(int from, int to);
        Route shortestPath(int start, int destination);
        int getLocationIndex(const string& name) const;
        string getLocationName(int index);
        void printRoute(Route route);
};
#endif
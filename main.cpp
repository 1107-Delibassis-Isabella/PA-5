//Author: Isabella Delibassis
#include "EmergencyHeap.h"
#include "CityGraph.h"
#include <fstream>



int main() {
    EmergencyHeap dispatchQueue;
    CityGraph graph;
    int choice = -1; //initial choice value to get into the while loop
    int callID = 101; //initial caller ID will be 101 

    ifstream locationFile("locations.txt");
    ifstream roadsFile("roads.txt");
    string l;

    if (!locationFile) {
        cout << "Could not open file locations.txt" << endl; 
    } else {
        while (getline(locationFile, l)) {
            if (!l.empty()) {
                graph.addLocation(l);
            }
        }
    }

    if (!roadsFile) {
        cout << "Could not open file roads.txt" << endl;
    } else {
        string fromLocation, toLocation;
        int travelTime;
        while (roadsFile >> fromLocation >> toLocation >> travelTime) {
            int fromIndex, toIndex;
            fromIndex = graph.getLocationIndex(fromLocation);
            toIndex = graph.getLocationIndex(toLocation);
            if (fromIndex != -1 && toIndex != -1) {
                graph.addRoad(fromIndex, toIndex, travelTime);
            }
        }
    }

    while (choice != 0) {
        cout << "====================================\nDISPATCHING EMERGENCY\n====================================" << endl;
        cout << "1. Add emergency\n2. View highest-priority emergency\n3. Dispatch next emergency\n4. Display pending emergencies\n5. Add location\n6. Add road\n7. Remove road\n8. Display road network\n9. Explore locations\n10. Find fastest route\n0. Exit\nChoice: " << endl;
        cin >> choice;
        cin.ignore();
        if (choice == 0) {
            return 0;
        }
        if (choice == 1) {
            string location, description;
            int priority;
            cout << "Location: ";
            getline(cin, location);
            cout << "Description: ";
            getline(cin, description);
            cout << "Priority (Must be from 1-10): ";
            cin >> priority;
            cin.ignore();
            while (priority < 1 || priority > 10) {
                cout << "Is not within range, please insert a valid priority: ";
                cin >> priority;
            }
            dispatchQueue.insert({callID, location, description, priority});
            callID++;
        } else if (choice == 2) {
            if (dispatchQueue.empty()) {
                cout << "There are no calls to be viewed" << endl;
            } else {
                Emergency highestPriority;
                highestPriority = dispatchQueue.peek();
                cout << "The highest-priority emergency is: " << endl;
                cout << "Call " << highestPriority.callID << ": " << highestPriority.description << " at " << highestPriority.location << " Priority " << highestPriority.priority << endl;
            }
        } else if (choice == 3) {
            if (dispatchQueue.empty()) {
                cout << "There are no calls to be dispatched" << endl;
            } else {
                Emergency highestPriority = dispatchQueue.peek(); //will check the highest priority
             int station = graph.getLocationIndex("FireStation");
                int destination = graph.getLocationIndex(highestPriority.location);
                if (station == -1 || destination == -1) {
                    //cout << "Station and/or emergency location cannot be found" << endl;
                    station = 0;
                    destination = 1;
                }
                highestPriority = dispatchQueue.removeMax(); //removes the highest priority
                Route route = graph.shortestPath(station, destination);
                cout << "====================================\nDISPATCHING EMERGENCY\n====================================" << endl;
                cout << "Call: " << highestPriority.callID << endl;
                cout << "Emergency: " << highestPriority.description << endl;
                cout << "Priority: " << highestPriority.priority << endl;
                cout << "Location: " << highestPriority.location << endl;
                if (route.path.empty()) {
                    cout << "WARNING: " << highestPriority.location << " is currently unreachable" << endl;
                } else {
                    cout << "Route:\n";
                    graph.printRoute(route);
                    cout << "Estimated travel time: " << route.totalTime << " minutes." << endl;
                }
                cout << "====================================" << endl;
            
            }

            
        } else if (choice == 4) {
            cout << "Pending calls:" << endl;
            dispatchQueue.display();
        } else if (choice == 5) {
            string location;
            cout << "Enter a location: ";
            getline(cin, location);
            graph.addLocation(location);
        } else if (choice == 6) {
            string fromLocation, toLocation;
            int travelTime;
            cout << "From location: ";
            getline(cin, fromLocation);
            cout << "To location: ";
            getline(cin, toLocation);
            cout << "Travel time: ";
            cin >> travelTime;
            cin.ignore();
            int fromIndex = graph.getLocationIndex(fromLocation);
            int toIndex = graph.getLocationIndex(toLocation);
            if (fromIndex == -1 || toIndex == -1 || travelTime <= 0) {
                cout << "Invalid location(s) or travel time" << endl;
            } else {
                graph.addRoad(fromIndex, toIndex, travelTime);
            }
        } else if (choice == 7) {
            string fromLocation, toLocation;
            int travelTime;
            cout << "From location: ";
            getline(cin, fromLocation);
            cout << "To location: ";
            getline(cin, toLocation);
            int fromIndex = graph.getLocationIndex(fromLocation);
            int toIndex = graph.getLocationIndex(toLocation);
            if (fromIndex == -1 || toIndex == -1) {
                cout << "Invalid location(s)" << endl;
            } else {
                graph.removeRoad(fromIndex, toIndex);
            }
        } else if (choice == 8) {
            graph.display();
        } else if (choice == 9) {
            string from, to;
            cout << "Enter the from location: ";
            getline(cin, from);
            int fromIndex = graph.getLocationIndex(from);
            if (fromIndex == -1) {
                cout << "Location is not found" << endl;
            } else {
                vector<int> bfsOrder = graph.BFS(fromIndex);
                cout << "Locations reachable: (BFS)";
                for (int i: bfsOrder) {
                    cout << " " << graph.getLocationName(i) << endl;
                }

                vector<int> dfsOrder = graph.DFS(fromIndex);
                cout << "Locations reachable: (DFS)";
                for (int i: dfsOrder) {
                    cout << " " << graph.getLocationName(i) << endl;
                }
            }
        } else if (choice == 10) {
            string fromLocation, toLocation;
            cout << "From location: ";
            getline(cin, fromLocation);
            cout << "To location: ";
            getline(cin, toLocation);
            int fromIndex = graph.getLocationIndex(fromLocation);
            int toIndex = graph.getLocationIndex(toLocation);
            if (fromIndex == -1 || toIndex == -1) {
                cout << "Invalid location(s)" << endl;
            } else {
                Route route = graph.shortestPath(fromIndex, toIndex);
                if (route.path.empty()) {
                    cout << "Invalid path" << endl;
                } else {
                    cout << "Fastest route from " << fromLocation << " to " << toLocation << endl;
                    graph.printRoute(route);
                    cout << "Travel time: " << route.totalTime << " minutes" << endl;
                }
            }
        }
    }

    locationFile.close();
    roadsFile.close();


    return 0;
}
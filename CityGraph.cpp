#include "CityGraph.h"

void CityGraph::dfsHelper(int start, vector<bool>& visited, vector<int>& result) const { //will help with DFS function
    visited[start] = true; //marks first node, start, as visited
    result.push_back(start); 
    for (const Edge& e : adjacencyList[start]) { //visits all unvisted neighbors
        int next = e.destination;
        if (next >= 0 && next < locations.size() && !visited[next]) {
            dfsHelper(next, visited, result); //recursive
        }
    }
}

int CityGraph::addLocation(const string& name) {
    for (int i = 0; i < locations.size(); i++) {
        if (locations[i] == name) { //Finds and checks if the location name is already in the locations list
            return i; //returns the index of where location name is stored at
        }
    }
    locations.push_back(name); //If location name is still not within the list, we will then add it to the end of the locations list
    adjacencyList.emplace_back();
    return locations.size() - 1; //returns the index of where the location will be stored at
}

void CityGraph::addRoad(int from, int to, int travelTime) {
    if (from < 0 || to < 0 || travelTime < 0 || from == to) { //checks if the integers are within range
        throw runtime_error("Adding road from and to has failed to be added");
    } 

    for (int i = 0; i < adjacencyList[from].size(); i++) {
        if (adjacencyList[from][i].destination == to) { //checks if the destination value is the same as the final destination "to"
            adjacencyList[from][i].weight = travelTime; 

            for (int j = 0; j < adjacencyList[to].size(); j++) {
                if (adjacencyList[to][j].destination == from) {
                    adjacencyList[to][j].weight = travelTime;
                    break;
                }
            }
            return;
        }
    }

    adjacencyList[from].push_back({to, travelTime}); //adds the new from destination and to destination with travel time to the end of the adjacency list
    adjacencyList[to].push_back({from, travelTime});
}
void CityGraph::display() const {
    for (int i = 0; i < locations.size(); i++) {
        cout << locations[i] << "-> ";
        if (adjacencyList[i].empty()) {
            cout << "No roads";
        } else {
            for (int j = 0; j < adjacencyList[i].size(); j++) {
                const Edge& e = adjacencyList[i][j];
                cout << locations[e.destination];
                if ((j+1) < adjacencyList[i].size()) { //checks if the index j is still not at its end to determine if we should add a comma or not
                    cout << ", ";
                }
            }
        }
        cout << endl;

    }
}

vector<int> CityGraph::BFS(int start) const {
    int n = locations.size();
    vector <bool> visited(n, false); //initializes the visited neighbors as not visited for now
    vector<int> res;

    if (start < 0 || start >= n) { //checks and makes sure that the start value is within range
        return res;
    }
    queue<int> q; //First-in First-out
    visited[start] = true; //marks first node/starting location as visited in order to not be added
    q.push(start); //makes the queue not empty so it isn't empty for the whlie loop

    while((!q.empty())) {
        int current = q.front(); //reads the front value of the queue
        q.pop(); //removes the item in front of the queue
        res.push_back(current); //moves the front value that was removed from the queue to the back of the vector
        for (const Edge& e : adjacencyList[current]) {
            if (!visited[e.destination]) {
                visited[e.destination] = true; //marks that location is visited
                q.push(e.destination); //adds the location to the back of the queue
            }
        }
    }
    return res;
}

vector<int> CityGraph::DFS(int start) const {
    int n = locations.size();
    vector <bool> visited(n, false); //initializes the visited neighbors as not visited for now
    vector<int> res;

    if (start < 0 || start >= n) { //checks and makes sure that the start value is within range
        return res;
    }
    dfsHelper(start, visited, res);
    return res;
}

bool CityGraph::pathExists(int start, int destination) const {
    int n = locations.size();
    if (start < 0 || destination < 0) {
        return false;
    }
    vector<int> reachable = BFS(start);
    return find(reachable.begin(), reachable.end(), destination) != reachable.end(); //returns whether destination is reachable from the starting location
}

void CityGraph::removeRoad(int from, int to) {
    if (from < 0 || to < 0 || from == to) {
        throw runtime_error("Removing road from and to has failed to be removed");
    } 
    vector<Edge> updatedFrom;
    for (const Edge& e: adjacencyList[from]) {
        if (e.destination != to) {
            updatedFrom.push_back(e);
        }
    }
    adjacencyList[from] = updatedFrom;

    vector<Edge> updatedTo;
    for (const Edge& e: adjacencyList[to]) {
        if (e.destination != from) {
            updatedTo.push_back(e);
        }
    }
    adjacencyList[to] = updatedTo;
}

Route CityGraph::shortestPath(int start, int destination) {
    Route shortestRoute;
    int n = locations.size();
    if (start < 0 || start >= n || destination < 0 || destination >= n) { //checks if the parameters are out of bounds
        throw runtime_error("No path");
    } 
    const int limit = 1000000000;
    vector<int> dist(n, limit); //initializes each location's distance to a large number
    vector<int> parent(n, -1);

    EmergencyHeap e;
    dist[start] = 0;
    e.insert({start, "", "", 0});

    while (!e.empty()) {
        Emergency current = e.removeMax();
        int currentID = current.callID; //used for the location index
        int currentPriority = -current.priority; //used for the negative distance

        if (currentPriority > dist[currentID]) {
            continue;
        }
        if (currentID == destination) {
            break;
        }

        for (const Edge& edge : adjacencyList[currentID]) {
            int currentDestination = edge.destination;
            int nextDist = dist[currentID] + edge.weight;
            if (nextDist < dist[currentDestination]) {
                dist[currentDestination] = nextDist;
                parent[currentDestination] = currentID;
                e.insert({currentDestination, "", "", -nextDist});
            }
        }
    }

    if (dist[destination] == limit) {
        return shortestRoute;
    }

    shortestRoute.totalTime = dist[destination];
    vector<int> reversedPath;
    for (int curr = destination; curr != -1; curr = parent[curr]) {
        reversedPath.push_back(curr);
    }
    for (int i = reversedPath.size() - 1; i >= 0; i--) {
        shortestRoute.path.push_back(reversedPath[i]);
    }
    return shortestRoute;
}

int CityGraph::getLocationIndex(const string& name) const { //returns the index of where the location name is
    for (int i = 0; i < locations.size(); i++) {
        if (locations[i] == name) {
            return i;
        }
    }
    return -1; //returns -1 if the location name is not within the locations list
}

string CityGraph::getLocationName(int index) {  //returns the location name from the index given
    if (index < 0 || index >= locations.size()) {
        throw out_of_range("Index inserted is out of range");
    }
    for (int i = 0; i < locations.size(); i++) {
        if (i == index) {
            return locations[i];
        }
    }
    return "";
}


void CityGraph::printRoute(Route route) {
    for (int i = 0; i < route.path.size(); i++) {
        cout << locations[route.path[i]] << " ";
        if ((i+1) < route.path.size()) {
            cout << " -> ";
        }
    }
    cout << endl;
}
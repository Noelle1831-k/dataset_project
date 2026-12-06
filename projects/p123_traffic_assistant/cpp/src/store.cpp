#include "app.hpp"

using namespace std;

State initState() {
    State state;
    return state;
}

Road makeRoad(const string &id, const string &a, const string &b,
              long long length, long long quality) {
    Road road;
    road.id = id;
    road.a = a;
    road.b = b;
    road.length = length;
    road.quality = quality;
    road.flow = 0;
    road.accident = 0;
    return road;
}

Road *findRoad(State &state, const string &id) {
    map<string, Road>::iterator it = state.roads.find(id);
    if (it == state.roads.end()) {
        return nullptr;
    }
    return &it->second;
}

const Road *findRoad(const State &state, const string &id) {
    map<string, Road>::const_iterator it = state.roads.find(id);
    if (it == state.roads.end()) {
        return nullptr;
    }
    return &it->second;
}

void storeRoad(State &state, const Road &road) {
    state.roads[road.id] = road;
}

bool removeRoad(State &state, const string &id) {
    return state.roads.erase(id) > 0;
}

vector<Road> sortedRoads(const State &state) {
    vector<Road> rows;
    for (const pair<const string, Road> &entry : state.roads) {
        rows.push_back(entry.second);
    }
    return rows;
}

vector<Road> incidentRoads(const State &state, const string &node) {
    vector<Road> rows;
    for (const pair<const string, Road> &entry : state.roads) {
        const Road &road = entry.second;
        if (road.a == node || road.b == node) {
            rows.push_back(road);
        }
    }
    return rows;
}

bool nodeExists(const State &state, const string &node) {
    for (const pair<const string, Road> &entry : state.roads) {
        if (entry.second.a == node || entry.second.b == node) {
            return true;
        }
    }
    return false;
}

size_t roadCount(const State &state) {
    return state.roads.size();
}

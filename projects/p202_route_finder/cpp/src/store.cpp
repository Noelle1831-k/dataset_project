#include "app.hpp"

using namespace std;

Road *Store::get(const string &id) {
    auto found = roads.find(id);
    if (found == roads.end()) {
        return nullptr;
    }
    return &found->second;
}

void Store::put(const Road &road) {
    roads[road.id] = road;
}

bool Store::remove(const string &id) {
    return roads.erase(id) > 0;
}

int Store::count() const {
    return static_cast<int>(roads.size());
}

vector<Road> Store::all() const {
    vector<Road> values;
    for (const auto &entry : roads) {
        values.push_back(entry.second);
    }
    return values;
}

vector<Road> Store::sorted_roads() const {
    return all();
}

vector<int> Store::node_ids() const {
    set<int> nodes;
    for (const auto &entry : roads) {
        nodes.insert(entry.second.a);
        nodes.insert(entry.second.b);
    }
    vector<int> values;
    for (int node : nodes) {
        values.push_back(node);
    }
    return values;
}

map<int, vector<pair<int, Road>>> Store::adjacency() const {
    map<int, vector<pair<int, Road>>> graph;
    for (const Road &road : sorted_roads()) {
        graph[road.a].push_back(make_pair(road.b, road));
        graph[road.b].push_back(make_pair(road.a, road));
    }
    return graph;
}

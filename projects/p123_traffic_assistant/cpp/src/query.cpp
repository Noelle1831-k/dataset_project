#include "app.hpp"

#include <functional>
#include <queue>
#include <utility>

using namespace std;

long long edgeCost(const Road &road, const string &mode) {
    long long missing = 10000 - road.quality;
    if (mode == "fast") {
        return road.length * 10 + road.flow / 50 + road.accident * 600 + missing / 10;
    }
    if (mode == "safe") {
        return road.length * 12 + road.flow / 100 + road.accident * 3000 + missing * 3;
    }
    return road.length * 8 + road.flow / 30 + road.accident * 1500 + missing * 2;
}

bool routeCost(const State &state, const string &start, const string &finish,
               const string &mode, long long &result) {
    map<string, vector<pair<string, long long>>> adjacency;
    for (const Road &road : sortedRoads(state)) {
        long long weight = edgeCost(road, mode);
        adjacency[road.a].push_back(make_pair(road.b, weight));
        adjacency[road.b].push_back(make_pair(road.a, weight));
    }
    typedef pair<long long, string> QueueNode;
    priority_queue<QueueNode, vector<QueueNode>, greater<QueueNode>> queue;
    map<string, long long> distances;
    distances[start] = 0;
    queue.push(make_pair(0LL, start));
    while (!queue.empty()) {
        QueueNode current = queue.top();
        queue.pop();
        long long cost = current.first;
        const string &node = current.second;
        map<string, long long>::iterator known = distances.find(node);
        if (known == distances.end() || known->second != cost) {
            continue;
        }
        if (node == finish) {
            result = cost;
            return true;
        }
        const vector<pair<string, long long>> &edges = adjacency[node];
        for (const pair<string, long long> &edge : edges) {
            long long candidate = cost + edge.second;
            map<string, long long>::iterator old = distances.find(edge.first);
            if (old == distances.end() || candidate < old->second) {
                distances[edge.first] = candidate;
                queue.push(make_pair(candidate, edge.first));
            }
        }
    }
    return false;
}

vector<string> commandRoute(State &state, const vector<string> &args) {
    if (!exactArgs(args, 3)) {
        return vector<string>{"ERR ARGS"};
    }
    if (!validId(args[0]) || !validId(args[1])) {
        return vector<string>{"ERR ID"};
    }
    string mode = args[2];
    for (char &ch : mode) {
        if (ch >= 'A' && ch <= 'Z') {
            ch = ch - 'A' + 'a';
        }
    }
    if (mode != "fast" && mode != "safe" && mode != "eco") {
        return vector<string>{"ERR MODE"};
    }
    if (!nodeExists(state, args[0]) || !nodeExists(state, args[1])) {
        return vector<string>{"ERR UNKNOWN_NODE"};
    }
    if (args[0] == args[1]) {
        return vector<string>{"ROUTE 0"};
    }
    long long cost = 0;
    if (!routeCost(state, args[0], args[1], mode, cost)) {
        return vector<string>{"ERR NO_ROUTE"};
    }
    return vector<string>{"ROUTE " + to_string(cost)};
}

string formatRoad(const Road &road) {
    return "ROAD " + road.id + " " + road.a + " " + road.b + " " +
           to_string(road.length) + " " + to_string(road.quality) + " " +
           to_string(road.flow) + " " + to_string(road.accident);
}

vector<string> commandList(State &state, const vector<string> &args) {
    if (args.size() > 1) {
        return vector<string>{"ERR ARGS"};
    }
    vector<Road> rows;
    if (args.empty()) {
        rows = sortedRoads(state);
    } else {
        if (!validId(args[0])) {
            return vector<string>{"ERR ID"};
        }
        rows = incidentRoads(state, args[0]);
    }
    vector<string> output;
    for (const Road &road : rows) {
        output.push_back(formatRoad(road));
    }
    output.push_back("END");
    return output;
}

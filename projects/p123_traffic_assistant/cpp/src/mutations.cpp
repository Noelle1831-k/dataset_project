#include "app.hpp"

using namespace std;

vector<string> commandRoad(State &state, const vector<string> &args) {
    if (!exactArgs(args, 5)) {
        return vector<string>{"ERR ARGS"};
    }
    const string &id = args[0];
    const string &left = args[1];
    const string &right = args[2];
    if (!validId(id) || !validId(left) || !validId(right)) {
        return vector<string>{"ERR ID"};
    }
    long long length = 0;
    long long quality = 0;
    if (!parseInteger(args[3], length) || !parseInteger(args[4], quality)) {
        return vector<string>{"ERR NUM"};
    }
    if (length < 1 || length > 100000 || quality < 0 || quality > 10000) {
        return vector<string>{"ERR RANGE"};
    }
    if (left == right) {
        return vector<string>{"ERR SELF"};
    }
    if (findRoad(state, id) != nullptr) {
        return vector<string>{"ERR DUP"};
    }
    record(state, "ROAD", id, nullptr);
    storeRoad(state, makeRoad(id, left, right, length, quality));
    return vector<string>{"OK ROAD " + id};
}

vector<string> commandFlow(State &state, const vector<string> &args) {
    if (!exactArgs(args, 2)) {
        return vector<string>{"ERR ARGS"};
    }
    if (!validId(args[0])) {
        return vector<string>{"ERR ID"};
    }
    long long flow = 0;
    if (!parseInteger(args[1], flow)) {
        return vector<string>{"ERR NUM"};
    }
    if (flow < 0 || flow > 100000) {
        return vector<string>{"ERR RANGE"};
    }
    Road *road = findRoad(state, args[0]);
    if (road == nullptr) {
        return vector<string>{"ERR NOTFOUND"};
    }
    record(state, "FLOW", args[0], road);
    road->flow = flow;
    return vector<string>{"OK FLOW " + args[0] + " " + to_string(flow)};
}

vector<string> commandAccident(State &state, const vector<string> &args) {
    if (!exactArgs(args, 2)) {
        return vector<string>{"ERR ARGS"};
    }
    if (!validId(args[0])) {
        return vector<string>{"ERR ID"};
    }
    long long severity = 0;
    if (!parseInteger(args[1], severity)) {
        return vector<string>{"ERR NUM"};
    }
    if (severity < 0 || severity > 5) {
        return vector<string>{"ERR RANGE"};
    }
    Road *road = findRoad(state, args[0]);
    if (road == nullptr) {
        return vector<string>{"ERR NOTFOUND"};
    }
    record(state, "ACCIDENT", args[0], road);
    road->accident = severity;
    return vector<string>{"OK ACCIDENT " + args[0] + " " + to_string(severity)};
}

vector<string> commandQuality(State &state, const vector<string> &args) {
    if (!exactArgs(args, 2)) {
        return vector<string>{"ERR ARGS"};
    }
    if (!validId(args[0])) {
        return vector<string>{"ERR ID"};
    }
    long long quality = 0;
    if (!parseInteger(args[1], quality)) {
        return vector<string>{"ERR NUM"};
    }
    if (quality < 0 || quality > 10000) {
        return vector<string>{"ERR RANGE"};
    }
    Road *road = findRoad(state, args[0]);
    if (road == nullptr) {
        return vector<string>{"ERR NOTFOUND"};
    }
    record(state, "QUALITY", args[0], road);
    road->quality = quality;
    return vector<string>{"OK QUALITY " + args[0] + " " + to_string(quality)};
}

vector<string> commandDel(State &state, const vector<string> &args) {
    if (!exactArgs(args, 1)) {
        return vector<string>{"ERR ARGS"};
    }
    if (!validId(args[0])) {
        return vector<string>{"ERR ID"};
    }
    Road *road = findRoad(state, args[0]);
    if (road == nullptr) {
        return vector<string>{"ERR NOTFOUND"};
    }
    record(state, "DEL", args[0], road);
    removeRoad(state, args[0]);
    return vector<string>{"OK DEL " + args[0]};
}

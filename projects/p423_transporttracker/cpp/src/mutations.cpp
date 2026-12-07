#include "app.hpp"

using namespace std;

static bool parse_add_fields(const vector<string> &args, int &capacity, int &xpos, int &ypos, int &fare) {
    if (!parse_int(args[3], 400, capacity) || capacity < 1) {
        return false;
    }
    if (!parse_int(args[4], 10000, xpos) || !parse_int(args[5], 10000, ypos)) {
        return false;
    }
    if (!parse_int(args[6], 50000, fare)) {
        return false;
    }
    return true;
}

string add_vehicle(Store &store, History &history, const vector<string> &args) {
    if (args.size() != 7) {
        return "ERR SYNTAX";
    }
    const string &identifier = args[0];
    if (!valid_id(identifier)) {
        return "ERR ID";
    }
    if (!valid_mode(args[1])) {
        return "ERR MODE";
    }
    if (!valid_line(args[2])) {
        return "ERR LINE";
    }
    int capacity = 0;
    int xpos = 0;
    int ypos = 0;
    int fare = 0;
    if (!parse_add_fields(args, capacity, xpos, ypos, fare)) {
        return "ERR ARG";
    }
    if (store.contains(identifier)) {
        return "ERR DUP_ID";
    }
    if (store.is_full()) {
        return "ERR CAPACITY";
    }
    Vehicle vehicle{identifier, args[1], args[2], capacity, xpos, ypos, fare};
    store.add(vehicle);
    history.record("ADD", &vehicle);
    return "OK ADD " + identifier;
}

static bool parse_update_fields(const vector<string> &args, int &capacity, int &xpos, int &ypos, int &fare) {
    if (!parse_int(args[1], 400, capacity) || capacity < 1) {
        return false;
    }
    if (!parse_int(args[2], 10000, xpos) || !parse_int(args[3], 10000, ypos)) {
        return false;
    }
    if (!parse_int(args[4], 50000, fare)) {
        return false;
    }
    return true;
}

string update_vehicle(Store &store, History &history, const vector<string> &args) {
    if (args.size() != 5) {
        return "ERR SYNTAX";
    }
    const string &identifier = args[0];
    if (!valid_id(identifier)) {
        return "ERR ID";
    }
    int capacity = 0;
    int xpos = 0;
    int ypos = 0;
    int fare = 0;
    if (!parse_update_fields(args, capacity, xpos, ypos, fare)) {
        return "ERR ARG";
    }
    Vehicle *current = store.get(identifier);
    if (current == nullptr) {
        return "ERR NOT_FOUND";
    }
    Vehicle previous = *current;
    current->capacity = capacity;
    current->x = xpos;
    current->y = ypos;
    current->fare = fare;
    store.replace(*current);
    history.record("UPDATE", &previous);
    return "OK UPDATE " + identifier;
}

string delete_vehicle(Store &store, History &history, const vector<string> &args) {
    if (args.size() != 1) {
        return "ERR SYNTAX";
    }
    const string &identifier = args[0];
    if (!valid_id(identifier)) {
        return "ERR ID";
    }
    Vehicle removed{};
    if (!store.remove(identifier, removed)) {
        return "ERR NOT_FOUND";
    }
    history.record("DEL", &removed);
    return "OK DEL " + identifier;
}

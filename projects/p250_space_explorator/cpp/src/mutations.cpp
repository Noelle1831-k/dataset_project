#include "app.hpp"

#include <iostream>


string command_add(Store &state, const vector<string> &tokens) {
    if (tokens.size() != 7) {
        return "ARG_COUNT";
    }
    string body_id = tokens[1];
    if (!valid_id(body_id)) {
        return "ID";
    }
    string name = tokens[2];
    if (!valid_name(name)) {
        return "NAME";
    }
    string body_type = tokens[3];
    if (!valid_type(body_type)) {
        return "TYPE";
    }
    int dist = 0;
    int radius = 0;
    int moons = 0;
    if (!parse_range(tokens[4], 0, 100000, dist)) {
        return "VALUE";
    }
    if (!parse_range(tokens[5], 0, 100000, radius)) {
        return "VALUE";
    }
    if (!parse_range(tokens[6], 0, 1000, moons)) {
        return "VALUE";
    }
    Body body = build_body(body_id, name, body_type, dist, radius, moons);
    if (!insert_body(state, body)) {
        return "DUP";
    }
    record_add(state, body_id);
    cout << "OK ADD " << body_id << "\n";
    return "";
}

string command_update(Store &state, const vector<string> &tokens) {
    if (tokens.size() != 4) {
        return "ARG_COUNT";
    }
    string body_id = tokens[1];
    if (!valid_id(body_id)) {
        return "ID";
    }
    Body *body = find_body(state, body_id);
    if (body == nullptr) {
        return "NOT_FOUND";
    }
    string field = tokens[2];
    if (!valid_field(field)) {
        return "FIELD";
    }
    string text = tokens[3];
    int number = 0;
    if (field == "name") {
        if (!valid_name(text)) {
            return "NAME";
        }
    } else if (field == "type") {
        if (!valid_type(text)) {
            return "TYPE";
        }
    } else {
        int low = 0;
        int high = 100000;
        if (field == "moons") {
            high = 1000;
        }
        if (!parse_range(text, low, high, number)) {
            return "VALUE";
        }
    }
    record_update(state, *body);
    if (field == "name") {
        body->name = text;
    } else if (field == "type") {
        body->type = text;
    } else if (field == "dist") {
        body->dist = number;
    } else if (field == "radius") {
        body->radius = number;
    } else {
        body->moons = number;
    }
    cout << "OK UPDATE " << body_id << "\n";
    return "";
}

string command_delete(Store &state, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return "ARG_COUNT";
    }
    string body_id = tokens[1];
    if (!valid_id(body_id)) {
        return "ID";
    }
    Body *body = find_body(state, body_id);
    if (body == nullptr) {
        return "NOT_FOUND";
    }
    record_delete(state, *body);
    remove_body(state, body_id);
    cout << "OK DELETE " << body_id << "\n";
    return "";
}

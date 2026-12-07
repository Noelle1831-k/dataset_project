#include "app.hpp"

using namespace std;

static bool geometry_fields(const vector<string> &tokens, size_t start,
                            int &lanes, int &length, int &speed,
                            string &error) {
    if (!parse_field(tokens[start], 1, 8, lanes, error)) {
        return false;
    }
    if (!parse_field(tokens[start + 1], 10, 100000, length, error)) {
        return false;
    }
    if (!parse_field(tokens[start + 2], 10, 160, speed, error)) {
        return false;
    }
    return true;
}

vector<string> mutate_add(Store &store, History &history,
                          const vector<string> &tokens) {
    if (tokens.size() != 6) {
        return vector<string>{"ERR SYNTAX"};
    }
    const string &sid = tokens[1];
    const string &name = tokens[2];
    if (!valid_id(sid) || !valid_name(name)) {
        return vector<string>{"ERR SYNTAX"};
    }
    int lanes = 0;
    int length = 0;
    int speed = 0;
    string error;
    if (!geometry_fields(tokens, 3, lanes, length, speed, error)) {
        return vector<string>{error};
    }
    if (store.has(sid)) {
        return vector<string>{"ERR DUP"};
    }
    if (store.count() >= 128) {
        return vector<string>{"ERR FULL"};
    }
    Segment segment(sid, name, lanes, length, speed);
    segment.refresh();
    history.record("ADD", store);
    store.add(segment);
    string line = "OK ADD " + sid + " " + to_string(segment.score)
        + " " + segment.status;
    return vector<string>{line};
}

vector<string> mutate_upd(Store &store, History &history,
                          const vector<string> &tokens) {
    if (tokens.size() != 5) {
        return vector<string>{"ERR SYNTAX"};
    }
    const string &sid = tokens[1];
    if (!valid_id(sid)) {
        return vector<string>{"ERR SYNTAX"};
    }
    Segment *segment = store.get(sid);
    if (segment == NULL) {
        return vector<string>{"ERR NOTFOUND"};
    }
    int lanes = 0;
    int length = 0;
    int speed = 0;
    string error;
    if (!geometry_fields(tokens, 2, lanes, length, speed, error)) {
        return vector<string>{error};
    }
    history.record("UPD", store);
    segment->lanes = lanes;
    segment->length = length;
    segment->speed = speed;
    segment->refresh();
    string line = "OK UPD " + sid + " " + to_string(segment->score)
        + " " + segment->status;
    return vector<string>{line};
}

vector<string> mutate_del(Store &store, History &history,
                          const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return vector<string>{"ERR SYNTAX"};
    }
    const string &sid = tokens[1];
    if (!valid_id(sid)) {
        return vector<string>{"ERR SYNTAX"};
    }
    if (!store.has(sid)) {
        return vector<string>{"ERR NOTFOUND"};
    }
    history.record("DEL", store);
    store.remove(sid);
    return vector<string>{"OK DEL " + sid};
}

vector<string> mutate_obs(Store &store, History &history,
                          const vector<string> &tokens) {
    if (tokens.size() != 5) {
        return vector<string>{"ERR SYNTAX"};
    }
    const string &sid = tokens[1];
    if (!valid_id(sid)) {
        return vector<string>{"ERR SYNTAX"};
    }
    Segment *segment = store.get(sid);
    if (segment == NULL) {
        return vector<string>{"ERR NOTFOUND"};
    }
    int volume = 0;
    int occupancy = 0;
    int incidents = 0;
    string error;
    if (!parse_field(tokens[2], 0, 120000, volume, error)) {
        return vector<string>{error};
    }
    if (!parse_field(tokens[3], 0, 10000, occupancy, error)) {
        return vector<string>{error};
    }
    if (!parse_field(tokens[4], 0, 5, incidents, error)) {
        return vector<string>{error};
    }
    history.record("OBS", store);
    segment->volume = volume;
    segment->occupancy = occupancy;
    segment->incidents = incidents;
    segment->refresh();
    string line = "OK OBS " + sid + " " + to_string(segment->score)
        + " " + segment->status + " " + to_string(segment->delay);
    return vector<string>{line};
}

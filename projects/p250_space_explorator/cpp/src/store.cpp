#include "app.hpp"

Body build_body(const string &body_id, const string &name, const string &body_type,
                int dist, int radius, int moons) {
    Body body;
    body.id = body_id;
    body.name = name;
    body.type = body_type;
    body.dist = dist;
    body.radius = radius;
    body.moons = moons;
    return body;
}

Body snapshot(const Body &body) {
    Body copy;
    copy.id = body.id;
    copy.name = body.name;
    copy.type = body.type;
    copy.dist = body.dist;
    copy.radius = body.radius;
    copy.moons = body.moons;
    return copy;
}

bool insert_body(Store &state, const Body &body) {
    if (state.bodies.find(body.id) != state.bodies.end()) {
        return false;
    }
    state.bodies[body.id] = body;
    return true;
}

Body *find_body(Store &state, const string &body_id) {
    map<string, Body>::iterator it = state.bodies.find(body_id);
    if (it == state.bodies.end()) {
        return nullptr;
    }
    return &(it->second);
}

bool remove_body(Store &state, const string &body_id) {
    return state.bodies.erase(body_id) > 0;
}

vector<string> sorted_ids(Store &state) {
    vector<string> ids;
    map<string, Body>::iterator it = state.bodies.begin();
    while (it != state.bodies.end()) {
        ids.push_back(it->first);
        it++;
    }
    return ids;
}

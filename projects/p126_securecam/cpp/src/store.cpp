#include "app.hpp"

const char *STATE_ALERT = "ALERT";
const char *STATE_WARN = "WARN";
const char *STATE_OK = "OK";

Camera::Camera() {
    tier = 0;
    bitrate = 0;
    retention = 0;
    active = 0;
    alerts = 0;
    warns = 0;
    sev_sum = 0;
}

Camera::Camera(const std::string &id, const std::string &zn, int tr, int br,
               int rt, int ac) {
    cid = id;
    zone = zn;
    tier = tr;
    bitrate = br;
    retention = rt;
    active = ac;
    alerts = 0;
    warns = 0;
    sev_sum = 0;
}

long long Camera::footprint() const {
    long long bits = static_cast<long long>(bitrate) * 86400;
    bits *= retention;
    return bits / 8;
}

State::State() {
    cams.clear();
    events.clear();
    history.clear();
}

int State::count() const {
    return static_cast<int>(cams.size());
}

bool State::add(const Camera &cam) {
    if (static_cast<int>(cams.size()) >= MAX_CAMS) {
        return false;
    }
    cams[cam.cid] = cam;
    return true;
}

bool State::drop(const std::string &cid) {
    std::map<std::string, Camera>::iterator it = cams.find(cid);
    if (it == cams.end()) {
        return false;
    }
    cams.erase(it);
    return true;
}

bool State::append_event(Camera &cam, int severity) {
    if (static_cast<int>(events.size()) >= MAX_EVENTS) {
        return false;
    }
    events.push_back(severity);
    cam.sev_sum += severity;
    if (severity >= 7) {
        cam.alerts += 1;
    } else {
        cam.warns += 1;
    }
    return true;
}

Snapshot State::snapshot() const {
    Snapshot snap;
    for (std::map<std::string, Camera>::const_iterator it = cams.begin();
         it != cams.end(); ++it) {
        snap.cams[it->first] = it->second;
    }
    snap.events = events;
    return snap;
}

void State::restore(const Snapshot &snap) {
    cams = snap.cams;
    events = snap.events;
}

std::string cam_state(const Camera &cam) {
    if (cam.alerts > 0) {
        return STATE_ALERT;
    }
    if (cam.warns > 0) {
        return STATE_WARN;
    }
    return STATE_OK;
}

Camera *find_cam(State &state, const std::string &cid) {
    std::map<std::string, Camera>::iterator it = state.cams.find(cid);
    if (it == state.cams.end()) {
        return nullptr;
    }
    return &it->second;
}

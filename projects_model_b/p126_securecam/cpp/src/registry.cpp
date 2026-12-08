#include "common.hpp"

using namespace std;

namespace engine {

Camera *Registry::find(const string &cid) {
    auto it = cameras.find(cid);
    return it == cameras.end() ? nullptr : &it->second;
}

const Camera *Registry::find(const string &cid) const {
    auto it = cameras.find(cid);
    return it == cameras.end() ? nullptr : &it->second;
}

void Registry::add(const Camera &camera) {
    cameras[camera.cid] = camera;
}

bool Registry::remove(const string &cid) {
    return cameras.erase(cid) > 0;
}

size_t Registry::size() const {
    return cameras.size();
}

vector<Camera> Registry::values() const {
    vector<Camera> result;
    for (const auto &item : cameras) {
        result.push_back(item.second);
    }
    return result;
}

StateCounts Registry::stateCounts() const {
    StateCounts counts;
    for (const auto &item : cameras) {
        if (item.second.status == STATUS_ONLINE) {
            counts.online += 1;
        } else if (item.second.status == STATUS_OFFLINE) {
            counts.offline += 1;
        } else {
            counts.tampered += 1;
        }
    }
    return counts;
}

Snapshot Registry::snapshot() const {
    Snapshot state;
    state.cameras = cameras;
    state.totalEvents = totalEvents;
    state.totalAlerts = totalAlerts;
    return state;
}

void Registry::restore(const Snapshot &snapshot) {
    cameras = snapshot.cameras;
    totalEvents = snapshot.totalEvents;
    totalAlerts = snapshot.totalAlerts;
}

} // namespace engine

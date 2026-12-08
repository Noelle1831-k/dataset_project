#include "common.hpp"

using namespace std;

namespace engine {
namespace srch {

bool cameraMatches(const Camera &camera, const bool hasZone,
                   const string &zone, const bool hasStatus,
                   const string &status, i64 minRisk) {
    if (hasZone && camera.zone != zone) {
        return false;
    }
    if (hasStatus && camera.status != status) {
        return false;
    }
    return dom::cameraRisk(camera) >= minRisk;
}

bool comesBefore(const Camera &left, const Camera &right,
                 const string &mode) {
    if (mode == "id") {
        return left.cid < right.cid;
    }
    if (mode == "events") {
        if (left.events != right.events) {
            return left.events > right.events;
        }
        return left.cid < right.cid;
    }
    i64 leftRisk = dom::cameraRisk(left);
    i64 rightRisk = dom::cameraRisk(right);
    if (leftRisk != rightRisk) {
        return leftRisk > rightRisk;
    }
    return left.cid < right.cid;
}

vector<Camera> selectCameras(const vector<Camera> &cameras, bool hasZone,
                             const string &zone, bool hasStatus,
                             const string &status, i64 minRisk,
                             const string &mode, int top) {
    vector<Camera> chosen;
    for (const Camera &camera : cameras) {
        if (cameraMatches(camera, hasZone, zone, hasStatus, status, minRisk)) {
            chosen.push_back(camera);
        }
    }
    stable_sort(chosen.begin(), chosen.end(),
                [&mode](const Camera &left, const Camera &right) {
                    return comesBefore(left, right, mode);
                });
    if (chosen.size() > static_cast<size_t>(top)) {
        chosen.resize(static_cast<size_t>(top));
    }
    return chosen;
}

} // namespace srch
} // namespace engine

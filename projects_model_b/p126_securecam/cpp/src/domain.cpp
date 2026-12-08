#include "common.hpp"

using namespace std;

namespace engine {
namespace dom {

namespace {

i64 statusPenalty(const string &status) {
    if (status == STATUS_OFFLINE) {
        return 40;
    }
    if (status == STATUS_TAMPERED) {
        return 120;
    }
    return 0;
}

i64 kindWeight(const string &kind) {
    if (kind == "TAMPER") {
        return 5;
    }
    if (kind == "ACCESS") {
        return 3;
    }
    if (kind == "NETWORK") {
        return 2;
    }
    return 1;
}

} // namespace

Camera buildCamera(const string &cid, const string &zone, int priority) {
    Camera camera;
    camera.cid = cid;
    camera.zone = zone;
    camera.priority = priority;
    camera.status = STATUS_ONLINE;
    camera.load = 0;
    camera.events = 0;
    camera.alerts = 0;
    return camera;
}

i64 cameraRisk(const Camera &camera) {
    i64 raw = camera.load + statusPenalty(camera.status);
    raw += static_cast<i64>(camera.priority - 1) * 3;
    return raw > MAX_RISK ? MAX_RISK : raw;
}

string normalizeStatus(const string &token) {
    string status = lex::upperAscii(token);
    if (status == STATUS_ONLINE || status == STATUS_OFFLINE ||
        status == STATUS_TAMPERED) {
        return status;
    }
    return "";
}

string normalizeKind(const string &token) {
    string kind = lex::upperAscii(token);
    if (kind == "MOTION" || kind == "NETWORK" || kind == "ACCESS" ||
        kind == "TAMPER") {
        return kind;
    }
    return "";
}

i64 eventDelta(i64 severity, const string &kind) {
    return severity * kindWeight(kind);
}

bool isHighRisk(const Camera &camera) {
    return cameraRisk(camera) >= ALERT_LEVEL;
}

} // namespace dom
} // namespace engine

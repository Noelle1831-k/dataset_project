#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
constexpr i64 MAX_RISK = 10000;
constexpr i64 AUTO_QUARANTINE = 8500;
constexpr i64 ALERT_RISK = 9000;
}  // namespace

Threat engine::make_threat(const string &id, const string &zone, i64 risk) {
    return Threat{id, zone, risk, 0, 0, false};
}

Threat engine::clone_threat(const Threat &item) {
    return Threat{item.id, item.zone, item.risk, item.threats,
                  item.scans, item.quarantined};
}

bool engine::state_valid(const Threat &item) {
    return item.risk >= 0 && item.risk <= MAX_RISK &&
           item.threats >= 0 && item.scans >= 0;
}

string engine::status_token(const Threat &item) {
    return item.quarantined ? "QUARANTINED" : "ACTIVE";
}

bool engine::quarantine_trigger(i64 risk) {
    return risk >= AUTO_QUARANTINE;
}

bool engine::alert_trigger(i64 risk) {
    return risk >= ALERT_RISK;
}

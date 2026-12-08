#include "common.hpp"

namespace engine {

const std::vector<std::string> CATEGORIES = {
    "AUTH", "NETWORK", "DATA", "MALWARE", "PRIVILEGE"};
const std::string STATUS_OPEN = "OPEN";
const std::string STATUS_TRIAGED = "TRIAGED";
const std::string STATUS_RESOLVED = "RESOLVED";
const std::string STATUS_SUPPRESSED = "SUPPRESSED";
const std::vector<std::string> STATUSES = {
    STATUS_OPEN, STATUS_TRIAGED, STATUS_RESOLVED, STATUS_SUPPRESSED};

i64 compute_score(i64 severity, i64 confidence) {
    return severity * 1000 + confidence / 20;
}

i64 alert_active(i64 severity, i64 confidence) {
    return (severity >= 4 && confidence >= 8000) ? 1 : 0;
}

bool valid_category(const std::string &category) {
    return std::find(CATEGORIES.begin(), CATEGORIES.end(), category) !=
           CATEGORIES.end();
}

bool valid_status(const std::string &status) {
    return std::find(STATUSES.begin(), STATUSES.end(), status) !=
           STATUSES.end();
}

bool valid_transition(const std::string &old_status,
                      const std::string &new_status) {
    if (old_status == STATUS_OPEN) {
        return new_status == STATUS_OPEN || new_status == STATUS_TRIAGED ||
               new_status == STATUS_SUPPRESSED;
    }
    if (old_status == STATUS_TRIAGED) {
        return new_status == STATUS_TRIAGED || new_status == STATUS_RESOLVED ||
               new_status == STATUS_SUPPRESSED;
    }
    if (old_status == STATUS_RESOLVED) {
        return new_status == STATUS_RESOLVED;
    }
    if (old_status == STATUS_SUPPRESSED) {
        return new_status == STATUS_SUPPRESSED;
    }
    return false;
}

Finding build_finding(const std::string &ident, const std::string &asset,
                      const std::string &category, i64 severity,
                      i64 confidence) {
    Finding finding;
    finding.ident = ident;
    finding.asset = asset;
    finding.category = category;
    finding.severity = severity;
    finding.confidence = confidence;
    finding.status = STATUS_OPEN;
    finding.score = compute_score(severity, confidence);
    finding.alert = alert_active(severity, confidence);
    finding.seq = 0;
    return finding;
}

}  // namespace engine

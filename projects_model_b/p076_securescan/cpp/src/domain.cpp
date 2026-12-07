#include "common.hpp"

using namespace std;

namespace engine {

int domWeight(const string &category) {
    if (category == "malware") {
        return 4;
    }
    if (category == "ransomware") {
        return 5;
    }
    if (category == "pup") {
        return 2;
    }
    if (category == "integrity") {
        return 3;
    }
    if (category == "suspicious") {
        return 2;
    }
    return 0;
}

i64 domThreat(i64 risk, const string &category) {
    return (risk * static_cast<i64>(domWeight(category)) * 2) / 5;
}

string domSeverity(i64 risk) {
    if (risk >= 800) {
        return "CRITICAL";
    }
    if (risk >= 600) {
        return "HIGH";
    }
    if (risk >= 400) {
        return "MEDIUM";
    }
    if (risk >= 100) {
        return "LOW";
    }
    return "CLEAN";
}

bool domAutoQuarantine(const Entity &entity) {
    bool hostile = entity.category == "malware" || entity.category == "ransomware";
    return hostile && entity.risk >= kQuarantineRisk;
}

bool domValidCategory(const string &category) {
    return domWeight(category) > 0;
}

bool domValidStatus(const string &status) {
    return status == "OPEN" || status == "QUARANTINED" ||
           status == "IGNORED" || status == "CLEARED";
}

Entity domNewEntity(const string &scanId, const string &target, i64 risk,
                    const string &category, i64 sizeKb,
                    const string &status) {
    Entity entity;
    entity.scanId = scanId;
    entity.target = target;
    entity.risk = risk;
    entity.category = category;
    entity.sizeKb = sizeKb;
    entity.status = status.empty() ? "OPEN" : status;
    return entity;
}

vector<string> domCategoryNames() {
    return {"integrity", "malware", "pup", "ransomware", "suspicious"};
}

}  // namespace engine

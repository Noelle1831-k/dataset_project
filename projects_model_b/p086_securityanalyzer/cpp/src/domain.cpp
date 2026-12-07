#include "common.hpp"

namespace engine {

i64 weight_of(const string &sev) {
    if (sev == "LOW") {
        return 20;
    }
    if (sev == "MED") {
        return 45;
    }
    if (sev == "HIGH") {
        return 75;
    }
    return 100;
}

bool is_severity(const string &sev) {
    return sev == "LOW" || sev == "MED" || sev == "HIGH" || sev == "CRIT";
}

i64 Finding::risk() const {
    return (cvss * weight_of(sev)) / 100;
}

vector<Finding> Asset::open_rows() const {
    vector<Finding> rows;
    for (const auto &pair : findings) {
        if (pair.second.open) {
            rows.push_back(pair.second);
        }
    }
    return rows;
}

i64 Asset::closed_count() const {
    return static_cast<i64>(findings.size()) - static_cast<i64>(open_rows().size());
}

i64 Asset::risk() const {
    i64 total = 0;
    for (const auto &pair : findings) {
        if (pair.second.open) {
            total += pair.second.risk();
        }
    }
    return total;
}

i64 Asset::posture() const {
    i64 risk = this->risk();
    return risk >= 100 ? 0 : 100 - risk;
}

string Asset::top_severity() const {
    string best;
    i64 best_weight = -1;
    for (const auto &pair : findings) {
        if (!pair.second.open) {
            continue;
        }
        i64 weight = weight_of(pair.second.sev);
        if (weight > best_weight) {
            best_weight = weight;
            best = pair.second.sev;
        }
    }
    if (best.empty()) {
        return "NONE";
    }
    return best;
}

}  // namespace engine

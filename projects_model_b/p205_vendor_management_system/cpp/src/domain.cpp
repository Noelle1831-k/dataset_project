#include "common.hpp"

using namespace std;
using namespace engine;
using namespace engine::domain;

Vendor::Vendor() : status(STATUS_ACTIVE), tier(1), spend(0), seq(0) {}

i64 Vendor::perf() const {
    if (scores.empty()) {
        return 0;
    }
    i64 total = 0;
    for (size_t index = 0; index < scores.size(); ++index) {
        total += scores[index];
    }
    return total / static_cast<i64>(scores.size());
}

i64 Vendor::risk() const {
    i64 spendIndex = spend / 50000;
    if (spendIndex > 30) {
        spendIndex = 30;
    }
    i64 penalty = (static_cast<i64>(SCORE_MAX) - perf()) / 4;
    i64 raw = static_cast<i64>(tierRisk(tier)) + spendIndex + penalty;
    if (raw > 100) {
        return 100;
    }
    return raw;
}

int domain::tierRisk(int tier) {
    switch (tier) {
        case 1:
            return 5;
        case 2:
            return 12;
        case 3:
            return 20;
        case 4:
            return 30;
        default:
            return 0;
    }
}

bool domain::validStatus(const string &text) {
    return text == STATUS_ACTIVE || text == STATUS_PROBATION || text == STATUS_SUSPENDED;
}

int domain::statusRank(const string &status) {
    if (status == STATUS_ACTIVE) {
        return 0;
    }
    if (status == STATUS_PROBATION) {
        return 1;
    }
    return 2;
}

bool domain::ratingBlocked(const string &status) {
    return status == STATUS_SUSPENDED;
}

string domain::nextStatus(const string &current, int score, i64 spend, const vector<int> &scores) {
    int lowCount = 0;
    for (size_t index = 0; index < scores.size(); ++index) {
        if (scores[index] < 40) {
            lowCount += 1;
        }
    }
    if (lowCount >= 2 && spend >= 100000) {
        return STATUS_SUSPENDED;
    }
    if (score < 40) {
        return STATUS_PROBATION;
    }
    if (current == STATUS_PROBATION && score >= 60) {
        return STATUS_ACTIVE;
    }
    return current;
}

bool domain::isUpdateField(const string &key) {
    return key == "name" || key == "tier" || key == "category" || key == "spend"
        || key == "status" || key == "reason";
}

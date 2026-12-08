#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const i64 kDistMin = 1;
const i64 kDistMax = 1000000;
const i64 kDurMin = 1;
const i64 kDurMax = 100000;
const i64 kCostMin = 0;
const i64 kCostMax = 10000000;
const i64 kScoreCap = 10000;

const vector<string> kModes = {"BUS", "TRAIN", "CAR", "WALK", "BIKE"};

const unordered_map<string, string> kModeClass = {
    {"BUS", "PUBLIC"},
    {"TRAIN", "PUBLIC"},
    {"CAR", "PRIVATE"},
    {"WALK", "ACTIVE"},
    {"BIKE", "ACTIVE"},
};

}  // namespace

const vector<string> &engine::domModes() {
    return kModes;
}

bool engine::domValidMode(const string &mode) {
    return find(kModes.begin(), kModes.end(), mode) != kModes.end();
}

i64 engine::domEfficiency(const Route &route) {
    i64 denom = route.dur_min * 1000 + route.cost_cents * 10 + 1;
    i64 raw = (route.dist_m * 10000) / denom;
    if (raw > kScoreCap) {
        return kScoreCap;
    }
    return raw;
}

bool engine::domInvariant(const Route &route) {
    if (!domValidMode(route.mode)) {
        return false;
    }
    if (route.dist_m < kDistMin || route.dist_m > kDistMax) {
        return false;
    }
    if (route.dur_min < kDurMin || route.dur_min > kDurMax) {
        return false;
    }
    if (route.cost_cents < kCostMin || route.cost_cents > kCostMax) {
        return false;
    }
    return true;
}

bool engine::domFieldBounds(const string &field, i64 &low, i64 &high) {
    if (field == "dist") {
        low = kDistMin;
        high = kDistMax;
        return true;
    }
    if (field == "dur") {
        low = kDurMin;
        high = kDurMax;
        return true;
    }
    if (field == "cost") {
        low = kCostMin;
        high = kCostMax;
        return true;
    }
    return false;
}

Route engine::domBuild(const ValueSet &values) {
    Route route;
    route.rid = textValue(values, "id");
    route.mode = textValue(values, "mode");
    route.dist_m = numValue(values, "dist");
    route.dur_min = numValue(values, "dur");
    route.cost_cents = numValue(values, "cost");
    return route;
}

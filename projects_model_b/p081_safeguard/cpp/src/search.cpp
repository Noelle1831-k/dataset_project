#include "common.hpp"

using namespace std;

namespace engine {

namespace {

bool matchesQuery(const Device &device, const RankQuery &query) {
    if (query.hasType && device.devType != query.type) {
        return false;
    }
    if (query.hasMin && device.posture < query.minPosture) {
        return false;
    }
    if (query.hasMax && device.risk > query.maxRisk) {
        return false;
    }
    return true;
}

bool rowLess(const Device &left, const Device &right) {
    if (left.risk != right.risk) {
        return left.risk > right.risk;
    }
    if (left.threats != right.threats) {
        return left.threats > right.threats;
    }
    return left.devId < right.devId;
}

}  // namespace

bool parseRankBounds(const Fields &fields, RankQuery &query, string &err) {
    if (fields.has("type")) {
        string type = fields.get("type");
        if (!isDeviceType(type)) {
            err = "ARG";
            return false;
        }
        query.hasType = true;
        query.type = type;
    }
    if (fields.has("minposture")) {
        i64 value = 0;
        if (!decodeInt(fields.get("minposture"), value)) {
            err = "ARG";
            return false;
        }
        if (value > POSTURE_MAX) {
            err = "RANGE";
            return false;
        }
        query.hasMin = true;
        query.minPosture = value;
    }
    if (fields.has("maxrisk")) {
        i64 value = 0;
        if (!decodeInt(fields.get("maxrisk"), value)) {
            err = "ARG";
            return false;
        }
        if (value > RISK_MAX) {
            err = "RANGE";
            return false;
        }
        query.hasMax = true;
        query.maxRisk = value;
    }
    if (fields.has("k")) {
        i64 value = 0;
        if (!decodeInt(fields.get("k"), value)) {
            err = "ARG";
            return false;
        }
        if (value < 1 || value > RANK_MAX_K) {
            err = "RANGE";
            return false;
        }
        query.k = value;
    }
    return true;
}

bool searchRank(const vector<Device> &devices, const RankQuery &query,
                vector<Device> &rows, i64 &total) {
    vector<Device> matched;
    for (const Device &device : devices) {
        if (matchesQuery(device, query)) {
            matched.push_back(device);
        }
    }
    total = static_cast<i64>(matched.size());
    std::sort(matched.begin(), matched.end(), rowLess);
    rows.clear();
    for (i64 index = 0; index < query.k && index < total; index += 1) {
        rows.push_back(matched[static_cast<size_t>(index)]);
    }
    return true;
}

vector<string> renderRank(const vector<Device> &rows, i64 total) {
    if (rows.empty()) {
        return vector<string>{"RANK EMPTY"};
    }
    vector<string> lines;
    i64 position = 1;
    for (const Device &device : rows) {
        lines.push_back("RANK " + to_string(position) + " id=" + device.devId +
                        " risk=" + to_string(device.risk) +
                        " threats=" + to_string(device.threats) +
                        " posture=" + to_string(device.posture));
        position += 1;
    }
    lines.push_back("RANK TOTAL " + to_string(total));
    return lines;
}

}  // namespace engine

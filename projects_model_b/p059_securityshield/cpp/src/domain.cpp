#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
const vector<string> KINDS = {"camera", "sensor", "gateway", "hub", "thermostat"};
const vector<string> STATUSES = {"active", "quarantined", "offline"};

bool contains(const vector<string>& values, const string& token) {
    return find(values.begin(), values.end(), token) != values.end();
}
}  // namespace

string engine::validateId(const string& token) {
    if (token.empty() || token.size() > 16) {
        throw CommandError("BAD_ID");
    }
    for (char ch : token) {
        const bool lower = ch >= 'a' && ch <= 'z';
        const bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_' && ch != '-') {
            throw CommandError("BAD_ID");
        }
    }
    return token;
}

string engine::validateKind(const string& token) {
    if (!contains(KINDS, token)) {
        throw CommandError("BAD_KIND");
    }
    return token;
}

string engine::validateStatus(const string& token) {
    if (!contains(STATUSES, token)) {
        throw CommandError("BAD_STATUS");
    }
    return token;
}

i64 engine::validateScore(const string& token) {
    return decodeInteger(token, 0, MAX_SCORE, "BAD_SCORE");
}

Device engine::buildDevice(const string& id, const string& kind, i64 score) {
    Device device;
    device.id = id;
    device.kind = kind;
    device.score = score;
    device.status = "active";
    device.risk = 0;
    device.scans = 0;
    return device;
}

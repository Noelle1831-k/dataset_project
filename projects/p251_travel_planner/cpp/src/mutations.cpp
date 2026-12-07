#include "app.hpp"

namespace tp {

static const long long DIST_MIN = 1;
static const long long DIST_MAX = 100000;
static const long long COST_MIN = 0;
static const long long COST_MAX = 100000000;
static const long long MINS_MIN = 1;
static const long long MINS_MAX = 1000000;
static const long long TRAFFIC_MIN = 0;
static const long long TRAFFIC_MAX = 10000;

static std::vector<std::string> fail(const std::string &code) {
    std::vector<std::string> out;
    out.push_back(code);
    return out;
}

static bool checkInt(const std::string &token, long long low, long long high,
                     long long &value, std::string &code) {
    if (!parseInteger(token, value)) {
        code = "ERR SYNTAX";
        return false;
    }
    if (value < low || value > high) {
        code = "ERR RANGE";
        return false;
    }
    return true;
}

std::vector<std::string> cmdAdd(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 8) {
        return fail("ERR ARGS");
    }
    const std::string &legId = args[0];
    const std::string &src = args[1];
    const std::string &dst = args[2];
    if (!validName(legId) || !validName(src) || !validName(dst)) {
        return fail("ERR SYNTAX");
    }
    std::string mode;
    if (!parseMode(args[3], mode)) {
        return fail("ERR SYNTAX");
    }
    if (src == dst) {
        return fail("ERR RANGE");
    }
    long long dist = 0;
    long long cost = 0;
    long long mins = 0;
    long long traffic = 0;
    std::string code;
    if (!checkInt(args[4], DIST_MIN, DIST_MAX, dist, code)) {
        return fail(code);
    }
    if (!checkInt(args[5], COST_MIN, COST_MAX, cost, code)) {
        return fail(code);
    }
    if (!checkInt(args[6], MINS_MIN, MINS_MAX, mins, code)) {
        return fail(code);
    }
    if (!checkInt(args[7], TRAFFIC_MIN, TRAFFIC_MAX, traffic, code)) {
        return fail(code);
    }
    if (hasLeg(store, legId)) {
        return fail("ERR DUP_ID");
    }
    Leg leg;
    leg.id = legId;
    leg.src = src;
    leg.dst = dst;
    leg.mode = mode;
    leg.dist = dist;
    leg.cost = cost;
    leg.mins = mins;
    leg.traffic = traffic;
    putLeg(store, leg);
    record(store, "ADD", NULL, &leg);
    std::vector<std::string> out;
    out.push_back("OK ADD " + legId);
    return out;
}

std::vector<std::string> cmdUpdate(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return fail("ERR ARGS");
    }
    const std::string &legId = args[0];
    const std::string &field = args[1];
    const std::string &token = args[2];
    if (!validName(legId)) {
        return fail("ERR SYNTAX");
    }
    if (field != "MODE" && field != "DIST" && field != "COST" &&
        field != "MINS" && field != "TRAFFIC") {
        return fail("ERR FIELD");
    }
    Leg *found = getLeg(store, legId);
    if (found == NULL) {
        return fail("ERR NOT_FOUND");
    }
    Leg current = *found;
    Leg updated = current;
    if (field == "MODE") {
        std::string mode;
        if (!parseMode(token, mode)) {
            return fail("ERR SYNTAX");
        }
        updated.mode = mode;
    } else {
        long long low = DIST_MIN;
        long long high = DIST_MAX;
        if (field == "COST") {
            low = COST_MIN;
            high = COST_MAX;
        } else if (field == "MINS") {
            low = MINS_MIN;
            high = MINS_MAX;
        } else if (field == "TRAFFIC") {
            low = TRAFFIC_MIN;
            high = TRAFFIC_MAX;
        }
        long long value = 0;
        std::string code;
        if (!checkInt(token, low, high, value, code)) {
            return fail(code);
        }
        if (field == "DIST") {
            updated.dist = value;
        } else if (field == "COST") {
            updated.cost = value;
        } else if (field == "MINS") {
            updated.mins = value;
        } else {
            updated.traffic = value;
        }
    }
    putLeg(store, updated);
    record(store, "UPD", &current, &updated);
    std::vector<std::string> out;
    out.push_back("OK UPD " + legId);
    return out;
}

std::vector<std::string> cmdDelete(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return fail("ERR ARGS");
    }
    const std::string &legId = args[0];
    if (!validName(legId)) {
        return fail("ERR SYNTAX");
    }
    Leg *found = getLeg(store, legId);
    if (found == NULL) {
        return fail("ERR NOT_FOUND");
    }
    Leg current = *found;
    dropLeg(store, legId);
    record(store, "DEL", &current, NULL);
    std::vector<std::string> out;
    out.push_back("OK DEL " + legId);
    return out;
}

}  // namespace tp

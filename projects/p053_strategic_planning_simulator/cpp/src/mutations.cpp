#include "app.hpp"

static long long parseNum(const std::string &text, bool &ok) {
    long long value = 0;
    ok = parseInteger(text, value);
    return value;
}

std::string opAdd(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 5 && args.size() != 6) {
        return "ERR ARG";
    }
    std::string uid = args[0];
    std::string name = args[1];
    std::string kind = args[2];
    std::string want = "ACTIVE";
    if (args.size() == 6) {
        want = args[5];
        if (want != "ACTIVE" && want != "RESERVE") {
            return "ERR ARG";
        }
    }
    if (uid.empty() || uid.size() > 16 || !isAlphaNum(uid)) {
        return "ERR ARG";
    }
    if (name.empty() || name.size() > 16 || !isAlphaNum(name)) {
        return "ERR ARG";
    }
    if (!kindOk(kind)) {
        return "ERR ARG";
    }
    bool ok_power = false;
    bool ok_cost = false;
    long long power = parseNum(args[3], ok_power);
    long long cost = parseNum(args[4], ok_cost);
    if (!ok_power || !ok_cost) {
        return "ERR ARG";
    }
    if (!inRange(power, 0, 1000) || !inRange(cost, 0, 1000000)) {
        return "ERR RANGE";
    }
    if (store.has(uid)) {
        return "ERR DUP";
    }
    if (cost > store.budget) {
        return "ERR BUDGET";
    }
    store.budget -= cost;
    Unit unit;
    unit.uid = uid;
    unit.name = name;
    unit.kind = kind;
    unit.status = want;
    unit.power = power;
    unit.cost = cost;
    store.add(unit);
    return "OK ADD " + uid;
}

std::string opUpdate(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR ARG";
    }
    bool ok_power = false;
    bool ok_cost = false;
    long long power = parseNum(args[1], ok_power);
    long long cost = parseNum(args[2], ok_cost);
    if (!ok_power || !ok_cost) {
        return "ERR ARG";
    }
    if (!inRange(power, 0, 1000) || !inRange(cost, 0, 1000000)) {
        return "ERR RANGE";
    }
    Unit *unit = store.get(args[0]);
    if (unit == NULL) {
        return "ERR NOENT";
    }
    if (unit->status == "RETIRED") {
        return "ERR STATE";
    }
    long long delta = cost - unit->cost;
    if (delta > store.budget) {
        return "ERR BUDGET";
    }
    store.budget -= delta;
    unit->power = power;
    unit->cost = cost;
    return "OK UPDATE " + unit->uid;
}

std::string opDelete(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARG";
    }
    Unit *unit = store.get(args[0]);
    if (unit == NULL) {
        return "ERR NOENT";
    }
    std::string uid = unit->uid;
    long long refund = unit->cost;
    store.remove(uid);
    store.budget += refund;
    return "OK DEL " + uid;
}

long long advance(Store &store) {
    long long retired = 0;
    std::vector<std::string> keys = store.ids();
    for (size_t i = 0; i < keys.size(); i += 1) {
        Unit *unit = store.get(keys[i]);
        if (unit->status == "ACTIVE") {
            if (unit->power < 1000) {
                unit->power += 1;
            }
        } else if (unit->status == "RESERVE") {
            if (store.tick % 2 == 0) {
                if (unit->power < 1000) {
                    unit->power += 1;
                }
            } else if (store.budget >= 1) {
                store.budget -= 1;
            } else {
                store.budget = 0;
                unit->status = "RETIRED";
                unit->power = 0;
                retired += 1;
            }
        }
    }
    return retired;
}

std::string opStep(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARG";
    }
    bool ok = false;
    long long step = parseNum(args[0], ok);
    if (!ok) {
        return "ERR ARG";
    }
    if (!inRange(step, 1, 1000)) {
        return "ERR RANGE";
    }
    long long retired = 0;
    for (long long i = 0; i < step; i += 1) {
        store.tick += 1;
        retired += advance(store);
    }
    return "OK STEP " + std::to_string(step) + " " + std::to_string(retired);
}

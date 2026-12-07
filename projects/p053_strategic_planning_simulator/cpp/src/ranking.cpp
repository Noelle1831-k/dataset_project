#include "app.hpp"

bool rankLess(const Unit &a, const Unit &b) {
    if (a.power != b.power) {
        return a.power > b.power;
    }
    if (a.cost != b.cost) {
        return a.cost < b.cost;
    }
    return a.uid < b.uid;
}

long long bestPower(const std::vector<Unit> &units) {
    long long best = 0;
    bool seen = false;
    for (size_t i = 0; i < units.size(); i += 1) {
        if (units[i].status != "ACTIVE") {
            continue;
        }
        if (!seen) {
            best = units[i].power;
            seen = true;
        } else if (units[i].power > best) {
            best = units[i].power;
        }
    }
    return best;
}

std::vector<std::string> opTop(Store &store, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (args.size() != 1) {
        lines.push_back("ERR ARG");
        return lines;
    }
    bool ok = false;
    long long k = 0;
    if (!parseInteger(args[0], k)) {
        lines.push_back("ERR ARG");
        return lines;
    }
    (void)ok;
    if (!inRange(k, 1, 1000)) {
        lines.push_back("ERR RANGE");
        return lines;
    }
    std::vector<Unit> rows;
    std::vector<std::string> keys = store.ids();
    for (size_t i = 0; i < keys.size(); i += 1) {
        Unit *unit = store.get(keys[i]);
        if (unit->status != "ACTIVE") {
            continue;
        }
        rows.push_back(*unit);
    }
    std::sort(rows.begin(), rows.end(), rankLess);
    if (rows.empty()) {
        lines.push_back("EMPTY");
        return lines;
    }
    long long limit = k;
    if (limit > static_cast<long long>(rows.size())) {
        limit = static_cast<long long>(rows.size());
    }
    long long pos = 1;
    while (pos <= limit) {
        const Unit &unit = rows[static_cast<size_t>(pos - 1)];
        lines.push_back("RANK " + std::to_string(pos) + " " + unit.uid + " " + std::to_string(unit.power));
        pos += 1;
    }
    return lines;
}

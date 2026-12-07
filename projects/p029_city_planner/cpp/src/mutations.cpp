#include "app.hpp"

namespace city {

string doBuild(City &c, const vector<string> &args) {
    if (args.size() < 3 || args.size() > 4) {
        return formatErr("ARGS");
    }
    int type = parseType(args[0]);
    if (type < 0) {
        return formatErr("TYPE");
    }
    int x = 0;
    int y = 0;
    if (!parseIntStrict(args[1], x) || !parseIntStrict(args[2], y)) {
        return formatErr("ARGS");
    }
    int level = 1;
    if (args.size() == 4 && !parseIntStrict(args[3], level)) {
        return formatErr("ARGS");
    }
    if (!inRange(x, 0, c.w - 1) || !inRange(y, 0, c.h - 1)) {
        return formatErr("RANGE");
    }
    if (!inRange(level, 1, MAX_LEVEL)) {
        return formatErr("RANGE");
    }
    if (type == TYPE_ROAD && level != 1) {
        return formatErr("LEVEL");
    }
    if (cellAt(c, x, y) != 0) {
        return formatErr("OCCUPIED");
    }
    if (static_cast<int>(c.buildings.size()) >= MAX_BUILDINGS) {
        return formatErr("CAP");
    }
    long long cost = static_cast<long long>(COST[type]) * level;
    if (c.budget < cost) {
        return formatErr("BUDGET");
    }
    c.budget = c.budget - cost;
    if (!placeBuilding(c, type, x, y, level)) {
        return formatErr("CAP");
    }
    vector<string> fields;
    fields.push_back("OK");
    fields.push_back(to_string(c.buildings.back().id));
    fields.push_back(to_string(cost));
    fields.push_back(to_string(c.budget));
    return joinFields(fields);
}

string doUpgrade(City &c, const vector<string> &args) {
    if (args.size() != 1) {
        return formatErr("ARGS");
    }
    int bid = 0;
    if (!parseIntStrict(args[0], bid)) {
        return formatErr("ARGS");
    }
    Building *item = findBuilding(c, bid);
    if (item == nullptr) {
        return formatErr("NOENT");
    }
    if (item->type == TYPE_ROAD || item->level >= MAX_LEVEL) {
        return formatErr("LEVEL");
    }
    int nextLevel = item->level + 1;
    long long cost = static_cast<long long>(COST[item->type]) * nextLevel;
    if (c.budget < cost) {
        return formatErr("BUDGET");
    }
    c.budget = c.budget - cost;
    item->level = nextLevel;
    vector<string> fields;
    fields.push_back("OK");
    fields.push_back(to_string(bid));
    fields.push_back(to_string(nextLevel));
    fields.push_back(to_string(cost));
    fields.push_back(to_string(c.budget));
    return joinFields(fields);
}

string doDemolish(City &c, const vector<string> &args) {
    if (args.size() != 1) {
        return formatErr("ARGS");
    }
    int bid = 0;
    if (!parseIntStrict(args[0], bid)) {
        return formatErr("ARGS");
    }
    Building *item = findBuilding(c, bid);
    if (item == nullptr) {
        return formatErr("NOENT");
    }
    long long cost = static_cast<long long>(COST[item->type]) * item->level;
    long long refund = cost / 2;
    c.budget = c.budget + refund;
    removeBuilding(c, bid);
    vector<string> fields;
    fields.push_back("OK");
    fields.push_back(to_string(bid));
    fields.push_back(to_string(refund));
    fields.push_back(to_string(c.budget));
    return joinFields(fields);
}

string formatTick(const City &c, const Metrics &m, long long net) {
    vector<string> fields;
    fields.push_back("TICK");
    fields.push_back(to_string(c.tick));
    fields.push_back("POP");
    fields.push_back(to_string(m.pop));
    fields.push_back("JOBS");
    fields.push_back(to_string(m.jobs));
    fields.push_back("EMP");
    fields.push_back(to_string(m.emp));
    fields.push_back("HAP");
    fields.push_back(to_string(m.happy));
    fields.push_back("REV");
    fields.push_back(to_string(m.rev));
    fields.push_back("UPK");
    fields.push_back(to_string(m.upk));
    fields.push_back("NET");
    fields.push_back(to_string(net));
    fields.push_back("BUDGET");
    fields.push_back(to_string(c.budget));
    return joinFields(fields);
}

string doStep(City &c, const vector<string> &args) {
    if (args.size() > 1) {
        return formatErr("ARGS");
    }
    int count = 1;
    if (args.size() == 1) {
        if (!parseIntStrict(args[0], count)) {
            return formatErr("ARGS");
        }
        if (!inRange(count, 1, 1000)) {
            return formatErr("RANGE");
        }
    }
    string line = "";
    for (int round = 0; round < count; round = round + 1) {
        vector<int> dist = roadDistances(c);
        Metrics m = computeMetrics(c, dist);
        long long net = m.rev - m.upk;
        c.budget = c.budget + net;
        if (c.budget < 0) {
            c.budget = 0;
        }
        c.totalRev = c.totalRev + m.rev;
        c.totalUpk = c.totalUpk + m.upk;
        c.tick = c.tick + 1;
        line = formatTick(c, m, net);
    }
    return line;
}

bool doInit(const vector<string> &args, City &city, string &text) {
    if (args.size() != 4) {
        text = formatErr("ARGS");
        return false;
    }
    int w = 0;
    int h = 0;
    int budget = 0;
    int tax = 0;
    bool parsed = parseIntStrict(args[0], w) && parseIntStrict(args[1], h);
    parsed = parsed && parseIntStrict(args[2], budget) && parseIntStrict(args[3], tax);
    if (!parsed) {
        text = formatErr("ARGS");
        return false;
    }
    if (!inRange(w, 1, MAX_DIM) || !inRange(h, 1, MAX_DIM)) {
        text = formatErr("RANGE");
        return false;
    }
    if (!inRange(budget, 0, MAX_BUDGET) || !inRange(tax, 0, 10000)) {
        text = formatErr("RANGE");
        return false;
    }
    city = makeCity(w, h, budget, tax);
    vector<string> fields;
    fields.push_back("OK");
    fields.push_back(to_string(w));
    fields.push_back(to_string(h));
    fields.push_back(to_string(budget));
    fields.push_back(to_string(tax));
    text = joinFields(fields);
    return true;
}

}  // namespace city

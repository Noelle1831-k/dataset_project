#include "app.hpp"

#include <algorithm>

namespace tp {

static long long effMins(const Leg &leg) {
    return (leg.mins * (10000 + leg.traffic)) / 10000;
}

static void weightsFor(const std::string &pref, long long &weightMin, long long &weightCost) {
    if (pref == "FAST") {
        weightMin = 1000;
        weightCost = 1;
    } else if (pref == "CHEAP") {
        weightMin = 1;
        weightCost = 1000;
    } else {
        weightMin = 100;
        weightCost = 10;
    }
}

static bool checkBudget(const std::string &token, long long &value, std::string &code) {
    if (!parseInteger(token, value)) {
        code = "ERR SYNTAX";
        return false;
    }
    if (value < 0 || value > 100000000) {
        code = "ERR RANGE";
        return false;
    }
    return true;
}

static Route evaluate(const std::vector<Leg> &route, const std::string &pref, long long order) {
    Route item;
    item.mins = 0;
    item.cost = 0;
    item.order = order;
    item.path = route[0].src;
    item.ids.clear();
    for (size_t i = 0; i < route.size(); i += 1) {
        const Leg &leg = route[i];
        item.mins += effMins(leg);
        item.cost += leg.cost;
        item.path += ">" + leg.dst;
        if (i > 0) {
            item.ids += ",";
        }
        item.ids += leg.id;
    }
    long long weightMin = 0;
    long long weightCost = 0;
    weightsFor(pref, weightMin, weightCost);
    item.score = weightMin * item.mins + weightCost * (item.cost / 100);
    return item;
}

static bool routeLess(const Route &a, const Route &b) {
    if (a.score != b.score) {
        return a.score < b.score;
    }
    if (a.mins != b.mins) {
        return a.mins < b.mins;
    }
    if (a.cost != b.cost) {
        return a.cost < b.cost;
    }
    if (a.path != b.path) {
        return a.path < b.path;
    }
    return a.order < b.order;
}

std::vector<Route> ranked(Store &store, const std::string &src,
                          const std::string &dst, long long budget,
                          const std::string &pref) {
    std::vector<Route> items;
    std::vector<Leg> legs = allSorted(store);
    long long order = 0;
    for (size_t i = 0; i < legs.size(); i += 1) {
        const Leg &first = legs[i];
        if (first.src != src) {
            continue;
        }
        if (first.dst == dst) {
            if (first.cost <= budget) {
                std::vector<Leg> route;
                route.push_back(first);
                items.push_back(evaluate(route, pref, order));
                order += 1;
            }
            continue;
        }
        if (first.dst == src) {
            continue;
        }
        for (size_t j = 0; j < legs.size(); j += 1) {
            const Leg &second = legs[j];
            if (second.id == first.id) {
                continue;
            }
            if (second.src != first.dst) {
                continue;
            }
            if (second.dst != dst) {
                continue;
            }
            if (first.cost + second.cost <= budget) {
                std::vector<Leg> route;
                route.push_back(first);
                route.push_back(second);
                items.push_back(evaluate(route, pref, order));
                order += 1;
            }
        }
    }
    std::sort(items.begin(), items.end(), routeLess);
    return items;
}

static bool readTarget(const std::vector<std::string> &args,
                       std::string &src, std::string &dst, std::string &code) {
    src = args[0];
    dst = args[1];
    if (!validName(src) || !validName(dst)) {
        code = "ERR SYNTAX";
        return false;
    }
    if (src == dst) {
        code = "ERR RANGE";
        return false;
    }
    return true;
}

std::vector<std::string> cmdPlan(Store &store, const std::vector<std::string> &args) {
    std::vector<std::string> out;
    if (args.size() != 4) {
        out.push_back("ERR ARGS");
        return out;
    }
    std::string src;
    std::string dst;
    std::string code;
    if (!readTarget(args, src, dst, code)) {
        out.push_back(code);
        return out;
    }
    long long budget = 0;
    if (!checkBudget(args[2], budget, code)) {
        out.push_back(code);
        return out;
    }
    std::string pref;
    if (!parsePref(args[3], pref)) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    std::vector<Route> items = ranked(store, src, dst, budget, pref);
    if (items.empty()) {
        out.push_back("ERR NO_ROUTE");
        return out;
    }
    const Route &best = items[0];
    out.push_back("OK " + std::to_string(best.mins) + " " + std::to_string(best.cost) +
                  " " + std::to_string(best.score) + " " + best.path + " " + best.ids);
    return out;
}

std::vector<std::string> cmdRank(Store &store, const std::vector<std::string> &args) {
    std::vector<std::string> out;
    if (args.size() != 5) {
        out.push_back("ERR ARGS");
        return out;
    }
    std::string src;
    std::string dst;
    std::string code;
    if (!readTarget(args, src, dst, code)) {
        out.push_back(code);
        return out;
    }
    long long budget = 0;
    if (!checkBudget(args[2], budget, code)) {
        out.push_back(code);
        return out;
    }
    std::string pref;
    if (!parsePref(args[3], pref)) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    long long k = 0;
    if (!checkBudget(args[4], k, code)) {
        out.push_back(code);
        return out;
    }
    if (k < 1 || k > 10) {
        out.push_back("ERR RANGE");
        return out;
    }
    std::vector<Route> items = ranked(store, src, dst, budget, pref);
    if (items.empty()) {
        out.push_back("ERR NO_ROUTE");
        return out;
    }
    size_t limit = static_cast<size_t>(k);
    if (limit > items.size()) {
        limit = items.size();
    }
    out.push_back("OK " + std::to_string(limit));
    for (size_t i = 0; i < limit; i += 1) {
        const Route &item = items[i];
        out.push_back(std::to_string(i + 1) + " " + std::to_string(item.mins) + " " +
                      std::to_string(item.cost) + " " + std::to_string(item.score) + " " +
                      item.path + " " + item.ids);
    }
    return out;
}

}  // namespace tp

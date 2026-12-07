#include "app.hpp"

#include <algorithm>

using namespace std;

string formatHero(const Hero &hero) {
    return hero.hid + " " + hero.role + " " + to_string(hero.atk) + " " +
           to_string(hero.dfn) + " " + to_string(hero.util) + " " + hero.name;
}

static vector<string> listing(const vector<Hero> &arr) {
    vector<string> lines;
    lines.push_back("LIST " + to_string(arr.size()));
    for (size_t i = 0; i < arr.size(); i += 1) {
        lines.push_back(formatHero(arr[i]));
    }
    return lines;
}

static vector<string> queryRole(Store &store, const string &role) {
    vector<Hero> arr = sortedHeroes(store);
    vector<Hero> keep;
    for (size_t i = 0; i < arr.size(); i += 1) {
        if (arr[i].role == role) {
            keep.push_back(arr[i]);
        }
    }
    return listing(keep);
}

static vector<string> queryRange(Store &store, int low, int high) {
    vector<Hero> arr = sortedHeroes(store);
    vector<Hero> keep;
    for (size_t i = 0; i < arr.size(); i += 1) {
        int total = heroTotal(arr[i]);
        if (total >= low && total <= high) {
            keep.push_back(arr[i]);
        }
    }
    return listing(keep);
}

static vector<string> queryTop(Store &store, int k, const string &metric) {
    vector<Hero> arr = sortedHeroes(store);
    sort(arr.begin(), arr.end(), [metric](const Hero &left, const Hero &right) {
        int lv = metricValue(left, metric);
        int rv = metricValue(right, metric);
        if (lv != rv) {
            return lv > rv;
        }
        return left.hid < right.hid;
    });
    if (k < (int)arr.size()) {
        arr.resize(k);
    }
    vector<string> lines;
    lines.push_back("TOP " + metric + " " + to_string(arr.size()));
    for (size_t i = 0; i < arr.size(); i += 1) {
        lines.push_back(arr[i].hid + " " + to_string(metricValue(arr[i], metric)));
    }
    return lines;
}

vector<string> queryCommand(Store &store, const vector<string> &args) {
    vector<string> out;
    if (args.empty()) {
        out.push_back("ERR ARGS");
        return out;
    }
    const string &sub = args[0];
    if (sub == "ALL") {
        if (args.size() != 1) {
            out.push_back("ERR ARGS");
            return out;
        }
        return listing(sortedHeroes(store));
    }
    if (sub == "ROLE") {
        if (args.size() != 2) {
            out.push_back("ERR ARGS");
            return out;
        }
        if (!validRole(args[1])) {
            out.push_back("ERR ROLE");
            return out;
        }
        return queryRole(store, args[1]);
    }
    if (sub == "RANGE") {
        if (args.size() != 3) {
            out.push_back("ERR ARGS");
            return out;
        }
        ParseInt low = parseInteger(args[1]);
        ParseInt high = parseInteger(args[2]);
        if (!(low.ok && high.ok)) {
            out.push_back("ERR RANGE");
            return out;
        }
        if (low.value < 0 || high.value < 0 || low.value > high.value) {
            out.push_back("ERR RANGE");
            return out;
        }
        return queryRange(store, low.value, high.value);
    }
    if (sub == "TOP") {
        if (args.size() != 3) {
            out.push_back("ERR ARGS");
            return out;
        }
        ParseInt parsed = parseInteger(args[1]);
        if (!parsed.ok || parsed.value < 1 || parsed.value > MAX_HEROES) {
            out.push_back("ERR K");
            return out;
        }
        if (!validMetric(args[2])) {
            out.push_back("ERR ARGS");
            return out;
        }
        return queryTop(store, parsed.value, args[2]);
    }
    if (sub == "ID") {
        if (args.size() != 2) {
            out.push_back("ERR ARGS");
            return out;
        }
        if (!validId(args[1])) {
            out.push_back("ERR ID");
            return out;
        }
        Hero *hero = storeFind(store, args[1]);
        if (hero == NULL) {
            out.push_back("ERR NOENT");
            return out;
        }
        out.push_back("HERO " + formatHero(*hero));
        return out;
    }
    out.push_back("ERR CMD");
    return out;
}

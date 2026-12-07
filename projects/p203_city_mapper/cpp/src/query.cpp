#include "app.hpp"

#include <string>
#include <vector>

using namespace std;

vector<string> listLines(const Store &store, int mode, long long limit) {
    vector<string> rows;
    for (const Leg &leg : storeOrdered(store)) {
        if (leg.mode != mode) {
            continue;
        }
        if (leg.dist > limit) {
            continue;
        }
        rows.push_back("ROW " + to_string(leg.id) + " " + modeName(leg.mode) + " " + leg.src + " " + leg.dst + " " + to_string(leg.dist) + " " + to_string(leg.dur));
    }
    return rows;
}

bool routeBetter(const RouteResult &cand, const RouteResult &best) {
    if (!best.found) {
        return true;
    }
    if (cand.dur != best.dur) {
        return cand.dur < best.dur;
    }
    if (cand.ids.size() != best.ids.size()) {
        return cand.ids.size() < best.ids.size();
    }
    for (size_t pos = 0; pos < cand.ids.size(); pos += 1) {
        if (cand.ids[pos] != best.ids[pos]) {
            return cand.ids[pos] < best.ids[pos];
        }
    }
    return cand.dist < best.dist;
}

bool bestRoute(const Store &store, const string &src, const string &dst, RouteResult &out) {
    out = RouteResult();
    vector<Leg> legs = storeOrdered(store);
    for (const Leg &first : legs) {
        if (first.src != src || first.dst != dst) {
            continue;
        }
        RouteResult cand;
        cand.found = true;
        cand.dur = first.dur;
        cand.dist = first.dist;
        cand.ids.push_back(first.id);
        if (routeBetter(cand, out)) {
            out = cand;
        }
    }
    for (const Leg &first : legs) {
        if (first.src != src) {
            continue;
        }
        for (const Leg &second : legs) {
            if (second.id == first.id) {
                continue;
            }
            if (second.src != first.dst || second.dst != dst) {
                continue;
            }
            RouteResult cand;
            cand.found = true;
            cand.dur = first.dur + second.dur;
            cand.dist = first.dist + second.dist;
            cand.ids.push_back(first.id);
            cand.ids.push_back(second.id);
            if (routeBetter(cand, out)) {
                out = cand;
            }
        }
    }
    return out.found;
}

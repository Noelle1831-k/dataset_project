#include "app.hpp"

using namespace std;

bool match_filter(const Gradient &g, const string &flt) {
    if (flt == "all") {
        return true;
    }
    if (flt == "linear") {
        return g.gtype == "linear";
    }
    if (flt == "radial") {
        return g.gtype == "radial";
    }
    if (flt == "dark") {
        return mean_lum(g) < DARK_LIMIT;
    }
    return mean_lum(g) >= DARK_LIMIT;
}

vector<string> candidate_ids(const Store &store, const string &flt) {
    vector<string> out;
    vector<string> ids = sorted_ids(store);
    int i = 0;
    while (i < (int)ids.size()) {
        const Gradient *g = find_gradient(store, ids[(size_t)i]);
        if (g != nullptr && match_filter(*g, flt)) {
            out.push_back(ids[(size_t)i]);
        }
        i += 1;
    }
    return out;
}

int coverage_index(const vector<Stop> &stops, int pos) {
    int idx = 0;
    for (size_t i = 0; i < stops.size(); i += 1) {
        if (stops[i].pos <= pos) {
            idx = (int)i;
        } else {
            break;
        }
    }
    return idx;
}

int filtered_stop_total(const Store &store, const string &flt) {
    int total = 0;
    vector<string> ids = candidate_ids(store, flt);
    for (size_t i = 0; i < ids.size(); i += 1) {
        const Gradient *g = find_gradient(store, ids[i]);
        if (g != nullptr) {
            total += stop_count(*g);
        }
    }
    return total;
}

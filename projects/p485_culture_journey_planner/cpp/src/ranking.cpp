#include "app.hpp"

using namespace std;

int site_value(const Site &site) {
    return (site.rating * 1000) / (site.duration + 50);
}

static bool rank_less(const Site &left, const Site &right) {
    int left_value = site_value(left);
    int right_value = site_value(right);
    if (left_value != right_value) {
        return left_value > right_value;
    }
    if (left.fee != right.fee) {
        return left.fee < right.fee;
    }
    return left.id < right.id;
}

string cmd_top(State &state, const vector<string> &parts) {
    if (parts.size() < 2 || parts.size() > 4) {
        return "ERR SYNTAX";
    }
    int limit = 0;
    if (!parse_int(parts[1], 1, 100, limit)) {
        return "ERR RANGE";
    }
    string country;
    bool has_country = false;
    string kind;
    bool has_kind = false;
    if (parts.size() >= 3) {
        country = parts[2];
        if (!valid_country(country)) {
            return "ERR ARG";
        }
        has_country = true;
    }
    if (parts.size() == 4) {
        kind = parts[3];
        if (!valid_kind(kind)) {
            return "ERR KIND";
        }
        has_kind = true;
    }
    vector<Site> candidates;
    for (size_t i = 0; i < state.sites.size(); ++i) {
        const Site &site = state.sites[i];
        if (has_country && site.country != country) {
            continue;
        }
        if (has_kind && site.kind != kind) {
            continue;
        }
        candidates.push_back(site);
    }
    for (size_t i = 1; i < candidates.size(); ++i) {
        Site key = candidates[i];
        size_t j = i;
        while (j > 0 && rank_less(key, candidates[j - 1])) {
            candidates[j] = candidates[j - 1];
            --j;
        }
        candidates[j] = key;
    }
    size_t chosen = candidates.size();
    if ((int)chosen > limit) {
        chosen = (size_t)limit;
    }
    string out = "TOP " + to_string(chosen);
    for (size_t i = 0; i < chosen; ++i) {
        const Site &site = candidates[i];
        out += "\nR " + to_string(i + 1) + " " + site.id + " " + to_string(site_value(site)) +
               " " + to_string(site.rating);
    }
    return out;
}

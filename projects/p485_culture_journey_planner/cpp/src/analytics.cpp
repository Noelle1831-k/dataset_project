#include "app.hpp"

#include <algorithm>

using namespace std;

static const int KIND_WEIGHTS[] = {3, 5, 7, 11};

static int kind_index(const string &kind) {
    if (kind == "landmark") {
        return 0;
    }
    if (kind == "museum") {
        return 1;
    }
    if (kind == "festival") {
        return 2;
    }
    return 3;
}

static int etiquette_index(const vector<Site> &sites) {
    if (sites.empty()) {
        return 0;
    }
    int weight = 0;
    for (size_t i = 0; i < sites.size(); ++i) {
        weight += KIND_WEIGHTS[kind_index(sites[i].kind)];
    }
    return (weight * 13 + (int)sites.size() * 7) % 97;
}

string cmd_stats(State &state, const vector<string> &parts) {
    if (parts.size() > 2) {
        return "ERR SYNTAX";
    }
    string country;
    bool has_country = false;
    if (parts.size() == 2) {
        country = parts[1];
        if (!valid_country(country)) {
            return "ERR ARG";
        }
        has_country = true;
    }
    vector<Site> sites;
    for (size_t i = 0; i < state.sites.size(); ++i) {
        const Site &site = state.sites[i];
        if (has_country && site.country != country) {
            continue;
        }
        sites.push_back(site);
    }
    int count = (int)sites.size();
    if (count == 0) {
        return "STATS n=0 avg=0 med=0 min=0 max=0 fee=0 dur=0 kinds=0 etq=0";
    }
    int total_rating = 0;
    int total_fee = 0;
    int total_duration = 0;
    int lowest = sites[0].rating;
    int highest = sites[0].rating;
    bool seen[4] = {false, false, false, false};
    for (size_t i = 0; i < sites.size(); ++i) {
        int rating = sites[i].rating;
        total_rating += rating;
        total_fee += sites[i].fee;
        total_duration += sites[i].duration;
        seen[kind_index(sites[i].kind)] = true;
        if (rating < lowest) {
            lowest = rating;
        }
        if (rating > highest) {
            highest = rating;
        }
    }
    int kinds = 0;
    for (int i = 0; i < 4; ++i) {
        if (seen[i]) {
            ++kinds;
        }
    }
    vector<int> ratings;
    for (size_t i = 0; i < sites.size(); ++i) {
        ratings.push_back(sites[i].rating);
    }
    sort(ratings.begin(), ratings.end());
    int median = ratings[(size_t)((count - 1) / 2)];
    int average = total_rating / count;
    int etq = etiquette_index(sites);
    return "STATS n=" + to_string(count) + " avg=" + to_string(average) + " med=" +
           to_string(median) + " min=" + to_string(lowest) + " max=" + to_string(highest) +
           " fee=" + to_string(total_fee) + " dur=" + to_string(total_duration) +
           " kinds=" + to_string(kinds) + " etq=" + to_string(etq);
}

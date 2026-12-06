#include "app.hpp"

#include <algorithm>

using namespace std;

int areaOf(const Item &item) {
    return item.w * item.h;
}

static bool rankLess(const Item *a, const Item *b) {
    int areaA = a->w * a->h;
    int areaB = b->w * b->h;
    if (areaA != areaB) {
        return areaA > areaB;
    }
    return a->id < b->id;
}

vector<const Item *> topItems(const State &state, int k) {
    vector<const Item *> ranked;
    for (const Item &it : state.items) {
        ranked.push_back(&it);
    }
    sort(ranked.begin(), ranked.end(), rankLess);
    int n = static_cast<int>(ranked.size());
    if (k < n) {
        ranked.resize(k);
    }
    return ranked;
}

vector<string> rankingHandle(State &state, const vector<string> &tokens) {
    if (!argcIs(tokens, {2})) {
        return {"ERR E_SYNTAX"};
    }
    if (!state.ready) {
        return {"ERR E_STATE"};
    }
    int k = 0;
    if (!toInt(tokens[1], k)) {
        return {"ERR E_ARG"};
    }
    if (!inRange(k, 1, 64)) {
        return {"ERR E_ARG"};
    }
    vector<const Item *> rows = topItems(state, k);
    vector<string> lines;
    lines.push_back("TOP " + to_string(rows.size()));
    for (const Item *it : rows) {
        lines.push_back(it->id + " " + to_string(areaOf(*it)));
    }
    return lines;
}

vector<int> sortedAreas(const State &state) {
    vector<int> areas;
    for (const Item &it : state.items) {
        areas.push_back(areaOf(it));
    }
    sort(areas.begin(), areas.end());
    return areas;
}

int medianArea(const vector<int> &areas) {
    int n = static_cast<int>(areas.size());
    if (n == 0) {
        return 0;
    }
    int mid = n / 2;
    if (n % 2 == 1) {
        return areas[mid];
    }
    return (areas[mid - 1] + areas[mid]) / 2;
}

int maxArea(const State &state) {
    int best = 0;
    for (const Item &it : state.items) {
        int val = areaOf(it);
        if (val > best) {
            best = val;
        }
    }
    return best;
}

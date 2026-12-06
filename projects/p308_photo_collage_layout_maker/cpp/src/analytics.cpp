#include "app.hpp"

#include <cctype>
#include <sstream>

using namespace std;

vector<string> analyticsStats(State &state, const vector<string> &tokens) {
    if (!argcIs(tokens, {1})) {
        return {"ERR E_SYNTAX"};
    }
    if (!state.ready) {
        return {"ERR E_STATE"};
    }
    int count = static_cast<int>(state.items.size());
    int total = 0;
    int borders = 0;
    int fx[4] = {0, 0, 0, 0};
    for (const Item &it : state.items) {
        total += it.w * it.h;
        borders += it.border;
        fx[it.effect] += 1;
    }
    int coverage = total * 10000 / (state.cw * state.ch);
    int mean = count ? total / count : 0;
    int median = medianArea(sortedAreas(state));
    int largest = maxArea(state);
    ostringstream oss;
    oss << "STATS count=" << count << " area=" << total << " coverage=" << coverage
        << " mean=" << mean << " median=" << median << " max=" << largest
        << " borders=" << borders << " fx0=" << fx[0] << " fx1=" << fx[1]
        << " fx2=" << fx[2] << " fx3=" << fx[3];
    return {oss.str()};
}

static char fillChar(const State &state, int px, int py) {
    for (const Item &it : state.items) {
        if (it.x <= px && px < it.x + it.w && it.y <= py && py < it.y + it.h) {
            return static_cast<char>(toupper(it.id[0]));
        }
    }
    return '.';
}

vector<string> analyticsRender(State &state) {
    vector<string> lines;
    lines.push_back("EXPORT " + to_string(state.cw) + " " + to_string(state.ch));
    int yy = 0;
    while (yy < state.ch) {
        string row;
        int xx = 0;
        while (xx < state.cw) {
            row.push_back(fillChar(state, xx, yy));
            xx += 1;
        }
        lines.push_back(row);
        yy += 1;
    }
    lines.push_back("END");
    return lines;
}

vector<string> analyticsHandle(State &state, const vector<string> &tokens) {
    if (!argcIs(tokens, {1})) {
        return {"ERR E_SYNTAX"};
    }
    if (!state.ready) {
        return {"ERR E_STATE"};
    }
    return analyticsRender(state);
}

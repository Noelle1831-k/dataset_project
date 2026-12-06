#include "app.hpp"

#include <algorithm>
#include <sstream>

using namespace std;

static bool matchingEffect(const vector<string> &tokens, int &effect) {
    if (tokens.size() == 1) {
        effect = -1;
        return true;
    }
    if (tokens[1] == "-") {
        effect = -1;
        return true;
    }
    int value = 0;
    if (!toInt(tokens[1], value)) {
        return false;
    }
    if (!inRange(value, 0, MAX_EFFECT)) {
        return false;
    }
    effect = value;
    return true;
}

static bool idLess(const Item &a, const Item &b) {
    return a.id < b.id;
}

vector<string> queryHandle(State &state, const vector<string> &tokens) {
    if (!argcIs(tokens, {1, 2})) {
        return {"ERR E_SYNTAX"};
    }
    if (!state.ready) {
        return {"ERR E_STATE"};
    }
    int effect = 0;
    if (!matchingEffect(tokens, effect)) {
        return {"ERR E_ARG"};
    }
    vector<Item> rows;
    for (const Item &it : state.items) {
        if (effect >= 0 && it.effect != effect) {
            continue;
        }
        rows.push_back(it);
    }
    sort(rows.begin(), rows.end(), idLess);
    vector<string> lines;
    lines.push_back("LIST " + to_string(rows.size()));
    for (const Item &it : rows) {
        ostringstream oss;
        oss << it.id << " " << it.x << " " << it.y << " " << it.w << " "
            << it.h << " " << it.border << " " << it.effect << " "
            << (it.w * it.h);
        lines.push_back(oss.str());
    }
    return lines;
}

#include "app.hpp"

#include <algorithm>
#include <string>
#include <vector>

using namespace std;

long long score_of(const App &state, const Item &item) {
    int depth = depth_of(state, item.id);
    return item.loc + static_cast<long long>(item.cc) * 10 + depth * 25 + item.dup / 100;
}

string risk_of(const App &state, const Item &item) {
    int depth = depth_of(state, item.id);
    if (item.cc >= 15 || depth >= 4 || item.dup >= 3000) {
        return "HIGH";
    }
    if (item.cc >= 8 || depth >= 3 || item.dup >= 1500) {
        return "MED";
    }
    return "LOW";
}

vector<Item> ranked(const App &state) {
    vector<Item> items;
    for (const pair<const int, Item> &entry : state.items) {
        items.push_back(entry.second);
    }
    sort(items.begin(), items.end(), [&state](const Item &left, const Item &right) {
        long long a = score_of(state, left);
        long long b = score_of(state, right);
        if (a != b) {
            return a > b;
        }
        return left.id < right.id;
    });
    return items;
}

vector<string> top_command(App &state, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return vector<string>{"ERR SYNTAX"};
    }
    long long count = 0;
    if (!parse_int(tokens[1], count)) {
        return vector<string>{"ERR SYNTAX"};
    }
    if (count < 1 || count > 1000000) {
        return vector<string>{"ERR VALUE"};
    }
    vector<Item> items = ranked(state);
    if (count < static_cast<long long>(items.size())) {
        items.resize(static_cast<size_t>(count));
    }
    vector<string> lines;
    lines.push_back("TOP " + to_string(items.size()));
    for (int index = 0; index < static_cast<int>(items.size()); index += 1) {
        lines.push_back("RANK " + to_string(index + 1) + " " + to_string(items[index].id) +
                        " " + to_string(score_of(state, items[index])));
    }
    lines.push_back("END");
    return lines;
}

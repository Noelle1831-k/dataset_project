#include "app.hpp"

#include <algorithm>
#include <string>
#include <vector>

using namespace std;

string recommendation(const App &state, const Item &item) {
    int depth = depth_of(state, item.id);
    if (depth >= 4) {
        return "DEEP";
    }
    if (item.cc >= 15) {
        return "BRANCH";
    }
    if (item.dup >= 3000) {
        return "DUPLICATE";
    }
    return "SCORE";
}

vector<string> stats_command(App &state, const vector<string> &tokens) {
    if (tokens.size() != 1) {
        return vector<string>{"ERR SYNTAX"};
    }
    vector<Item> items;
    long long total_loc = 0;
    long long total_cc = 0;
    long long total_score = 0;
    long long total_dup = 0;
    int max_depth = 0;
    int high = 0;
    for (const pair<const int, Item> &entry : state.items) {
        Item item = entry.second;
        items.push_back(item);
        total_loc += item.loc;
        total_cc += item.cc;
        total_score += score_of(state, item);
        total_dup += item.dup;
        int depth = depth_of(state, item.id);
        max_depth = max(max_depth, depth);
        if (risk_of(state, item) == "HIGH") {
            high += 1;
        }
    }
    long long count = static_cast<long long>(items.size());
    long long avg_score = count > 0 ? total_score / count : 0;
    long long avg_dup = count > 0 ? total_dup / count : 0;
    vector<string> lines;
    lines.push_back("STATS " + to_string(count) + " " + to_string(total_loc) + " " +
                    to_string(total_cc) + " " + to_string(avg_score) + " " +
                    to_string(max_depth) + " " + to_string(high) + " " + to_string(avg_dup));
    sort(items.begin(), items.end(), [&state](const Item &left, const Item &right) {
        long long a = score_of(state, left);
        long long b = score_of(state, right);
        if (a != b) {
            return a > b;
        }
        return left.id < right.id;
    });
    int emitted = 0;
    for (const Item &item : items) {
        if (risk_of(state, item) != "HIGH") {
            continue;
        }
        lines.push_back("REC " + to_string(item.id) + " " + recommendation(state, item));
        emitted += 1;
        if (emitted == 3) {
            break;
        }
    }
    lines.push_back("END");
    return lines;
}

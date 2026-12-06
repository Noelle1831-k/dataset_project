#include "app.hpp"

#include <algorithm>
#include <string>
#include <vector>

using namespace std;

vector<string> show_command(App &state, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return vector<string>{"ERR SYNTAX"};
    }
    long long id = 0;
    if (!parse_int(tokens[1], id)) {
        return vector<string>{"ERR SYNTAX"};
    }
    if (id < 1 || id > 1000000) {
        return vector<string>{"ERR VALUE"};
    }
    Item *item = get_item(state, static_cast<int>(id));
    if (item == nullptr) {
        return vector<string>{"ERR NOT_FOUND"};
    }
    string parent = item->parent == 0 ? "-" : to_string(item->parent);
    int depth = depth_of(state, item->id);
    vector<string> lines;
    lines.push_back("ITEM " + to_string(item->id) + " " + parent + " " + item->name + " " +
                    to_string(item->loc) + " " + to_string(item->cc) + " " +
                    to_string(item->dup) + " " + to_string(depth) + " " +
                    to_string(score_of(state, *item)) + " " + risk_of(state, *item));
    vector<int> children = children_of(state, item->id);
    sort(children.begin(), children.end(), [&state](int left, int right) {
        long long a = score_of(state, *get_item(state, left));
        long long b = score_of(state, *get_item(state, right));
        if (a != b) {
            return a > b;
        }
        return left < right;
    });
    for (int child : children) {
        const Item *entry = get_item(state, child);
        lines.push_back("CHILD " + to_string(child) + " " + entry->name + " " +
                        to_string(score_of(state, *entry)));
    }
    lines.push_back("END");
    return lines;
}

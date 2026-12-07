#include "app.hpp"

using namespace std;

bool ranks_before(const Item &left, const Item &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    if (left.chars != right.chars) {
        return left.chars < right.chars;
    }
    return left.id < right.id;
}

vector<Item> sort_items(const vector<Item> &items) {
    vector<Item> arr = items;
    for (size_t i = 1; i < arr.size(); i++) {
        Item cur = arr[i];
        int j = static_cast<int>(i) - 1;
        while (j >= 0 && ranks_before(cur, arr[static_cast<size_t>(j)])) {
            arr[static_cast<size_t>(j + 1)] = arr[static_cast<size_t>(j)];
            j -= 1;
        }
        arr[static_cast<size_t>(j + 1)] = cur;
    }
    return arr;
}

Rows op_top(Store &st, const Args &args) {
    if (args.size() != 2) {
        return Rows{"ERR SYNTAX"};
    }
    int k = 0;
    if (!parse_int(args[0], k)) {
        return Rows{"ERR ARG"};
    }
    if (!in_range(k, 0, 100)) {
        return Rows{"ERR ARG"};
    }
    if (args[1] != "*" && !valid_tag(args[1])) {
        return Rows{"ERR ARG"};
    }
    vector<Item> pool = list_items(st, args[1]);
    vector<Item> ordered = sort_items(pool);
    int take = k;
    if (take > static_cast<int>(ordered.size())) {
        take = static_cast<int>(ordered.size());
    }
    Rows rows;
    rows.push_back("TOPK " + to_string(take));
    for (int i = 0; i < take; i++) {
        Item &item = ordered[static_cast<size_t>(i)];
        rows.push_back("R" + to_string(i + 1) + " " + item.id + " " +
                       to_string(item.score) + " " + to_string(item.chars));
    }
    return rows;
}

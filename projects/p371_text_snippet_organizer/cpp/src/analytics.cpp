#include "app.hpp"

#include <algorithm>

using namespace std;

static bool tag_arg(const string &value, string &out) {
    if (value == "*") {
        out = "*";
        return true;
    }
    if (!valid_tag(value)) {
        return false;
    }
    out = value;
    return true;
}

Rows op_stats(Store &st, const Args &args) {
    if (args.size() != 1) {
        return Rows{"ERR SYNTAX"};
    }
    string tag;
    if (!tag_arg(args[0], tag)) {
        return Rows{"ERR ARG"};
    }
    vector<Item> items = collect_tag(st, tag);
    if (items.empty()) {
        return Rows{"STATS 0 0 0 0 0 0"};
    }
    long long total = 0;
    int low = 0;
    int high = 0;
    vector<int> vals;
    for (size_t i = 0; i < items.size(); i++) {
        Item &item = items[i];
        total += item.chars;
        vals.push_back(item.chars);
        if (i == 0 || item.score < low) {
            low = item.score;
        }
        if (i == 0 || item.score > high) {
            high = item.score;
        }
    }
    sort(vals.begin(), vals.end());
    int n = static_cast<int>(vals.size());
    int median = 0;
    if (n % 2 == 1) {
        median = vals[static_cast<size_t>(n / 2)];
    } else {
        median = (vals[static_cast<size_t>(n / 2 - 1)] + vals[static_cast<size_t>(n / 2)]) / 2;
    }
    long long mean = total / n;
    return Rows{"STATS " + to_string(n) + " " + to_string(total) + " " + to_string(mean) + " " +
                to_string(median) + " " + to_string(low) + " " + to_string(high)};
}

vector<string> wrap_words(const string &desc, int width) {
    vector<string> words = tokenize(desc);
    vector<string> rows;
    string cur;
    for (size_t i = 0; i < words.size(); i++) {
        const string &word = words[i];
        if (cur.size() == 0) {
            cur = word;
        } else if (static_cast<int>(cur.size() + 1 + word.size()) <= width) {
            cur = cur + " " + word;
        } else {
            rows.push_back(cur);
            cur = word;
        }
    }
    if (cur.size() > 0) {
        rows.push_back(cur);
    }
    return rows;
}

Rows op_wrap(Store &st, const Args &args) {
    if (args.size() != 2) {
        return Rows{"ERR SYNTAX"};
    }
    int width = 0;
    if (!valid_id(args[0])) {
        return Rows{"ERR ARG"};
    }
    if (!parse_int(args[1], width)) {
        return Rows{"ERR ARG"};
    }
    if (!in_range(width, 1, 200)) {
        return Rows{"ERR ARG"};
    }
    Item *item = get_item(st, args[0]);
    if (item == nullptr) {
        return Rows{"ERR NOTFOUND"};
    }
    vector<string> lines = wrap_words(item->desc, width);
    Rows rows;
    rows.push_back("WRAP " + to_string(lines.size()));
    for (size_t i = 0; i < lines.size(); i++) {
        rows.push_back("L" + to_string(i + 1) + " " + lines[i]);
    }
    return rows;
}

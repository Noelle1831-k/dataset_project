#include "app.hpp"

#include <algorithm>

using namespace std;

bool matches(const Filter &item, const string &category, const string &tag,
             int low, int high) {
    if (category != "*" && item.category != category) {
        return false;
    }
    if (tag != "*") {
        bool found = false;
        for (const string &value : item.tags) {
            if (value == tag) {
                found = true;
                break;
            }
        }
        if (!found) {
            return false;
        }
    }
    return low <= item.strength && item.strength <= high;
}

string format_filter(const Filter &item) {
    return "FILTER " + to_string(item.id) + " " + item.name + " " +
           item.category + " " + join_tags(item.tags) + " " +
           to_string(item.strength) + " " + to_string(item.favorite) + " " +
           to_string(filter_score(item));
}

vector<string> list_filters(Store &store, const string &category,
                            const string &tag, int low, int high) {
    vector<const Filter *> chosen;
    for (const Filter &item : store.items) {
        if (matches(item, category, tag, low, high)) {
            chosen.push_back(&item);
        }
    }
    sort(chosen.begin(), chosen.end(), [](const Filter *left, const Filter *right) {
        return left->id < right->id;
    });
    vector<string> lines;
    lines.push_back("COUNT " + to_string(chosen.size()));
    for (const Filter *item : chosen) {
        lines.push_back(format_filter(*item));
    }
    return lines;
}

string get_filter(Store &store, int fid, bool &found) {
    found = false;
    for (const Filter &item : store.items) {
        if (item.id == fid) {
            found = true;
            return format_filter(item);
        }
    }
    return "";
}

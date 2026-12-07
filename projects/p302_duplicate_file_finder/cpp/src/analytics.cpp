#include "app.hpp"

using namespace std;

ll integer_median(vector<ll> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

vector<string> stats_lines(const FileStore &store) {
    vector<ll> sizes;
    ll total = 0;
    for (const FileItem &item : store.all()) {
        total += item.size;
        sizes.push_back(item.size);
    }
    sort(sizes.begin(), sizes.end());
    ll count = (ll)sizes.size();
    ll mean = count > 0 ? total / count : 0;
    ll median = integer_median(sizes);
    vector<string> kinds = {"content", "name", "size"};
    vector<ll> group_counts;
    vector<ll> wastes;
    for (const string &kind : kinds) {
        vector<DuplicateGroup> groups = group_duplicates(store.all(), kind);
        ll wasted = 0;
        for (const DuplicateGroup &group : groups) {
            wasted += group.wasted;
        }
        group_counts.push_back((ll)groups.size());
        wastes.push_back(wasted);
    }
    vector<string> lines;
    lines.push_back("FILES " + to_string(count));
    lines.push_back("TOTAL " + to_string(total));
    lines.push_back("MEAN " + to_string(mean));
    lines.push_back("MEDIAN " + to_string(median));
    string groups_line = "GROUPS content=" + to_string(group_counts[0]);
    groups_line += " name=" + to_string(group_counts[1]);
    groups_line += " size=" + to_string(group_counts[2]);
    lines.push_back(groups_line);
    string wasted_line = "WASTED content=" + to_string(wastes[0]);
    wasted_line += " name=" + to_string(wastes[1]);
    wasted_line += " size=" + to_string(wastes[2]);
    lines.push_back(wasted_line);
    return lines;
}

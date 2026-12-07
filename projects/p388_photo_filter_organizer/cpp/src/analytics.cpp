#include "app.hpp"

#include <algorithm>
#include <map>

using namespace std;

int median_value(const vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    int mid = static_cast<int>(values.size()) / 2;
    if (values.size() % 2 == 1) {
        return values[static_cast<size_t>(mid)];
    }
    return (values[static_cast<size_t>(mid - 1)] +
            values[static_cast<size_t>(mid)]) / 2;
}

vector<string> build_stats(Store &store, const string &category) {
    int count = 0;
    int total = 0;
    int favorites = 0;
    int tag_total = 0;
    vector<int> strengths;
    map<string, int> categories;
    for (const Filter &item : store.items) {
        if (category != "*" && item.category != category) {
            continue;
        }
        count += 1;
        total += item.strength;
        strengths.push_back(item.strength);
        favorites += item.favorite;
        tag_total += static_cast<int>(item.tags.size());
        categories[item.category] += 1;
    }
    sort(strengths.begin(), strengths.end());
    int mean = count > 0 ? total / count : 0;
    string top_name = "NONE";
    int top_count = 0;
    for (const auto &entry : categories) {
        if (entry.second > top_count) {
            top_name = entry.first;
            top_count = entry.second;
        }
    }
    vector<string> lines;
    lines.push_back("COUNT " + to_string(count));
    lines.push_back("TOTAL_STRENGTH " + to_string(total));
    lines.push_back("MEAN_STRENGTH " + to_string(mean));
    lines.push_back("MEDIAN_STRENGTH " + to_string(median_value(strengths)));
    lines.push_back("MIN_STRENGTH " + to_string(count > 0 ? strengths.front() : 0));
    lines.push_back("MAX_STRENGTH " + to_string(count > 0 ? strengths.back() : 0));
    lines.push_back("FAVORITES " + to_string(favorites));
    lines.push_back("TAG_TOTAL " + to_string(tag_total));
    lines.push_back("CATEGORIES " + to_string(categories.size()));
    lines.push_back("TOP_CATEGORY " + top_name + " " + to_string(top_count));
    return lines;
}

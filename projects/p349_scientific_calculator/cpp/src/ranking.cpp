#include "app.hpp"

#include <algorithm>
#include <string>

using namespace std;

static bool compare_rank(const pair<string, long long> &left, const pair<string, long long> &right) {
    if (left.second != right.second) {
        return left.second > right.second;
    }
    return left.first < right.first;
}

vector<pair<string, long long>> ranked_pairs(const Store &store, size_t limit) {
    vector<pair<string, long long>> pairs = store.values();
    sort(pairs.begin(), pairs.end(), compare_rank);
    if (pairs.size() > limit) {
        pairs.resize(limit);
    }
    return pairs;
}

string cmd_top(const Store &store, int limit) {
    vector<pair<string, long long>> pairs = ranked_pairs(store, static_cast<size_t>(limit));
    string result = "TOP " + to_string(pairs.size());
    int position = 1;
    for (size_t i = 0; i < pairs.size(); i += 1) {
        result += "\nRANK " + to_string(position) + " " + pairs[i].first + " " + to_string(pairs[i].second);
        position += 1;
    }
    return result;
}

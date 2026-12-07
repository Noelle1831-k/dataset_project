#include "app.hpp"

#include <cmath>

using namespace std;

long long integer_sqrt(long long value) {
    if (value <= 0) {
        return 0;
    }
    long long root = (long long)sqrt((double)value);
    while (root > 0 && root * root > value) {
        root -= 1;
    }
    while ((root + 1) * (root + 1) <= value) {
        root += 1;
    }
    return root;
}

static long long intersection_size(const map<string, int> &left, const map<string, int> &right) {
    long long inter = 0;
    for (const auto &entry : left) {
        if (right.find(entry.first) != right.end()) {
            inter += 1;
        }
    }
    return inter;
}

int sim_score(const Dataset &left, const Dataset &right, const string &metric) {
    map<string, int> left_counts = left.token_counts();
    map<string, int> right_counts = right.token_counts();
    long long inter = intersection_size(left_counts, right_counts);
    if (metric == "jaccard") {
        long long union_size = (long long)left_counts.size() + (long long)right_counts.size() - inter;
        if (union_size == 0) {
            return 0;
        }
        return (int)((10000LL * inter) / union_size);
    }
    if (metric == "dice") {
        long long total = (long long)left_counts.size() + (long long)right_counts.size();
        if (total == 0) {
            return 0;
        }
        return (int)((20000LL * inter) / total);
    }
    if (metric == "cosine") {
        long long dot = 0;
        long long left_norm = 0;
        long long right_norm = 0;
        for (const auto &entry : left_counts) {
            long long count = entry.second;
            left_norm += count * count;
            map<string, int>::const_iterator found = right_counts.find(entry.first);
            if (found != right_counts.end()) {
                dot += count * found->second;
            }
        }
        for (const auto &entry : right_counts) {
            long long count = entry.second;
            right_norm += count * count;
        }
        if (left_norm == 0 || right_norm == 0 || dot == 0) {
            return 0;
        }
        long long numerator = 10000LL * dot;
        long long squared = (numerator * numerator) / (left_norm * right_norm);
        return (int)integer_sqrt(squared);
    }
    return 0;
}

vector<string> build_stats(Store &store) {
    vector<int> sizes;
    set<string> global_tokens;
    long long token_total = 0;
    int empty = 0;
    for (const string &ds_id : store.sorted_ids()) {
        Dataset *dataset = store.get(ds_id);
        int size = dataset->total();
        sizes.push_back(size);
        token_total += size;
        if (size == 0) {
            empty += 1;
        }
        for (const string &token : dataset->tokens) {
            global_tokens.insert(token);
        }
    }
    vector<string> lines;
    if (sizes.empty()) {
        lines.push_back("STATS 0 0 0 0 0 0 0 0");
        return lines;
    }
    sort(sizes.begin(), sizes.end());
    int middle = sizes[sizes.size() / 2];
    int mean = (int)(token_total / (long long)sizes.size());
    lines.push_back("STATS " + to_string(sizes.size()) + " " + to_string(token_total) + " " +
                    to_string(global_tokens.size()) + " " + to_string(mean) + " " +
                    to_string(middle) + " " + to_string(sizes[sizes.size() - 1]) + " " +
                    to_string(sizes[0]) + " " + to_string(empty));
    return lines;
}

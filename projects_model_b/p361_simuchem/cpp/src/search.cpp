#include "common.hpp"

#include <algorithm>

using namespace std;
using namespace engine;

namespace {

bool before(const Reaction &left, const Reaction &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    if (left.last_yield != right.last_yield) {
        return left.last_yield > right.last_yield;
    }
    return left.ident < right.ident;
}

}  // namespace

vector<Reaction> engine::srch_rank_all(vector<Reaction> items) {
    sort(items.begin(), items.end(), before);
    return items;
}

vector<Ranked> engine::srch_top_k(const vector<Reaction> &items, int k) {
    vector<Reaction> ranked = srch_rank_all(items);
    int limit = min(max(k, 0), static_cast<int>(ranked.size()));
    vector<Ranked> result;
    for (int index = 0; index < limit; ++index) {
        result.push_back(Ranked{index + 1, ranked[static_cast<size_t>(index)]});
    }
    return result;
}

vector<Reaction> engine::srch_filter_range(const vector<Reaction> &items,
                                           i64 low, i64 high) {
    vector<Reaction> selected;
    if (low > high) {
        return selected;
    }
    for (const Reaction &item : items) {
        if (item.score >= low && item.score <= high) {
            selected.push_back(item);
        }
    }
    return srch_rank_all(selected);
}

i64 engine::srch_count_at_least(const vector<Reaction> &items, i64 threshold) {
    i64 total = 0;
    for (const Reaction &item : items) {
        if (item.score >= threshold) {
            total += 1;
        }
    }
    return total;
}

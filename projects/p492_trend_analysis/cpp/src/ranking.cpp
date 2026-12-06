#include "app.hpp"

long long trend_of(const Item *item) {
    long long score = item->score * 4;
    long long mood = item->sent * 25;
    long long reach = item->views * 7;
    return score + mood + reach;
}

int compare_trend(const Item *left, const Item *right) {
    long long lt = trend_of(left);
    long long rt = trend_of(right);
    if (lt > rt) {
        return -1;
    }
    if (lt < rt) {
        return 1;
    }
    if (left->score > right->score) {
        return -1;
    }
    if (left->score < right->score) {
        return 1;
    }
    if (left->id < right->id) {
        return -1;
    }
    if (left->id > right->id) {
        return 1;
    }
    return 0;
}

static bool trend_before(const Item *left, const Item *right) {
    return compare_trend(left, right) < 0;
}

std::vector<Item *> rank_rows(Store &store) {
    std::vector<Item *> rows = all_items(store);
    std::sort(rows.begin(), rows.end(), trend_before);
    return rows;
}

std::vector<Item *> top_rows(Store &store, long long k) {
    std::vector<Item *> ordered = rank_rows(store);
    std::size_t cut = static_cast<std::size_t>(k);
    if (cut > ordered.size()) {
        cut = ordered.size();
    }
    std::vector<Item *> head;
    std::size_t idx = 0;
    while (idx < cut) {
        head.push_back(ordered[idx]);
        idx += 1;
    }
    return head;
}

IntCheck parse_topk(const std::string &tok, long long *out) {
    return classify_int(tok, 1, TOP_K_MAX, out);
}

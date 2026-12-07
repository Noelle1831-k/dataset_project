#include "app.hpp"

int colorDistance(int hue) {
    int delta = hue - HUE_ANCHOR;
    if (delta < 0) {
        delta = -delta;
    }
    if (delta > 180) {
        delta = 360 - delta;
    }
    return delta;
}

int scoreOf(const Item &item) {
    int huePart = (180 - colorDistance(item.hue)) * 20;
    int satPart = 1000 - std::abs(item.sat - 650);
    int briPart = 1000 - std::abs(item.bri - 550);
    int total = huePart + satPart + briPart;
    if (total < 0) {
        return 0;
    }
    return total;
}

namespace {
struct RankRow {
    std::string id;
    int score;
    std::string name;
};

bool rankBefore(const RankRow &left, const RankRow &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    return left.id < right.id;
}
}  // namespace

std::vector<std::string> rankItems(Store &store, int limit) {
    std::vector<RankRow> pool;
    std::vector<std::string> ids = sortedIds(store);
    for (size_t i = 0; i < ids.size(); ++i) {
        Item *item = getItem(store, ids[i]);
        if (item == NULL) {
            continue;
        }
        RankRow row;
        row.id = item->id;
        row.score = scoreOf(*item);
        row.name = item->name;
        pool.push_back(row);
    }
    std::sort(pool.begin(), pool.end(), rankBefore);
    std::vector<std::string> out;
    int kept = static_cast<int>(pool.size());
    if (limit < kept) {
        kept = limit;
    }
    out.push_back("RESULT " + std::to_string(kept));
    int position = 0;
    while (position < kept) {
        const RankRow &row = pool[position];
        out.push_back("RANK " + std::to_string(position + 1) + " " + row.id + " " +
                      std::to_string(row.score) + " " + row.name);
        position += 1;
    }
    return out;
}

bool validateLimit(const std::string &token, int &out) {
    long long value = 0;
    if (!parseIntStrict(token, value)) {
        return false;
    }
    if (!inRange(value, 1, 100)) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

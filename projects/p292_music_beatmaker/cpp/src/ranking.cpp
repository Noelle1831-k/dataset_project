#include "app.hpp"
#include <algorithm>

bool rankBefore(const RankEntry &left, const RankEntry &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    if (left.hit.vel != right.hit.vel) {
        return left.hit.vel > right.hit.vel;
    }
    if (left.hit.step != right.hit.step) {
        return left.hit.step < right.hit.step;
    }
    return left.hit.id < right.hit.id;
}

std::vector<RankEntry> rankAll(const App &app) {
    std::vector<RankEntry> entries;
    for (const Hit &hit : app.hits) {
        RankEntry entry;
        entry.hit = hit;
        entry.score = scoreEvent(app, hit);
        entries.push_back(entry);
    }
    std::sort(entries.begin(), entries.end(), rankBefore);
    return entries;
}

std::vector<RankRow> topRanked(const App &app, int limit) {
    std::vector<RankEntry> entries = rankAll(app);
    int count = static_cast<int>(entries.size());
    if (limit < count) {
        count = limit;
    }
    std::vector<RankRow> rows;
    for (int index = 0; index < count; index += 1) {
        RankRow row;
        row.rank = index + 1;
        row.id = entries[index].hit.id;
        row.score = entries[index].score;
        rows.push_back(row);
    }
    return rows;
}

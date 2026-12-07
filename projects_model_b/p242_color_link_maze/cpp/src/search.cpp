#include "common.hpp"

using namespace std;
using namespace engine;

vector<Block> engine::filterBlocks(const Registry &registry, optional<int> color) {
    vector<Block> rows = registry.blocks;
    sort(rows.begin(), rows.end(), blockLess);
    if (color) {
        vector<Block> filtered;
        for (const Block &block : rows) {
            if (block.color == *color) filtered.push_back(block);
        }
        return filtered;
    }
    return rows;
}

vector<Link> engine::scanLinks(const Registry &registry) {
    vector<Link> rows = registry.links;
    sort(rows.begin(), rows.end(), [](const Link &left, const Link &right) {
        if (left.a != right.a) return left.a < right.a;
        return left.b < right.b;
    });
    return rows;
}

vector<RankRow> engine::leaderboard(const Registry &registry, int limit) {
    map<int, int> counts = registry.colorCounts();
    map<int, int> linkCounts;
    for (const Link &link : registry.links) linkCounts[link.color] += 1;
    vector<RankRow> rows;
    for (const auto &entry : counts) {
        int code = entry.first;
        int links = linkCounts[code];
        rows.push_back(RankRow{colorName(code), links, links * 10LL + entry.second * 5LL});
    }
    sort(rows.begin(), rows.end(), [](const RankRow &left, const RankRow &right) {
        if (left.links != right.links) return left.links > right.links;
        if (left.score != right.score) return left.score > right.score;
        return left.color < right.color;
    });
    if (static_cast<int>(rows.size()) > limit) rows.resize(limit);
    return rows;
}

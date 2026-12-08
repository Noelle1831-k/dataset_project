#include "common.hpp"

using namespace std;

namespace engine {

Stats met_compute(const vector<Entity> &entities, i64 total) {
    Stats stats;
    stats.count = static_cast<i64>(entities.size());
    stats.total = total;
    if (entities.empty()) {
        return stats;
    }
    stats.mean = total / stats.count;
    vector<Entity> asc = entities;
    stable_sort(asc.begin(), asc.end(), [](const Entity &left, const Entity &right) {
        if (left.bytes != right.bytes) {
            return left.bytes < right.bytes;
        }
        return left.id < right.id;
    });
    i64 count = stats.count;
    if (count % 2 == 1) {
        stats.median = asc[static_cast<size_t>(count / 2)].bytes;
    } else {
        i64 low = asc[static_cast<size_t>(count / 2 - 1)].bytes;
        i64 high = asc[static_cast<size_t>(count / 2)].bytes;
        stats.median = (low + high) / 2;
    }
    stats.p90 = asc[static_cast<size_t>((count - 1) * 90 / 100)].bytes;
    stats.max = asc.back().bytes;
    stats.min = asc.front().bytes;
    for (const Entity &entity : entities) {
        if (entity.bytes > 2 * stats.mean) {
            stats.outliers += 1;
        }
    }
    map<string, i64> tiers;
    for (const Entity &entity : entities) {
        tiers[entity.tier] = 1;
    }
    stats.tiers = static_cast<i64>(tiers.size());
    return stats;
}

vector<string> met_report(const Registry &registry, const string &pressure) {
    Stats stats = met_compute(search_ancestors(registry), registry.total_bytes());
    vector<string> lines;
    lines.push_back("OK REPORT count=" + to_string(stats.count)
                    + " total=" + to_string(stats.total)
                    + " mean=" + to_string(stats.mean)
                    + " median=" + to_string(stats.median)
                    + " p90=" + to_string(stats.p90)
                    + " max=" + to_string(stats.max)
                    + " min=" + to_string(stats.min)
                    + " outliers=" + to_string(stats.outliers)
                    + " tiers=" + to_string(stats.tiers) + " pressure=" + pressure);
    map<string, pair<i64, i64>> buckets;
    for (const Entity &entity : registry.sorted_entities()) {
        auto &slot = buckets[entity.tier];
        slot.first += entity.bytes;
        slot.second += 1;
    }
    vector<pair<string, pair<i64, i64>>> ordered(buckets.begin(), buckets.end());
    sort(ordered.begin(), ordered.end(), [](const auto &left, const auto &right) {
        if (left.second.first != right.second.first) {
            return left.second.first > right.second.first;
        }
        return left.first < right.first;
    });
    for (const auto &entry : ordered) {
        lines.push_back("TIER bytes=" + to_string(entry.second.first)
                        + " count=" + to_string(entry.second.second)
                        + " name=" + entry.first);
    }
    vector<Entity> top = search_ancestors(registry);
    i64 limit = static_cast<i64>(top.size()) < 3 ? static_cast<i64>(top.size()) : 3;
    for (i64 index = 0; index < limit; ++index) {
        const Entity &entity = top[static_cast<size_t>(index)];
        lines.push_back("TOP rank=" + to_string(index + 1) + " id=" + entity.id
                        + " bytes=" + to_string(entity.bytes));
    }
    return lines;
}

vector<string> met_filter(const Registry &registry, const map<string, string> &pairs) {
    FilterResult result = search_filter(registry, pairs);
    vector<string> lines;
    lines.push_back("OK FILTER count=" + to_string(result.count)
                    + " total=" + to_string(result.total)
                    + " shown=" + to_string(static_cast<i64>(result.rows.size())));
    for (const auto &row : result.rows) {
        const Entity &entity = row.second;
        lines.push_back("ROW rank=" + to_string(row.first) + " id=" + entity.id
                        + " path=" + entity.path + " tier=" + entity.tier
                        + " bytes=" + to_string(entity.bytes)
                        + " files=" + to_string(entity.files)
                        + " depth=" + to_string(entity.depth) + " status=" + entity.status);
    }
    return lines;
}

string met_inspect(const Registry &registry, const string &id) {
    const Entity &entity = registry.require(id);
    pair<i64, i64> place = search_rank(registry, id);
    return "OK INSPECT id=" + entity.id + " path=" + entity.path + " tier=" + entity.tier
           + " bytes=" + to_string(entity.bytes) + " files=" + to_string(entity.files)
           + " depth=" + to_string(entity.depth) + " status=" + entity.status
           + " rank=" + to_string(place.first) + " of=" + to_string(place.second)
           + " share_bp=" + to_string(dom_share_bp(entity.bytes, registry.total_bytes()));
}

}  // namespace engine

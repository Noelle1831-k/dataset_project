#include "app.hpp"

long long truncDiv(long long total, long long count) {
    if (count == 0) {
        return 0;
    }
    long long magnitude = (total < 0 ? -total : total) / count;
    return total < 0 ? -magnitude : magnitude;
}

Stats columnStats(const Table &table, int idx) {
    Stats stats;
    stats.count = 0;
    stats.total = 0;
    stats.minValue = 0;
    stats.maxValue = 0;
    for (std::size_t i = 0; i < table.rows.size(); ++i) {
        long long value = table.rows[i].vals[static_cast<std::size_t>(idx)];
        if (stats.count == 0) {
            stats.minValue = value;
            stats.maxValue = value;
        } else if (value < stats.minValue) {
            stats.minValue = value;
        } else if (value > stats.maxValue) {
            stats.maxValue = value;
        }
        stats.count += 1;
        stats.total += value;
    }
    stats.mean = truncDiv(stats.total, stats.count);
    return stats;
}

long long selectAgg(const std::vector<const Row *> &rows, int vidx, const std::string &agg) {
    long long count = static_cast<long long>(rows.size());
    long long total = 0;
    long long low = 0;
    long long high = 0;
    for (std::size_t i = 0; i < rows.size(); ++i) {
        long long value = rows[i]->vals[static_cast<std::size_t>(vidx)];
        if (i == 0) {
            low = value;
            high = value;
        } else if (value < low) {
            low = value;
        } else if (value > high) {
            high = value;
        }
        total += value;
    }
    if (agg == "sum") {
        return total;
    }
    if (agg == "avg") {
        return truncDiv(total, count);
    }
    if (agg == "min") {
        return low;
    }
    if (agg == "max") {
        return high;
    }
    return count;
}

std::vector<GroupEntry> groupRows(const Table &table, int gidx, int vidx, const std::string &agg) {
    std::vector<long long> keys;
    for (std::size_t i = 0; i < table.rows.size(); ++i) {
        long long key = table.rows[i].vals[static_cast<std::size_t>(gidx)];
        bool seen = false;
        for (std::size_t j = 0; j < keys.size(); ++j) {
            if (keys[j] == key) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            keys.push_back(key);
        }
    }
    std::sort(keys.begin(), keys.end());
    std::vector<GroupEntry> result;
    for (std::size_t k = 0; k < keys.size(); ++k) {
        std::vector<const Row *> members;
        for (std::size_t i = 0; i < table.rows.size(); ++i) {
            if (table.rows[i].vals[static_cast<std::size_t>(gidx)] == keys[k]) {
                members.push_back(&table.rows[i]);
            }
        }
        GroupEntry entry;
        entry.key = keys[k];
        entry.value = selectAgg(members, vidx, agg);
        result.push_back(entry);
    }
    return result;
}

void handleStats(Store &store, History &, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        fail(ERR_SYNTAX);
        return;
    }
    const Table *table = store.find(args[0]);
    if (table == nullptr) {
        fail(ERR_NO_TABLE);
        return;
    }
    int idx = table->colIndex(args[1]);
    if (idx < 0) {
        fail(ERR_NO_COL);
        return;
    }
    Stats stats = columnStats(*table, idx);
    std::printf("STATS %lld %lld %lld %lld %lld\n", stats.count, stats.total,
                stats.minValue, stats.maxValue, stats.mean);
}

void handleGroup(Store &store, History &, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        fail(ERR_SYNTAX);
        return;
    }
    const Table *table = store.find(args[0]);
    if (table == nullptr) {
        fail(ERR_NO_TABLE);
        return;
    }
    int gidx = table->colIndex(args[1]);
    if (gidx < 0) {
        fail(ERR_NO_COL);
        return;
    }
    int vidx = table->colIndex(args[2]);
    if (vidx < 0) {
        fail(ERR_NO_COL);
        return;
    }
    const std::string &agg = args[3];
    if (agg != "sum" && agg != "avg" && agg != "min" && agg != "max" && agg != "count") {
        fail(ERR_BAD_AGG);
        return;
    }
    std::vector<GroupEntry> rows = groupRows(*table, gidx, vidx, agg);
    for (std::size_t i = 0; i < rows.size(); ++i) {
        std::printf("GROUP %lld %lld\n", rows[i].key, rows[i].value);
    }
    std::printf("END %d\n", static_cast<int>(rows.size()));
}

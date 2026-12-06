#include "app.hpp"

namespace {

struct SortItem {
    long long id;
    long long primary;
};

bool itemLess(const SortItem &a, const SortItem &b) {
    if (a.primary != b.primary) {
        return a.primary < b.primary;
    }
    return a.id < b.id;
}

}  // namespace

long long valueOf(const Table &table, long long id, int idx) {
    const Row *row = table.findRow(id);
    if (row == nullptr) {
        return 0;
    }
    return row->vals[static_cast<std::size_t>(idx)];
}

std::vector<long long> rankedIds(const Table &table, int idx, bool descending) {
    std::vector<SortItem> items;
    items.reserve(table.rows.size());
    for (std::size_t i = 0; i < table.rows.size(); ++i) {
        long long value = table.rows[i].vals[static_cast<std::size_t>(idx)];
        SortItem item;
        item.id = table.rows[i].id;
        item.primary = descending ? -value : value;
        items.push_back(item);
    }
    std::sort(items.begin(), items.end(), itemLess);
    std::vector<long long> ids;
    ids.reserve(items.size());
    for (std::size_t i = 0; i < items.size(); ++i) {
        ids.push_back(items[i].id);
    }
    return ids;
}

std::vector<TopEntry> topK(const Table &table, int idx, long long k) {
    std::vector<long long> ordered = rankedIds(table, idx, true);
    std::vector<TopEntry> picked;
    for (std::size_t i = 0; i < ordered.size(); ++i) {
        if (static_cast<long long>(picked.size()) >= k) {
            break;
        }
        TopEntry entry;
        entry.id = ordered[i];
        entry.value = valueOf(table, ordered[i], idx);
        picked.push_back(entry);
    }
    return picked;
}

void handleTop(Store &store, History &, const std::vector<std::string> &args) {
    if (args.size() != 3) {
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
    long long k = 0;
    if (!parseInteger(args[2], k) || k < 0) {
        fail(ERR_BAD_ARG);
        return;
    }
    std::vector<TopEntry> picked = topK(*table, idx, k);
    for (std::size_t i = 0; i < picked.size(); ++i) {
        std::printf("TOP %lld %lld\n", picked[i].id, picked[i].value);
    }
    std::printf("END %d\n", static_cast<int>(picked.size()));
}

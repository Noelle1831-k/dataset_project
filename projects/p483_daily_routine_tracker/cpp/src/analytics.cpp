#include "app.hpp"

#include <string>
#include <vector>

Totals aggregate(Store &store) {
    Totals out;
    out.count = 0;
    out.total_min = 0;
    out.mean = 0;
    out.ok = 0;
    out.skip = 0;
    out.best_streak = 0;
    out.best_id = "-";
    std::vector<Routine> records = store.sortedById();
    out.count = static_cast<int>(records.size());
    if (out.count == 0) {
        return out;
    }
    int best = -1;
    for (std::size_t i = 0; i < records.size(); i += 1) {
        const Routine &item = records[i];
        out.total_min += item.duration;
        out.ok += item.ok;
        out.skip += item.skip;
        if (item.streak > best) {
            best = item.streak;
            out.best_id = item.rid;
        } else if (item.streak == best && item.rid < out.best_id) {
            out.best_id = item.rid;
        }
    }
    out.best_streak = best;
    out.mean = out.total_min / out.count;
    return out;
}

std::string cmd_stats(Store &store) {
    Totals totals = aggregate(store);
    return "STATS " + std::to_string(totals.count) + " " + std::to_string(totals.total_min) +
        " " + std::to_string(totals.mean) + " " + std::to_string(totals.ok) + " " +
        std::to_string(totals.skip) + " " + std::to_string(totals.best_streak) + " " +
        totals.best_id;
}

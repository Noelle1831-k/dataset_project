#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
i64 median_of(vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

i64 percentile_90(vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    i64 size = static_cast<i64>(values.size());
    i64 rank = (9 * size + 9) / 10 - 1;
    if (rank < 0) {
        rank = 0;
    }
    return values[static_cast<size_t>(rank)];
}
}  // namespace

vector<string> engine::met_report(Registry &registry) {
    vector<Budget *> active = reg_active(registry);
    if (active.empty()) {
        return {"OK REPORT",
                "TOTAL limit=0 spent=0 usage_bp=0",
                "MEAN usage_bp=0",
                "MEDIAN usage_bp=0",
                "P90 usage_bp=0",
                "OUTLIERS count=0",
                "STATUS under=0 near=0 over=0",
                "TOP id=- usage_bp=0 limit=0"};
    }
    i64 limit_total = 0;
    i64 spent_total = 0;
    i64 under_count = 0;
    i64 near_count = 0;
    i64 over_count = 0;
    vector<i64> usages;
    Budget *best = active[0];
    i64 best_bp = dom_usage_bp(*best);
    for (Budget *budget : active) {
        i64 bp = dom_usage_bp(*budget);
        BudgetState state = dom_state_for(bp);
        limit_total += budget->limit;
        spent_total += budget->spent;
        usages.push_back(bp);
        if (state == BudgetState::Under) {
            under_count += 1;
        } else if (state == BudgetState::Near) {
            near_count += 1;
        } else {
            over_count += 1;
        }
        if (bp > best_bp || (bp == best_bp && budget->id < best->id)) {
            best = budget;
            best_bp = bp;
        }
    }
    i64 aggregate = (spent_total * 10000LL) / limit_total;
    i64 mean = 0;
    for (i64 bp : usages) {
        mean += bp;
    }
    mean /= static_cast<i64>(usages.size());
    i64 outliers = 0;
    for (i64 bp : usages) {
        if (bp >= kOutlierFloor) {
            outliers += 1;
        }
    }
    return {"OK REPORT",
            "TOTAL limit=" + to_string(limit_total) + " spent=" + to_string(spent_total) +
                    " usage_bp=" + to_string(aggregate),
            "MEAN usage_bp=" + to_string(mean),
            "MEDIAN usage_bp=" + to_string(median_of(usages)),
            "P90 usage_bp=" + to_string(percentile_90(usages)),
            "OUTLIERS count=" + to_string(outliers),
            "STATUS under=" + to_string(under_count) + " near=" + to_string(near_count) +
                    " over=" + to_string(over_count),
            "TOP id=" + best->id + " usage_bp=" + to_string(best_bp) +
                    " limit=" + to_string(best->limit)};
}

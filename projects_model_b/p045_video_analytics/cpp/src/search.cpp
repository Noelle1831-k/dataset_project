#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::srch_value(const Feed &feed, const string &metric, const string *cls) {
    vector<i64> totals = dom_totals(feed, cls);
    size_t index = 0;
    if (metric == "dwell") {
        index = 1;
    } else if (metric == "motion") {
        index = 2;
    }
    return totals[index];
}

vector<FilterRow> engine::srch_filter(const Registry &registry, const string *zone,
                                      const string *cls, const i64 *min_dwell,
                                      const i64 *max_conf) {
    vector<FilterRow> rows;
    for (const Feed *feed : registry.ordered()) {
        if (zone != nullptr && feed->zone != *zone) {
            continue;
        }
        if (max_conf != nullptr && feed->conf > *max_conf) {
            continue;
        }
        vector<i64> totals = dom_totals(*feed, cls);
        if (min_dwell != nullptr && totals[1] < *min_dwell) {
            continue;
        }
        FilterRow row;
        row.feed = feed;
        row.count = totals[0];
        row.dwell = totals[1];
        row.motion = totals[2];
        rows.push_back(row);
    }
    return rows;
}

vector<RankRow> engine::srch_leaderboard(const Registry &registry, const string &metric,
                                         i64 k, const string *zone, const string *cls) {
    vector<RankRow> rows;
    for (const Feed *feed : registry.ordered()) {
        if (zone != nullptr && feed->zone != *zone) {
            continue;
        }
        i64 value = srch_value(*feed, metric, cls);
        if (value <= 0) {
            continue;
        }
        rows.push_back(RankRow{feed->cam, value});
    }
    sort(rows.begin(), rows.end(), [](const RankRow &left, const RankRow &right) {
        if (left.value != right.value) {
            return left.value > right.value;
        }
        return left.cam < right.cam;
    });
    if (static_cast<i64>(rows.size()) > k) {
        rows.resize(static_cast<size_t>(k));
    }
    return rows;
}

vector<RankRow> engine::srch_outliers(const Registry &registry, const string &metric,
                                      const string *cls, i64 mean) {
    vector<RankRow> rows;
    if (mean <= 0) {
        return rows;
    }
    i64 limit = 2 * mean;
    for (const Feed *feed : registry.ordered()) {
        i64 value = srch_value(*feed, metric, cls);
        if (value > limit) {
            rows.push_back(RankRow{feed->cam, value});
        }
    }
    sort(rows.begin(), rows.end(), [](const RankRow &left, const RankRow &right) {
        if (left.value != right.value) {
            return left.value > right.value;
        }
        return left.cam < right.cam;
    });
    return rows;
}

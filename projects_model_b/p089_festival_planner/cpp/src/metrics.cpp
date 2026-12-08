#include "common.hpp"

using namespace std;
using namespace engine;

static i64 series_mean(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    return total / static_cast<i64>(values.size());
}

static i64 series_median(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

static i64 series_p90(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t rank = static_cast<size_t>((9 * ordered.size() + 9) / 10);
    return ordered[rank - 1];
}

void engine::met_print_summary(const Registry &reg) {
    vector<i64> fees;
    vector<i64> draws;
    for (size_t index : reg_active_indices(reg)) {
        fees.push_back(reg.artists[index].fee);
        draws.push_back(reg.artists[index].draw);
    }
    i64 draw_median = series_median(draws);
    int outliers = 0;
    for (i64 draw : draws) {
        if (draw > 2 * draw_median) {
            ++outliers;
        }
    }
    i64 profit = reg.total_revenue - reg.total_cost;
    cout << "SUMMARY day=" << reg.day << " lineup=" << reg.artists.size()
         << " active=" << draws.size() << " capacity=" << reg.capacity
         << " budget=" << reg.budget << " revenue=" << reg.total_revenue
         << " cost=" << reg.total_cost << " profit=" << profit
         << " attendance=" << reg.last_attendance
         << " satisfaction=" << reg.last_satisfaction
         << " genres=" << reg_genre_count(reg) << "\n";
    cout << "STATS fee_mean=" << series_mean(fees)
         << " fee_median=" << series_median(fees)
         << " draw_mean=" << series_mean(draws)
         << " draw_median=" << draw_median
         << " draw_p90=" << series_p90(draws)
         << " draw_outliers=" << outliers << "\n";
}

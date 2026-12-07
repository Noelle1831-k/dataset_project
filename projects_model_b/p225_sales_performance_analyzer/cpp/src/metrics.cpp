#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

i64 median_of(const vector<i64> &ordered) {
    size_t count = ordered.size();
    if (count == 0) {
        return 0;
    }
    if (count % 2 == 1) {
        return ordered[count / 2];
    }
    return (ordered[count / 2 - 1] + ordered[count / 2]) / 2;
}

i64 percentile(const vector<i64> &ordered, int pct) {
    if (ordered.empty()) {
        return 0;
    }
    size_t index = ((ordered.size() - 1) * static_cast<size_t>(pct)) / 100;
    return ordered[index];
}

}  // namespace

string engine::met_deal(const Deal &deal) {
    string line = "DEAL id=" + deal.id + " rep=" + deal.rep + " region=" + deal.region;
    line += " amount=" + to_string(deal.amount) + " units=" + to_string(deal.units);
    line += " status=" + deal.status;
    return line;
}

vector<string> engine::met_report(const Registry &registry) {
    int total = registry.size();
    int open_count = registry.count_status("OPEN");
    int closed_count = registry.count_status("CLOSED");
    int refunded_count = registry.count_status("REFUNDED");
    vector<i64> ordered;
    for (const Deal &deal : registry.all()) {
        if (deal.status == "CLOSED") {
            ordered.push_back(deal.amount);
        }
    }
    sort(ordered.begin(), ordered.end());
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 peak = 0;
    i64 threshold = 0;
    int outliers = 0;
    if (closed_count > 0 && !ordered.empty()) {
        mean = registry.revenue() / closed_count;
        median = median_of(ordered);
        p90 = percentile(ordered, 90);
        peak = ordered.back();
        threshold = 3 * mean;
        for (i64 value : ordered) {
            if (value > threshold) {
                outliers += 1;
            }
        }
    }
    vector<string> lines;
    lines.push_back("REPORT deals=" + to_string(total) + " open=" + to_string(open_count) +
                    " closed=" + to_string(closed_count) + " refunded=" + to_string(refunded_count));
    lines.push_back("REVENUE cents=" + to_string(registry.revenue()) + " units=" + to_string(registry.units()));
    lines.push_back("AMOUNT mean=" + to_string(mean) + " median=" + to_string(median) +
                    " p90=" + to_string(p90) + " max=" + to_string(peak));
    lines.push_back("OUTLIERS count=" + to_string(outliers) + " threshold=" + to_string(threshold));
    return lines;
}

vector<string> engine::met_selection(const vector<Deal> &deals) {
    vector<string> lines;
    lines.push_back("COUNT " + to_string(deals.size()));
    for (const Deal &deal : deals) {
        lines.push_back(met_deal(deal));
    }
    return lines;
}

vector<string> engine::met_leaderboard(const vector<Row> &rows) {
    vector<string> lines;
    lines.push_back("LEADERBOARD " + to_string(rows.size()));
    int position = 0;
    for (const Row &row : rows) {
        position += 1;
        lines.push_back("RANK " + to_string(position) + " rep=" + row.rep +
                        " revenue=" + to_string(row.revenue) + " deals=" + to_string(row.deals));
    }
    return lines;
}

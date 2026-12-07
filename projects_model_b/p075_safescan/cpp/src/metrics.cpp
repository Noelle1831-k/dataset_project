#include "common.hpp"

using namespace std;

namespace engine {

Stats compute_stats(const vector<Record> &rows) {
    Stats stats;
    stats.total = rows.size();
    i64 sum = 0;
    vector<i64> risks;
    risks.reserve(rows.size());
    for (const Record &rec : rows) {
        sum += rec.risk;
        risks.push_back(rec.risk);
        if (rec.risk <= CLEAN_MAX) {
            stats.counts.clean += 1;
        } else if (rec.risk <= SUSPECT_MAX) {
            stats.counts.suspect += 1;
        } else {
            stats.counts.infected += 1;
        }
        if (rec.quarantine != 0) {
            stats.counts.quarantined += 1;
        }
        if (rec.risk >= OUTLIER_RISK) {
            stats.outliers += 1;
        }
        if (drifted(rec)) {
            stats.drift_count += 1;
        }
    }
    if (stats.total == 0) {
        return stats;
    }
    sort(risks.begin(), risks.end());
    stats.mean = sum / static_cast<i64>(stats.total);
    stats.median = risks[(stats.total - 1) / 2];
    stats.p90 = risks[(9 * (stats.total - 1)) / 10];
    stats.max_risk = risks[stats.total - 1];
    return stats;
}

vector<string> format_report(const Stats &stats) {
    vector<string> lines;
    lines.push_back("count=" + to_string(stats.total));
    lines.push_back("clean=" + to_string(stats.counts.clean) +
                    " suspect=" + to_string(stats.counts.suspect) +
                    " infected=" + to_string(stats.counts.infected) +
                    " quarantined=" + to_string(stats.counts.quarantined));
    lines.push_back("meanrisk=" + to_string(stats.mean));
    lines.push_back("medianrisk=" + to_string(stats.median));
    lines.push_back("p90risk=" + to_string(stats.p90));
    lines.push_back("maxrisk=" + to_string(stats.max_risk));
    lines.push_back("outliers=" + to_string(stats.outliers));
    lines.push_back("drifted=" + to_string(stats.drift_count));
    return lines;
}

string format_record(const Record &rec) {
    return "id=" + rec.id +
           " path=" + rec.path +
           " size=" + to_string(rec.size_kb) +
           " risk=" + to_string(rec.risk) +
           " status=" + status_of(rec) +
           " quarantine=" + to_string(rec.quarantine) +
           " digest=" + rec.digest +
           " drift=" + to_string(seal_flag(rec));
}

}

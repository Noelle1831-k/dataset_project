#include "common.hpp"
using namespace std;
using namespace engine;

Summary engine::summarize_scores(const vector<i64> &scores) {
    Summary summary;
    if (scores.empty()) return summary;
    vector<i64> ordered = scores;
    sort(ordered.begin(), ordered.end());
    size_t count = ordered.size();
    for (i64 score : ordered) summary.total += score;
    summary.mean = summary.total / static_cast<i64>(count);
    summary.median = ordered[(count - 1) / 2];
    summary.p90 = ordered[(count - 1) * 90 / 100];
    return summary;
}

string engine::render_province(const Province &province) {
    return "PROVINCE id=" + province.pid + " owner=" + province.owner + " terrain=" + province.terrain +
        " garrison=" + to_string(province.garrison) + " value=" + to_string(province.value) +
        " status=" + province_status(province);
}

string engine::render_rank(int position, const OwnerRank &row) {
    return "RANK rank=" + to_string(position) + " owner=" + row.owner + " score=" + to_string(row.score) +
        " provinces=" + to_string(row.provinces) + " armies=" + to_string(row.armies) +
        " strength=" + to_string(row.strength) + " garrison=" + to_string(row.garrison);
}

string engine::report_header(const tuple<i64, i64, i64> &totals, size_t ranking_count, const Summary &summary) {
    return "OK REPORT owners=" + to_string(ranking_count) + " provinces=" + to_string(get<0>(totals)) +
        " armies=" + to_string(get<1>(totals)) + " mean_score=" + to_string(summary.mean) +
        " median_score=" + to_string(summary.median) + " p90_score=" + to_string(summary.p90);
}

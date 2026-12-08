#include "common.hpp"
using namespace std;
using namespace engine;

vector<string> engine::met_report(const Registry &reg) {
    size_t count = reg.count();
    if (count == 0) {
        return {"REPORT count=0 cases=0 mean_cov=0 median_cov=0 p90_cov=0 outliers=0"};
    }
    vector<Suite> rows = reg.all_rows();
    vector<i64> values;
    values.reserve(rows.size());
    i64 total_cov = 0;
    for (const Suite &row : rows) {
        values.push_back(row.coverage);
        total_cov += row.coverage;
    }
    sort(values.begin(), values.end());
    i64 mean_cov = total_cov / static_cast<i64>(count);
    i64 median_cov = values[(count - 1) / 2];
    i64 p90_cov = values[(9 * (count - 1)) / 10];
    vector<Suite> flagged;
    for (const Suite &row : rows) {
        if (row.coverage < mean_cov - 1500 || row.coverage > mean_cov + 1500) flagged.push_back(row);
    }
    sort(flagged.begin(), flagged.end(), [](const Suite &left, const Suite &right) {
        return left.sid < right.sid;
    });
    vector<string> lines{"REPORT count=" + to_string(count) + " cases="
        + to_string(reg.total_cases()) + " mean_cov=" + to_string(mean_cov)
        + " median_cov=" + to_string(median_cov) + " p90_cov=" + to_string(p90_cov)
        + " outliers=" + to_string(flagged.size())};
    for (const Suite &row : flagged) {
        lines.push_back("FLAG " + row.sid + " coverage=" + to_string(row.coverage));
    }
    return lines;
}

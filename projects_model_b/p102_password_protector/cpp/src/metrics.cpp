#include "../src/common.hpp"

using namespace std;
using namespace engine;

string engine::format_record(const Record& row) {
    string verdict = policy_ok(row) ? "OK" : "FAIL";
    ostringstream out;
    out << "REC id=" << row.ident << " service=" << row.service
        << " score=" << row.score << " status=" << row.status
        << " age=" << row.age << " version=" << row.version
        << " policy=" << verdict;
    return out.str();
}

string engine::format_rank(i64 rank, const Record& row) {
    ostringstream out;
    out << "RANK rank=" << rank << " id=" << row.ident
        << " score=" << row.score << " age=" << row.age
        << " status=" << row.status;
    return out.str();
}

i64 engine::median_value(const vector<i64>& values) {
    size_t count = values.size();
    if (count == 0) {
        return 0;
    }
    if (count % 2 == 1) {
        return values[count / 2];
    }
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}

i64 engine::percentile_nearest(const vector<i64>& values, i64 percent) {
    size_t count = values.size();
    if (count == 0) {
        return 0;
    }
    i64 rank = (percent * static_cast<i64>(count) + 99) / 100;
    i64 index = max(static_cast<i64>(0), rank - 1);
    index = min(static_cast<i64>(count) - 1, index);
    return values[static_cast<size_t>(index)];
}

AuditReport engine::compute_report(const Registry& registry) {
    AuditReport data;
    vector<Record> rows = registry.active_rows();
    vector<i64> scores;
    data.total = static_cast<i64>(rows.size());
    for (const Record& row : rows) {
        if (row.status == STRONG) {
            data.strong += 1;
        } else if (row.status == FAIR) {
            data.fair += 1;
        } else if (row.status == WEAK) {
            data.weak += 1;
        } else if (row.status == EXPIRED) {
            data.expired += 1;
        }
        scores.push_back(row.score);
        if (row.status == WEAK || row.status == EXPIRED) {
            data.at_risk += 1;
        }
    }
    sort(scores.begin(), scores.end());
    i64 total = 0;
    for (i64 value : scores) {
        total += value;
    }
    data.mean = data.total > 0 ? total / data.total : 0;
    data.median = median_value(scores);
    data.p90 = percentile_nearest(scores, 90);
    data.services = registry.service_count();
    return data;
}

vector<string> engine::render_report(const Registry& registry) {
    AuditReport data = compute_report(registry);
    return {
        "TOTAL " + to_string(data.total),
        "STRONG " + to_string(data.strong),
        "FAIR " + to_string(data.fair),
        "WEAK " + to_string(data.weak),
        "EXPIRED " + to_string(data.expired),
        "AT_RISK " + to_string(data.at_risk),
        "MEAN " + to_string(data.mean),
        "MEDIAN " + to_string(data.median),
        "P90 " + to_string(data.p90),
        "SERVICES " + to_string(data.services),
    };
}

#include "common.hpp"
using namespace std;
using namespace engine;

static string row_line(const Suite &row) {
    return "ROW " + row.sid + " kind=" + row.kind + " cases=" + to_string(row.cases)
        + " coverage=" + to_string(row.coverage);
}

i64 engine::met_score(const Suite &row, const string &metric) {
    if (metric == "coverage") return row.coverage;
    if (metric == "cases") return row.cases;
    return ((10000 - row.coverage) * row.cases) / 1000;
}

vector<string> engine::srch_filter(const Registry &reg, const Fields &fields) {
    lex_require_subset(fields, {"kind", "min_cov", "max_cases", "order", "limit"});
    string kind = lex_has(fields, "kind") ? lex_value(fields, "kind") : "";
    if (!kind.empty() && !(kind == "unit" || kind == "integration" || kind == "edge" || kind == "stress")) {
        fail(Status::BadArg);
    }
    i64 min_cov = lex_has(fields, "min_cov") ? lex_int(lex_value(fields, "min_cov"), 0, 10000) : 0;
    i64 max_cases = lex_has(fields, "max_cases") ? lex_int(lex_value(fields, "max_cases"), 0, 100000) : 100000;
    string order = lex_has(fields, "order") ? lex_value(fields, "order") : "id";
    if (!(order == "id" || order == "cases" || order == "coverage"
          || order == "cases_desc" || order == "coverage_desc")) fail(Status::BadArg);
    i64 limit = lex_has(fields, "limit") ? lex_int(lex_value(fields, "limit"), 1, 100) : 20;
    vector<Suite> rows;
    for (const Suite &row : reg.all_rows()) {
        if (!kind.empty() && row.kind != kind) continue;
        if (row.coverage < min_cov || row.cases > max_cases) continue;
        rows.push_back(row);
    }
    sort(rows.begin(), rows.end(), [&order](const Suite &left, const Suite &right) {
        i64 primary = 0;
        if (order == "cases") primary = left.cases - right.cases;
        if (order == "coverage") primary = left.coverage - right.coverage;
        if (order == "cases_desc") primary = right.cases - left.cases;
        if (order == "coverage_desc") primary = right.coverage - left.coverage;
        if (primary != 0) return primary < 0;
        return left.sid < right.sid;
    });
    size_t selected = min(rows.size(), static_cast<size_t>(limit));
    vector<string> lines{"FILTER " + to_string(selected)};
    for (size_t index = 0; index < selected; ++index) lines.push_back(row_line(rows[index]));
    return lines;
}

vector<string> engine::srch_rank(const Registry &reg, const Fields &fields) {
    lex_require_subset(fields, {"metric", "limit"});
    string metric = lex_has(fields, "metric") ? lex_value(fields, "metric") : "coverage";
    if (!(metric == "coverage" || metric == "cases" || metric == "deficit")) fail(Status::BadArg);
    i64 limit = lex_has(fields, "limit") ? lex_int(lex_value(fields, "limit"), 1, 100) : 5;
    vector<pair<i64, string>> scored;
    for (const Suite &row : reg.all_rows()) scored.push_back({met_score(row, metric), row.sid});
    sort(scored.begin(), scored.end(), [](const pair<i64, string> &left, const pair<i64, string> &right) {
        if (left.first != right.first) return left.first > right.first;
        return left.second < right.second;
    });
    size_t selected = min(scored.size(), static_cast<size_t>(limit));
    vector<string> lines{"RANK " + to_string(selected)};
    for (size_t index = 0; index < selected; ++index) {
        lines.push_back("ROW " + to_string(index + 1) + " id=" + scored[index].second
            + " score=" + to_string(scored[index].first));
    }
    return lines;
}

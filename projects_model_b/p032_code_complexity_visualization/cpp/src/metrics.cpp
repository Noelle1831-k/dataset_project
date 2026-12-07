#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
i64 metric_value(const Snippet& snippet, const std::string& metric) {
    if (metric == "loc") return snippet.loc;
    if (metric == "cyclo") return snippet.cyclo;
    if (metric == "depth") return snippet.depth;
    if (metric == "dup") return snippet.dup;
    return snippet.risk;
}
}  // namespace

std::string engine::met_snippet_line(const Snippet& snippet) {
    return "SNIPPET id=" + snippet.ident + " lang=" + snippet.lang +
           " loc=" + to_string(snippet.loc) + " cyclo=" + to_string(snippet.cyclo) +
           " depth=" + to_string(snippet.depth) + " dup=" + to_string(snippet.dup) +
           " risk=" + to_string(snippet.risk) + " grade=" + snippet.grade;
}

std::vector<std::string> engine::met_filter(const std::vector<Snippet>& items) {
    vector<string> lines;
    lines.push_back("FILTER count=" + to_string(static_cast<i64>(items.size())));
    for (const Snippet& snippet : items) lines.push_back(met_snippet_line(snippet));
    return lines;
}

std::vector<std::string> engine::met_leaderboard(const std::vector<Snippet>& items,
                                                 const LeaderSpec& spec) {
    vector<string> lines;
    lines.push_back("LEADERBOARD metric=" + spec.metric + " top=" +
                    to_string(spec.top) + " order=" + spec.order + " count=" +
                    to_string(static_cast<i64>(items.size())));
    for (size_t index = 0; index < items.size(); ++index) {
        const Snippet& snippet = items[index];
        lines.push_back("RANK rank=" + to_string(static_cast<i64>(index + 1)) +
                        " id=" + snippet.ident + " value=" +
                        to_string(metric_value(snippet, spec.metric)) +
                        " risk=" + to_string(snippet.risk) +
                        " grade=" + snippet.grade);
    }
    return lines;
}

i64 engine::met_median(std::vector<i64> values) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

i64 engine::met_p90(std::vector<i64> values) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    i64 count = static_cast<i64>(values.size());
    i64 rank = (90 * count + 99) / 100;
    i64 index = max<i64>(0, rank - 1);
    return values[static_cast<size_t>(index)];
}

std::vector<std::string> engine::met_report(const std::vector<Snippet>& items) {
    i64 count = static_cast<i64>(items.size());
    i64 loc_total = 0, cyclo_total = 0, depth_total = 0, dup_total = 0;
    i64 risk_total = 0;
    vector<i64> risks;
    i64 lower = 0, medium = 0, high = 0, critical = 0;
    for (const Snippet& snippet : items) {
        loc_total += snippet.loc;
        cyclo_total += snippet.cyclo;
        depth_total += snippet.depth;
        dup_total += snippet.dup;
        risk_total += snippet.risk;
        risks.push_back(snippet.risk);
        if (snippet.grade == "CRITICAL") critical += 1;
        else if (snippet.grade == "HIGH") high += 1;
        else if (snippet.grade == "MEDIUM") medium += 1;
        else lower += 1;
    }
    i64 average = count == 0 ? 0 : risk_total / count;
    i64 peak = 0;
    for (i64 risk : risks) peak = max(peak, risk);
    string summary = "REPORT count=" + to_string(count) +
        " loc_total=" + to_string(loc_total) +
        " cyclo_total=" + to_string(cyclo_total) +
        " depth_total=" + to_string(depth_total) +
        " dup_total=" + to_string(dup_total) +
        " risk_avg=" + to_string(average) +
        " risk_median=" + to_string(met_median(risks)) +
        " risk_p90=" + to_string(met_p90(risks)) +
        " max_risk=" + to_string(peak) +
        " critical=" + to_string(critical) + " high=" + to_string(high) +
        " medium=" + to_string(medium) + " low=" + to_string(lower);
    vector<string> lines;
    lines.push_back(summary);
    if (items.empty()) {
        lines.push_back("TOP id=none risk=0 grade=NONE");
        return lines;
    }
    const Snippet* hotspot = &items[0];
    for (const Snippet& snippet : items) {
        if (snippet.risk > hotspot->risk ||
            (snippet.risk == hotspot->risk && snippet.ident < hotspot->ident)) {
            hotspot = &snippet;
        }
    }
    lines.push_back("TOP id=" + hotspot->ident + " risk=" +
                    to_string(hotspot->risk) + " grade=" + hotspot->grade);
    return lines;
}

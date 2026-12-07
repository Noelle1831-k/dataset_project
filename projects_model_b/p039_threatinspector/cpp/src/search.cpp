#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
int compare_records(const ThreatRecord &left, const ThreatRecord &right,
                    const string &sort_key, bool descending) {
    i64 first = 0;
    i64 second = 0;
    if (sort_key == "SCORE") {
        first = left.score;
        second = right.score;
    }
    if (sort_key == "NAME") {
        if (left.name < right.name) return descending ? 1 : -1;
        if (left.name > right.name) return descending ? -1 : 1;
    } else if (sort_key == "ID") {
        if (left.id < right.id) return descending ? 1 : -1;
        if (left.id > right.id) return descending ? -1 : 1;
    } else {
        if (first < second) return descending ? 1 : -1;
        if (first > second) return descending ? -1 : 1;
    }
    if (left.id < right.id) return -1;
    if (left.id > right.id) return 1;
    return 0;
}
}  // namespace

vector<string> engine::filter_records(
        const Registry &registry, const map<string, string> &args) {
    require_keys(args, {"kind", "verdict", "min", "max", "sort", "order", "limit"}, {});
    string kind;
    string verdict;
    bool has_kind = false;
    bool has_verdict = false;
    if (args.count("kind") != 0) {
        kind = normalize_enum(args.at("kind"), kind_values(), "KIND");
        has_kind = true;
    }
    if (args.count("verdict") != 0) {
        verdict = normalize_enum(args.at("verdict"), verdict_values(), "VERDICT");
        has_verdict = true;
    }
    const i64 minimum = optional_int(args, "min", 0);
    const i64 maximum = optional_int(args, "max", 10000);
    if (minimum < 0 || maximum > 10000 || minimum > maximum) {
        throw EngineError("RANGE");
    }
    const string sort_key = args.count("sort") ? upper_copy(args.at("sort")) : "ID";
    if (sort_key != "SCORE" && sort_key != "ID" && sort_key != "NAME") {
        throw EngineError("SYNTAX");
    }
    const string order = args.count("order") ? upper_copy(args.at("order")) : "ASC";
    if (order != "ASC" && order != "DESC") throw EngineError("SYNTAX");
    const i64 limit = optional_int(args, "limit", 50);
    if (limit < 1 || limit > 100) throw EngineError("RANGE");

    vector<ThreatRecord> rows;
    for (const ThreatRecord &record : registry.ordered()) {
        if (has_kind && record.kind != kind) continue;
        if (has_verdict && record.verdict != verdict) continue;
        if (record.score < minimum || record.score > maximum) continue;
        rows.push_back(record);
    }
    const bool descending = order == "DESC";
    sort(rows.begin(), rows.end(),
         [&sort_key, descending](const ThreatRecord &a, const ThreatRecord &b) {
             return compare_records(a, b, sort_key, descending) < 0;
         });
    const size_t emitted_count = min(rows.size(), static_cast<size_t>(limit));
    vector<string> lines;
    lines.push_back("ROWS " + to_string(emitted_count));
    for (size_t i = 0; i < emitted_count; ++i) {
        const ThreatRecord &record = rows[i];
        ostringstream line;
        line << "ROW id=" << record.id << " name=" << record.name
             << " kind=" << record.kind << " score=" << record.score
             << " verdict=" << record.verdict
             << " band=" << risk_band(record.score)
             << " alert=" << (is_alert(record) ? 1 : 0);
        lines.push_back(line.str());
    }
    return lines;
}

vector<string> engine::leaderboard(
        const Registry &registry, const map<string, string> &args) {
    require_keys(args, {"k", "kind"}, {});
    const i64 top = optional_int(args, "k", 5);
    if (top < 1 || top > 20) throw EngineError("RANGE");
    string kind;
    bool has_kind = false;
    if (args.count("kind") != 0) {
        kind = normalize_enum(args.at("kind"), kind_values(), "KIND");
        has_kind = true;
    }
    vector<ThreatRecord> rows;
    for (const ThreatRecord &record : registry.ordered()) {
        if (!has_kind || record.kind == kind) rows.push_back(record);
    }
    sort(rows.begin(), rows.end(),
         [](const ThreatRecord &a, const ThreatRecord &b) {
             return compare_records(a, b, "SCORE", true) < 0;
         });
    const size_t emitted_count = min(rows.size(), static_cast<size_t>(top));
    vector<string> lines;
    lines.push_back("RANK " + to_string(emitted_count));
    for (size_t i = 0; i < emitted_count; ++i) {
        const ThreatRecord &record = rows[i];
        ostringstream line;
        line << "RANK " << (i + 1) << " id=" << record.id
             << " name=" << record.name << " score=" << record.score
             << " verdict=" << record.verdict
             << " band=" << risk_band(record.score);
        lines.push_back(line.str());
    }
    return lines;
}

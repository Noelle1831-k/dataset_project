#include "common.hpp"
using namespace std;
using namespace engine;
namespace engine {

vector<IssueRec> srch_filter(const Registry &registry, const Args &args) {
    lex_only(args, {"file", "lang", "severity", "rule", "minline", "maxline", "sort", "limit"});
    string file_id = lex_optional(args, "file", "");
    if (!file_id.empty()) reg_file(registry, file_id);
    string lang = lex_optional(args, "lang", "");
    if (!lang.empty() && lang != "py" && lang != "js" && lang != "cpp" && lang != "c") throw EngineError("ARG");
    string severity = lex_optional(args, "severity", "");
    if (!severity.empty()) dom_weight(severity);
    string rule = lex_optional(args, "rule", "");
    if (!rule.empty() && !lex_rule(rule)) throw EngineError("ARG");
    i64 low = lex_int(lex_optional(args, "minline", "0"), 0, 1000000);
    i64 high = lex_int(lex_optional(args, "maxline", "1000000"), 0, 1000000);
    if (low > high) throw EngineError("RANGE");
    string order = lex_optional(args, "sort", "id");
    if (order != "id" && order != "risk" && order != "line") throw EngineError("ARG");
    i64 limit = lex_int(lex_optional(args, "limit", "500"), 1, 500);
    vector<IssueRec> found;
    for (const auto &pair : registry.issues) {
        const IssueRec &record = pair.second;
        const FileRec &source = reg_file(registry, record.file_id);
        if (!file_id.empty() && record.file_id != file_id) continue;
        if (!lang.empty() && source.lang != lang) continue;
        if (!severity.empty() && record.severity != severity) continue;
        if (!rule.empty() && record.rule != rule) continue;
        if (record.line < low || record.line > high) continue;
        found.push_back(record);
    }
    std::sort(found.begin(), found.end(), [&order](const IssueRec &a, const IssueRec &b) {
        if (order == "risk") {
            i64 aw = dom_weight(a.severity), bw = dom_weight(b.severity);
            if (aw != bw) return aw > bw;
        } else if (order == "line" && a.line != b.line) {
            return a.line < b.line;
        }
        if (order == "line" && a.file_id != b.file_id) return a.file_id < b.file_id;
        return a.id < b.id;
    });
    if (static_cast<i64>(found.size()) > limit) found.resize(static_cast<size_t>(limit));
    return found;
}

vector<RankRow> srch_rank(const Registry &registry, i64 top) {
    vector<RankRow> rows;
    for (const auto &pair : registry.files) {
        const FileRec &source = pair.second;
        RankRow row;
        row.file_id = source.id;
        for (const auto &item : registry.issues) {
            if (item.second.file_id == source.id) {
                row.open += 1;
                row.risk += dom_weight(item.second.severity);
            }
        }
        if (row.open > 0) rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), [](const RankRow &a, const RankRow &b) {
        if (a.risk != b.risk) return a.risk > b.risk;
        if (a.open != b.open) return a.open > b.open;
        return a.file_id < b.file_id;
    });
    if (static_cast<i64>(rows.size()) > top) rows.resize(static_cast<size_t>(top));
    return rows;
}
} // namespace engine

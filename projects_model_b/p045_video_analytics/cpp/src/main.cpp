#include "common.hpp"

#include <iostream>

using namespace std;
using namespace engine;

namespace {

const vector<string> kMetrics = {"count", "dwell", "motion"};

bool known_metric(const string &metric) {
    return find(kMetrics.begin(), kMetrics.end(), metric) != kMetrics.end();
}

string decode_metric(const Lexed &lexed) {
    string metric = lex_take(lexed, "metric");
    if (!known_metric(metric)) {
        throw LexError{Status::BadArg, "field=metric"};
    }
    return metric;
}

void optional_label(const Lexed &lexed, const string &key, string &storage, const string *&out) {
    const string *raw = lex_optional(lexed, key);
    if (raw != nullptr) {
        storage = lex_label(*raw, key);
        out = &storage;
    }
}

void optional_int(const Lexed &lexed, const string &key, i64 low, i64 high,
                  i64 &storage, const i64 *&out) {
    const string *raw = lex_optional(lexed, key);
    if (raw != nullptr) {
        storage = lex_int(*raw, low, high, key);
        out = &storage;
    }
}

vector<string> run_filter(const Registry &registry, const Lexed &lexed) {
    lex_check_keys(lexed, {"zone", "cls", "min_dwell", "max_conf"});
    string zone_storage;
    string cls_storage;
    i64 dwell_storage = 0;
    i64 conf_storage = 0;
    const string *zone = nullptr;
    const string *cls = nullptr;
    const i64 *min_dwell = nullptr;
    const i64 *max_conf = nullptr;
    optional_label(lexed, "zone", zone_storage, zone);
    optional_label(lexed, "cls", cls_storage, cls);
    optional_int(lexed, "min_dwell", 0, 600000, dwell_storage, min_dwell);
    optional_int(lexed, "max_conf", 0, 10000, conf_storage, max_conf);
    vector<FilterRow> rows = srch_filter(registry, zone, cls, min_dwell, max_conf);
    vector<string> lines = {met_filter_header(static_cast<i64>(rows.size()))};
    for (const FilterRow &row : rows) {
        lines.push_back(met_feed_row(*row.feed, row.count, row.dwell, row.motion));
    }
    return lines;
}

vector<string> run_leaderboard(const Registry &registry, const Lexed &lexed) {
    lex_check_keys(lexed, {"metric", "k", "zone", "cls"});
    string metric = decode_metric(lexed);
    i64 k = lex_int(lex_take(lexed, "k"), 1, 10, "k");
    string zone_storage;
    string cls_storage;
    const string *zone = nullptr;
    const string *cls = nullptr;
    optional_label(lexed, "zone", zone_storage, zone);
    optional_label(lexed, "cls", cls_storage, cls);
    vector<RankRow> rows = srch_leaderboard(registry, metric, k, zone, cls);
    vector<string> lines = {met_leaderboard_header(metric, static_cast<i64>(rows.size()))};
    for (size_t index = 0; index < rows.size(); ++index) {
        lines.push_back(met_rank(static_cast<i64>(index) + 1, rows[index]));
    }
    return lines;
}

vector<string> run_report(const Registry &registry, const Lexed &lexed) {
    lex_check_keys(lexed, {"metric", "cls"});
    string metric = decode_metric(lexed);
    string cls_storage;
    const string *cls = nullptr;
    optional_label(lexed, "cls", cls_storage, cls);
    vector<RankRow> outliers;
    MetStats stats = met_report(registry, metric, cls, outliers);
    vector<string> lines = {met_report_line(metric, stats)};
    for (const RankRow &row : outliers) {
        lines.push_back(met_outlier(row));
    }
    return lines;
}

vector<string> dispatch(OperationEngine &engine, Registry &registry, const Lexed &lexed) {
    if (lexed.cmd == "REGISTER") {
        return engine.register_feed(lexed);
    }
    if (lexed.cmd == "INGEST") {
        return engine.ingest(lexed);
    }
    if (lexed.cmd == "UPDATE") {
        return engine.update_feed(lexed);
    }
    if (lexed.cmd == "REMOVE") {
        return engine.remove_feed(lexed);
    }
    if (lexed.cmd == "ROLLBACK") {
        return engine.rollback(lexed);
    }
    if (lexed.cmd == "FILTER") {
        return run_filter(registry, lexed);
    }
    if (lexed.cmd == "LEADERBOARD") {
        return run_leaderboard(registry, lexed);
    }
    if (lexed.cmd == "REPORT") {
        return run_report(registry, lexed);
    }
    throw LexError{Status::Unknown, "cmd=" + lexed.cmd};
}

}  // namespace

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        size_t first = line.find_first_not_of(" \t\r\n\v\f");
        if (first == string::npos) {
            continue;
        }
        size_t last = line.find_last_not_of(" \t\r\n\v\f");
        string text = line.substr(first, last - first + 1);
        try {
            Lexed lexed = lex_split(text);
            if (lexed.cmd == "EXIT" || lexed.cmd == "QUIT") {
                break;
            }
            vector<string> lines = dispatch(engine, registry, lexed);
            for (const string &out : lines) {
                cout << out << '\n';
            }
        } catch (const LexError &error) {
            cout << lex_render(error) << '\n';
        }
    }
    return 0;
}

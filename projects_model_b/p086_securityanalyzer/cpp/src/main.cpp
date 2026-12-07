#include "common.hpp"

using namespace std;

namespace engine {

Cli::Cli() : engine(&registry, &journal) {}

OpResult Cli::do_filter(const Fields &fields) {
    if (extra_keys(fields, {"sev", "asset", "status", "cvss_min"})) {
        return OpResult::fail("SYNTAX");
    }
    Query query;
    if (fields.has("sev")) {
        vector<string> choices{"LOW", "MED", "HIGH", "CRIT"};
        if (!decode_upper(fields.get("sev"), choices, query.sev)) {
            return OpResult::fail("ARG");
        }
    }
    if (fields.has("asset")) {
        if (!decode_word(fields.get("asset"), 64, query.asset_id)) {
            return OpResult::fail("ARG");
        }
        if (registry.find(query.asset_id) == nullptr) {
            return OpResult::fail("NOT_FOUND");
        }
    }
    if (fields.has("status")) {
        string status = fields.get("status");
        for (size_t i = 0; i < status.size(); ++i) {
            status[i] = static_cast<char>(toupper(static_cast<unsigned char>(status[i])));
        }
        if (status == "OPEN") {
            query.status = 0;
        } else if (status == "CLOSED") {
            query.status = 1;
        } else {
            return OpResult::fail("ARG");
        }
    }
    if (fields.has("cvss_min")) {
        if (!decode_int(fields.get("cvss_min"), query.cvss_min)) {
            return OpResult::fail("ARG");
        }
        if (!in_range(query.cvss_min, 0, 100)) {
            return OpResult::fail("RANGE");
        }
        query.has_cvss = true;
    }
    vector<Finding> rows = filter_rows(registry, query);
    if (rows.empty()) {
        return OpResult::output({"NONE"});
    }
    i64 opened = 0;
    i64 risk_sum = 0;
    row_totals(rows, opened, risk_sum);
    vector<string> lines;
    for (const Finding &row : rows) {
        lines.push_back(format_finding(row));
    }
    lines.push_back("FILTER count=" + to_string(rows.size()) + " open=" + to_string(opened) +
                    " risk=" + to_string(risk_sum));
    return OpResult::output(lines);
}

OpResult Cli::do_report(const Fields &fields) {
    if (extra_keys(fields, {"asset"})) {
        return OpResult::fail("SYNTAX");
    }
    vector<string> lines;
    if (!fields.has("asset")) {
        for (const auto &pair : registry.assets) {
            lines.push_back(format_asset(pair.second));
        }
        lines.push_back("SUMMARY assets=" + to_string(registry.count_assets()) +
                        " findings=" + to_string(registry.count_findings()) +
                        " open=" + to_string(registry.count_open()) +
                        " total_risk=" + to_string(registry.total_risk()));
        return OpResult::output(lines);
    }
    string asset_id;
    if (!decode_word(fields.get("asset"), 64, asset_id)) {
        return OpResult::fail("ARG");
    }
    const Asset *asset = registry.find(asset_id);
    if (asset == nullptr) {
        return OpResult::fail("NOT_FOUND");
    }
    lines.push_back(format_asset(*asset));
    for (const auto &pair : asset->findings) {
        lines.push_back(format_finding(pair.second));
    }
    i64 opened = 0;
    i64 risk_sum = 0;
    row_totals(asset->open_rows(), opened, risk_sum);
    lines.push_back("SUMMARY findings=" + to_string(asset->findings.size()) +
                    " open=" + to_string(opened) + " risk=" + to_string(risk_sum));
    return OpResult::output(lines);
}

OpResult Cli::do_leaderboard(const Fields &fields) {
    if (extra_keys(fields, {"n"})) {
        return OpResult::fail("SYNTAX");
    }
    i64 limit = 5;
    if (fields.has("n")) {
        if (!decode_int(fields.get("n"), limit)) {
            return OpResult::fail("ARG");
        }
        if (!in_range(limit, 1, 100)) {
            return OpResult::fail("RANGE");
        }
    }
    vector<Ranked> ranked = leaderboard(registry, limit);
    vector<string> lines;
    vector<i64> values;
    for (size_t i = 0; i < ranked.size(); ++i) {
        lines.push_back("RANK pos=" + to_string(i + 1) + " id=" + ranked[i].asset->id +
                        " host=" + ranked[i].asset->host + " risk=" + to_string(ranked[i].risk) +
                        " open=" + to_string(ranked[i].open) +
                        " posture=" + to_string(ranked[i].asset->posture()));
        values.push_back(ranked[i].risk);
    }
    lines.push_back(format_stats(summarise(values)));
    return OpResult::output(lines);
}

OpResult Cli::do_rollback(const Fields &fields) {
    if (extra_keys(fields, {"n"})) {
        return OpResult::fail("SYNTAX");
    }
    i64 count = 1;
    if (fields.has("n")) {
        if (!decode_int(fields.get("n"), count)) {
            return OpResult::fail("ARG");
        }
        if (!in_range(count, 1, 1000)) {
            return OpResult::fail("RANGE");
        }
    }
    size_t available = journal.size();
    if (available == 0) {
        return OpResult::fail("EMPTY");
    }
    if (static_cast<size_t>(count) > available) {
        return OpResult::fail("RANGE");
    }
    size_t done = journal.rollback(static_cast<size_t>(count));
    return OpResult::output({"ROLLBACK undone=" + to_string(done) +
                             " remaining=" + to_string(journal.size())});
}

bool Cli::dispatch(const string &line, OpResult &result, bool &stop) {
    stop = false;
    ParseResult parsed = parse_line(line);
    if (!parsed.ok) {
        result = OpResult::fail("SYNTAX");
        return false;
    }
    const string &command = parsed.command;
    if (command == "EXIT" || command == "QUIT") {
        if (!parsed.fields.kv.empty()) {
            result = OpResult::fail("SYNTAX");
            return false;
        }
        stop = true;
        result = OpResult::output({});
        return true;
    }
    if (command == "REGISTER") {
        result = engine.do_register(parsed.fields);
    } else if (command == "FINDING") {
        result = engine.do_finding(parsed.fields);
    } else if (command == "PATCH") {
        result = engine.do_patch(parsed.fields);
    } else if (command == "FILTER") {
        result = do_filter(parsed.fields);
    } else if (command == "REPORT") {
        result = do_report(parsed.fields);
    } else if (command == "LEADERBOARD") {
        result = do_leaderboard(parsed.fields);
    } else if (command == "ROLLBACK") {
        result = do_rollback(parsed.fields);
    } else {
        result = OpResult::fail("SYNTAX");
        return false;
    }
    return result.ok;
}

}  // namespace engine

namespace {

string trim_line(const string &line) {
    size_t begin = 0;
    while (begin < line.size() && isspace(static_cast<unsigned char>(line[begin]))) {
        ++begin;
    }
    size_t end = line.size();
    while (end > begin && isspace(static_cast<unsigned char>(line[end - 1]))) {
        --end;
    }
    return line.substr(begin, end - begin);
}

}  // namespace

int main() {
    engine::Cli cli;
    string line;
    while (getline(cin, line)) {
        string text = trim_line(line);
        if (text.empty()) {
            continue;
        }
        engine::OpResult result;
        bool stop = false;
        cli.dispatch(text, result, stop);
        if (result.ok) {
            for (size_t i = 0; i < result.lines.size(); ++i) {
                cout << result.lines[i] << "\n";
            }
        } else {
            cout << "ERR " << result.code << "\n";
        }
        if (stop) {
            break;
        }
    }
    return 0;
}

#include "common.hpp"

using namespace std;
using namespace engine;

static const set<string> metric_names = {
    "cyclomatic", "nesting", "duplication", "loc"
};

static bool metric_range(const string &key, i64 &low, i64 &high) {
    if (key == "cyclomatic") { low = 1; high = 1000; return true; }
    if (key == "nesting") { low = 0; high = 50; return true; }
    if (key == "duplication") { low = 0; high = 10000; return true; }
    if (key == "loc") { low = 1; high = 100000; return true; }
    return false;
}

Result engine::ok_lines(const vector<string> &lines) {
    Result result;
    result.lines = lines;
    return result;
}

Result engine::error_result(Status status) {
    Result result;
    result.ok = false;
    result.lines.push_back(string("ERR ") + status_code(status));
    return result;
}

Result OperationEngine::execute(const string &command,
                                const map<string, string> &fields) {
    if (command == "REGISTER") return reg_register(fields);
    if (command == "UPDATE") return reg_update(fields);
    if (command == "REMOVE") return reg_remove(fields);
    if (command == "ROLLBACK") return reg_rollback(fields);
    if (command == "INSPECT") return reg_inspect(fields);
    if (command == "LEADERBOARD") return reg_leaderboard(fields);
    if (command == "REPORT") return reg_report(fields);
    return error_result(Status::Unknown);
}

Result OperationEngine::reg_register(const map<string, string> &fields) {
    set<string> allowed = metric_names;
    allowed.insert("id");
    if (!lex_has_exact_keys(fields, allowed)) return error_result(Status::BadArg);
    auto ident = fields.find("id");
    if (ident == fields.end() || !lex_identifier(ident->second)) {
        return error_result(Status::BadArg);
    }
    Record record;
    record.ident = ident->second;
    for (const string &key : metric_names) {
        auto value = fields.find(key);
        if (value == fields.end()) return error_result(Status::BadArg);
        i64 low = 0, high = 0, parsed = 0;
        metric_range(key, low, high);
        Status status = lex_parse_int(value->second, low, high, parsed);
        if (status != Status::Ok) return error_result(status);
        if (key == "cyclomatic") record.cyclomatic = parsed;
        else if (key == "nesting") record.nesting = parsed;
        else if (key == "duplication") record.duplication = parsed;
        else record.loc = parsed;
    }
    if (!registry_.insert(record)) return error_result(Status::Duplicate);
    journal_.record("REGISTER", Record{}, record, false, true);
    vector<string> lines = {"OK REGISTER id=" + record.ident + " score=" +
        to_string(record.score()) + " risk=" + record.risk()};
    return ok_lines(lines);
}

Result OperationEngine::reg_update(const map<string, string> &fields) {
    set<string> allowed = metric_names;
    allowed.insert("id");
    if (!lex_has_exact_keys(fields, allowed)) return error_result(Status::BadArg);
    auto ident = fields.find("id");
    if (ident == fields.end()) return error_result(Status::BadArg);
    const Record *found = registry_.find(ident->second);
    if (found == nullptr) return error_result(Status::NotFound);
    Record base = *found;
    map<string, i64> updates;
    for (const string &key : metric_names) {
        auto value = fields.find(key);
        if (value == fields.end()) continue;
        i64 low = 0, high = 0, parsed = 0;
        metric_range(key, low, high);
        Status status = lex_parse_int(value->second, low, high, parsed);
        if (status != Status::Ok) return error_result(status);
        updates[key] = parsed;
    }
    if (updates.empty()) return error_result(Status::BadArg);
    Record revised = revised_record(base, updates);
    registry_.put(revised);
    journal_.record("UPDATE", base, revised, true, false);
    vector<string> lines = {"OK UPDATE id=" + revised.ident + " score=" +
        to_string(revised.score()) + " risk=" + revised.risk() +
        " revisions=" + to_string(revised.revisions)};
    return ok_lines(lines);
}

Result OperationEngine::reg_remove(const map<string, string> &fields) {
    set<string> allowed = {"id"};
    if (!lex_has_exact_keys(fields, allowed)) return error_result(Status::BadArg);
    auto ident = fields.find("id");
    if (ident == fields.end()) return error_result(Status::BadArg);
    const Record *found = registry_.find(ident->second);
    if (found == nullptr) return error_result(Status::NotFound);
    Record base = *found;
    registry_.discard(base.ident);
    journal_.record("REMOVE", base, Record{}, true, false);
    return ok_lines({"OK REMOVE id=" + base.ident});
}

Result OperationEngine::reg_rollback(const map<string, string> &fields) {
    set<string> allowed = {"steps"};
    if (!lex_has_exact_keys(fields, allowed)) return error_result(Status::BadArg);
    i64 parsed = 1;
    auto steps = fields.find("steps");
    if (steps != fields.end()) {
        Status status = lex_parse_int(steps->second, 1, 100, parsed);
        if (status != Status::Ok) return error_result(status);
    }
    int applied = 0;
    Status status = journal_.rollback(registry_, static_cast<int>(parsed), applied);
    if (status != Status::Ok) return error_result(status);
    return ok_lines({"OK ROLLBACK steps=" + to_string(parsed) +
                     " applied=" + to_string(applied)});
}

Result OperationEngine::reg_inspect(const map<string, string> &fields) {
    set<string> allowed = {"id"};
    if (!lex_has_exact_keys(fields, allowed)) return error_result(Status::BadArg);
    auto ident = fields.find("id");
    if (ident == fields.end()) return error_result(Status::BadArg);
    const Record *found = registry_.find(ident->second);
    if (found == nullptr) return error_result(Status::NotFound);
    return ok_lines({metrics_inspection(*found)});
}

Result OperationEngine::reg_leaderboard(const map<string, string> &fields) {
    set<string> allowed = {"top", "risk", "min", "max"};
    if (!lex_has_exact_keys(fields, allowed)) return error_result(Status::BadArg);
    FilterOptions options;
    auto top = fields.find("top");
    if (top != fields.end()) {
        i64 parsed = 0;
        Status status = lex_parse_int(top->second, 1, 100, parsed);
        if (status != Status::Ok) return error_result(status);
        options.top = static_cast<int>(parsed);
    }
    auto risk = fields.find("risk");
    if (risk != fields.end()) {
        if (risk->second != "LOW" && risk->second != "MEDIUM" &&
            risk->second != "HIGH" && risk->second != "CRITICAL") {
            return error_result(Status::BadArg);
        }
        options.has_risk = true;
        options.risk = risk->second;
    }
    auto min_value = fields.find("min");
    if (min_value != fields.end()) {
        Status status = lex_parse_int(min_value->second, 0, 200000, options.min_score);
        if (status != Status::Ok) return error_result(status);
        options.has_min = true;
    }
    auto max_value = fields.find("max");
    if (max_value != fields.end()) {
        Status status = lex_parse_int(max_value->second, 0, 200000, options.max_score);
        if (status != Status::Ok) return error_result(status);
        options.has_max = true;
    }
    vector<Record> selected = search_select(registry_.values(), options);
    if (selected.empty()) return error_result(Status::Empty);
    vector<string> lines;
    for (size_t index = 0; index < selected.size(); ++index) {
        lines.push_back(metrics_rank(static_cast<int>(index + 1), selected[index]));
    }
    return ok_lines(lines);
}

Result OperationEngine::reg_report(const map<string, string> &fields) {
    if (!fields.empty()) return error_result(Status::BadArg);
    vector<Record> records = registry_.values();
    if (records.empty()) return error_result(Status::Empty);
    return ok_lines({metrics_report(records)});
}

#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
string lower_ascii(const string &value) {
    string result = value;
    for (char &ch : result) {
        if (ch >= 'A' && ch <= 'Z') {
            ch = static_cast<char>(ch - 'A' + 'a');
        }
    }
    return result;
}
}

OperationEngine::OperationEngine() : registry_(), journal_() {}

void OperationEngine::arity(const vector<string> &tokens, size_t expected) const {
    if (tokens.size() != expected) {
        throw ProtocolError("SYNTAX");
    }
}

vector<string> OperationEngine::handle_register(const vector<string> &tokens) {
    arity(tokens, 6);
    const i64 total = lex_positive(tokens[3]);
    const i64 covered = lex_nonnegative(tokens[4]);
    const i64 threshold = lex_nonnegative(tokens[5]);
    const CoverageUnit unit = dom_build(tokens[1], tokens[2], total, covered, threshold);
    if (registry_has(registry_, unit.id)) {
        throw ProtocolError("DUP_ID");
    }
    journal_append(journal_, registry_);
    registry_insert(registry_, unit);
    return {"OK REGISTERED " + unit.id + " " + to_string(unit.bps)};
}

vector<string> OperationEngine::handle_update(const vector<string> &tokens) {
    if (tokens.size() != 4 && tokens.size() != 5) {
        throw ProtocolError("SYNTAX");
    }
    const CoverageUnit &old = registry_lookup(registry_, tokens[1]);
    const i64 total = lex_positive(tokens[2]);
    const i64 covered = lex_nonnegative(tokens[3]);
    const i64 threshold = tokens.size() == 4 ? old.threshold : lex_nonnegative(tokens[4]);
    const CoverageUnit unit = dom_build(tokens[1], old.path, total, covered, threshold);
    journal_append(journal_, registry_);
    registry_update(registry_, unit);
    return {"OK UPDATED " + unit.id + " " + to_string(unit.bps)};
}

vector<string> OperationEngine::handle_remove(const vector<string> &tokens) {
    arity(tokens, 2);
    if (!lex_is_ident(tokens[1])) {
        throw ProtocolError("BAD_ID");
    }
    const CoverageUnit unit = registry_lookup(registry_, tokens[1]);
    journal_append(journal_, registry_);
    registry_erase(registry_, tokens[1]);
    return {"OK REMOVED " + unit.id};
}

vector<string> OperationEngine::handle_inspect(const vector<string> &tokens) {
    arity(tokens, 2);
    return {dom_line(registry_lookup(registry_, tokens[1]))};
}

vector<string> OperationEngine::handle_filter(const vector<string> &tokens) {
    FilterSpec spec;
    for (size_t index = 1; index < tokens.size(); ++index) {
        const auto pair = lex_key_value(tokens[index]);
        const string key = lower_ascii(pair.first);
        if (key == "min") {
            spec.low = lex_nonnegative(pair.second);
        } else if (key == "max") {
            spec.high = lex_nonnegative(pair.second);
        } else if (key == "status") {
            const string name = dom_upper(pair.second);
            const auto band = dom_parse_band(name);
            if (!band.has_value()) {
                throw ProtocolError("BAD_STATUS");
            }
            spec.band = name;
        } else {
            throw ProtocolError("SYNTAX");
        }
    }
    if (spec.low > spec.high) {
        throw ProtocolError("RANGE");
    }
    const vector<CoverageUnit> result = srch_filter(registry_entries(registry_), spec);
    if (result.empty()) {
        return {"EMPTY"};
    }
    vector<string> lines;
    lines.reserve(result.size());
    for (const CoverageUnit &unit : result) {
        lines.push_back(dom_line(unit));
    }
    return lines;
}

vector<string> OperationEngine::handle_leaderboard(const vector<string> &tokens) {
    if (tokens.size() > 2) {
        throw ProtocolError("SYNTAX");
    }
    const i64 count = tokens.size() == 1 ? 5 : lex_positive(tokens[1]);
    const vector<CoverageUnit> rows = srch_top_k(registry_entries(registry_), count);
    if (rows.empty()) {
        return {"EMPTY"};
    }
    vector<string> lines;
    for (size_t index = 0; index < rows.size(); ++index) {
        lines.push_back("RANK " + to_string(index + 1) + " " + rows[index].id + " " +
                        to_string(rows[index].bps));
    }
    return lines;
}

vector<string> OperationEngine::handle_report(const vector<string> &tokens) {
    arity(tokens, 1);
    return met_report(registry_entries(registry_));
}

vector<string> OperationEngine::handle_rollback(const vector<string> &tokens) {
    arity(tokens, 2);
    const i64 steps = lex_nonnegative(tokens[1]);
    if (steps < 1) {
        throw ProtocolError("RANGE");
    }
    if (journal_history_depth(journal_) == 0) {
        throw ProtocolError("NO_HISTORY");
    }
    const size_t remaining = journal_rewind(journal_, registry_, steps);
    return {"OK ROLLBACK " + to_string(steps) + " " + to_string(remaining)};
}

OperationResult OperationEngine::execute(const vector<string> &tokens) {
    if (tokens.empty()) {
        return OperationResult{{}, false};
    }
    const string command = dom_upper(tokens[0]);
    if (command == "EXIT" || command == "QUIT") {
        arity(tokens, 1);
        return OperationResult{{}, true};
    }
    if (command == "REGISTER") {
        return OperationResult{handle_register(tokens), false};
    }
    if (command == "UPDATE") {
        return OperationResult{handle_update(tokens), false};
    }
    if (command == "REMOVE") {
        return OperationResult{handle_remove(tokens), false};
    }
    if (command == "INSPECT") {
        return OperationResult{handle_inspect(tokens), false};
    }
    if (command == "FILTER") {
        return OperationResult{handle_filter(tokens), false};
    }
    if (command == "LEADERBOARD") {
        return OperationResult{handle_leaderboard(tokens), false};
    }
    if (command == "REPORT") {
        return OperationResult{handle_report(tokens), false};
    }
    if (command == "ROLLBACK") {
        return OperationResult{handle_rollback(tokens), false};
    }
    throw ProtocolError("UNKNOWN_COMMAND");
}

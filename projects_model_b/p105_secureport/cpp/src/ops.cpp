#include "common.hpp"

using namespace std;
using namespace engine;

string engine::format_entry(const Entry &entry) {
    return "ENTRY id=" + entry.ident + " port=" + to_string(entry.port)
        + " proto=" + entry.proto + " peer=" + entry.peer + " tier=" + entry.tier
        + " risk=" + to_string(entry.risk) + " status=" + (entry.active ? "active" : "removed");
}

OperationEngine::OperationEngine(Registry &repository, Journal &journal)
    : repo_(repository), journal_(journal) {}

bool OperationEngine::handle(const string &command, const vector<string> &tokens,
                             vector<string> &lines) {
    if (command == "REGISTER") return _register(tokens, lines);
    if (command == "UPDATE") return _update(tokens, lines);
    if (command == "REMOVE") return _remove(tokens, lines);
    if (command == "ROLLBACK") return _rollback(tokens, lines);
    if (command == "FILTER") return _filter(tokens, lines);
    if (command == "LEADERBOARD") return _leaderboard(tokens, lines);
    if (command == "REPORT") return _report(tokens, lines);
    lines.push_back("ERR UNKNOWN_CMD");
    return false;
}

bool OperationEngine::_register(const vector<string> &tokens, vector<string> &lines) {
    if (tokens.size() != 6) {
        lines.push_back("ERR SYNTAX");
        return false;
    }
    i64 port = 0, risk = 0;
    if (!lex::parse_int(tokens[1], 0, 65535, port)
        || !lex::parse_int(tokens[5], 0, 1000, risk)) {
        lines.push_back("ERR BAD_ARG");
        return false;
    }
    Entry entry;
    if (!dom::make_entry(tokens[0], port, lex::normalize(tokens[2]), tokens[3],
                         lex::normalize(tokens[4]), risk, entry)) {
        lines.push_back("ERR BAD_ARG");
        return false;
    }
    if (repo_.contains(entry.ident)) {
        lines.push_back("ERR DUPLICATE");
        return false;
    }
    vector<Entry> before = repo_.snapshot();
    repo_.add(entry);
    journal_.record_state("REGISTER", before);
    lines.push_back("OK REGISTER id=" + entry.ident);
    return true;
}

bool OperationEngine::_update(const vector<string> &tokens, vector<string> &lines) {
    if (tokens.size() != 3) {
        lines.push_back("ERR SYNTAX");
        return false;
    }
    Entry *entry = repo_.get(tokens[0]);
    if (entry == nullptr || !entry->active) {
        lines.push_back("ERR NOT_FOUND");
        return false;
    }
    string field = lex::normalize(tokens[1]);
    vector<Entry> before = repo_.snapshot();
    if (!dom::update_entry(*entry, field, tokens[2])) {
        lines.push_back("ERR BAD_ARG");
        return false;
    }
    journal_.record_state("UPDATE", before);
    string value = field == "PEER" ? entry->peer : field == "PROTO" ? entry->proto
        : field == "TIER" ? entry->tier : field == "PORT" ? to_string(entry->port)
        : to_string(entry->risk);
    lines.push_back("OK UPDATE id=" + entry->ident + " " + field + "=" + value);
    return true;
}

bool OperationEngine::_remove(const vector<string> &tokens, vector<string> &lines) {
    if (tokens.size() != 1) {
        lines.push_back("ERR SYNTAX");
        return false;
    }
    vector<Entry> before = repo_.snapshot();
    if (!repo_.remove(tokens[0])) {
        lines.push_back("ERR NOT_FOUND");
        return false;
    }
    journal_.record_state("REMOVE", before);
    lines.push_back("OK REMOVE id=" + tokens[0]);
    return true;
}

bool OperationEngine::_rollback(const vector<string> &tokens, vector<string> &lines) {
    i64 steps = 0;
    if (!lex::parse_rollback(tokens, steps)) {
        lines.push_back("ERR BAD_ARG");
        return false;
    }
    i64 applied = 0;
    if (!journal_.rollback(repo_, steps, applied)) {
        lines.push_back("ERR EMPTY");
        return false;
    }
    lines.push_back("OK ROLLBACK applied=" + to_string(applied));
    return true;
}

bool OperationEngine::_filter(const vector<string> &tokens, vector<string> &lines) {
    if (tokens.size() != 3) {
        lines.push_back("ERR SYNTAX");
        return false;
    }
    vector<Entry> rows;
    if (!search::filter_entries(repo_.all(), tokens[0], tokens[1], tokens[2], rows)) {
        lines.push_back("ERR BAD_ARG");
        return false;
    }
    for (const Entry &entry : rows) lines.push_back(format_entry(entry));
    lines.push_back("FILTER count=" + to_string(rows.size()));
    return true;
}

bool OperationEngine::_leaderboard(const vector<string> &tokens, vector<string> &lines) {
    i64 limit = 0;
    bool has_value = false;
    if (!lex::parse_limit(tokens, limit, has_value)) {
        lines.push_back("ERR BAD_ARG");
        return false;
    }
    vector<Entry> rows = search::leaderboard(repo_.active(), has_value ? limit : 5);
    for (size_t index = 0; index < rows.size(); index += 1) {
        lines.push_back("RANK rank=" + to_string(index + 1) + " id=" + rows[index].ident
                        + " risk=" + to_string(rows[index].risk));
    }
    lines.push_back("LEADERBOARD count=" + to_string(rows.size()));
    return true;
}

bool OperationEngine::_report(const vector<string> &tokens, vector<string> &lines) {
    if (!tokens.empty()) {
        lines.push_back("ERR SYNTAX");
        return false;
    }
    lines.push_back(metrics::build_report(repo_.active()));
    return true;
}

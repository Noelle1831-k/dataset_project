#include "app.hpp"

using namespace std;

vector<string> format_rows(const vector<Record> &rows) {
    vector<string> lines;
    for (size_t index = 0; index < rows.size(); index += 1) {
        const Record &rec = rows[index];
        ostringstream out;
        out << "ROW " << rec.id << " " << rec.sym << " " << rec.day
            << " " << rec.severity << " " << rec.duration;
        lines.push_back(out.str());
    }
    lines.push_back("COUNT " + to_string(rows.size()));
    return lines;
}

vector<string> handle_command(const vector<string> &tokens, Store &store,
                              History &history) {
    const string &cmd = tokens[0];
    size_t size = tokens.size();
    if (cmd == "LOG") {
        if (size != 5) {
            return {"ERR SYNTAX"};
        }
        int day = 0;
        int severity = 0;
        int duration = 0;
        if (!parse_integer(tokens[2], day) || !parse_integer(tokens[3], severity) ||
            !parse_integer(tokens[4], duration)) {
            return {"ERR SYNTAX"};
        }
        MutationResult outcome = create_record(store, tokens[1], day, severity,
                                               duration);
        if (!outcome.ok) {
            return {"ERR " + outcome.error};
        }
        history.record(outcome.action);
        return {"OK LOG " + to_string(outcome.action.rec.id)};
    }
    if (cmd == "UPDATE") {
        if (size != 4) {
            return {"ERR SYNTAX"};
        }
        int record_id = 0;
        int severity = 0;
        int duration = 0;
        if (!parse_integer(tokens[1], record_id) ||
            !parse_integer(tokens[2], severity) ||
            !parse_integer(tokens[3], duration)) {
            return {"ERR SYNTAX"};
        }
        MutationResult outcome = update_record(store, record_id, severity,
                                               duration);
        if (!outcome.ok) {
            return {"ERR " + outcome.error};
        }
        history.record(outcome.action);
        return {"OK UPDATE " + to_string(record_id)};
    }
    if (cmd == "DELETE") {
        if (size != 2) {
            return {"ERR SYNTAX"};
        }
        int record_id = 0;
        if (!parse_integer(tokens[1], record_id)) {
            return {"ERR SYNTAX"};
        }
        MutationResult outcome = delete_record(store, record_id);
        if (!outcome.ok) {
            return {"ERR " + outcome.error};
        }
        history.record(outcome.action);
        return {"OK DELETE " + to_string(record_id)};
    }
    if (cmd == "UNDO") {
        if (size != 1) {
            return {"ERR SYNTAX"};
        }
        UndoResult outcome = history.undo(store);
        if (!outcome.ok) {
            return {"ERR " + outcome.error};
        }
        return {"OK UNDO " + outcome.kind + " " + to_string(outcome.id)};
    }
    if (cmd == "LIST") {
        if (size != 4) {
            return {"ERR SYNTAX"};
        }
        int start = 0;
        int end = 0;
        if (!parse_integer(tokens[2], start) || !parse_integer(tokens[3], end)) {
            return {"ERR SYNTAX"};
        }
        if (tokens[1] != "*" && !is_sym(tokens[1])) {
            return {"ERR SYM"};
        }
        if (start < 1 || end > 10000 || start > end) {
            return {"ERR RANGE"};
        }
        return format_rows(filter_range(store, tokens[1], start, end));
    }
    if (cmd == "RANK") {
        if (size != 2 && size != 3) {
            return {"ERR SYNTAX"};
        }
        int limit = 0;
        if (!parse_integer(tokens[1], limit)) {
            return {"ERR SYNTAX"};
        }
        if (limit < 1 || limit > 1000) {
            return {"ERR ARG"};
        }
        string sym = size == 3 ? tokens[2] : "*";
        if (sym != "*" && !is_sym(sym)) {
            return {"ERR SYM"};
        }
        vector<Record> rows = rank_records(store, limit, sym);
        vector<string> lines;
        for (size_t index = 0; index < rows.size(); index += 1) {
            const Record &rec = rows[index];
            ostringstream out;
            out << "RANK " << (index + 1) << " " << rec.id << " " << rec.sym
                << " " << rec.day << " " << rec.severity << " " << rec.duration;
            lines.push_back(out.str());
        }
        lines.push_back("COUNT " + to_string(rows.size()));
        return lines;
    }
    if (cmd == "STATS") {
        if (size != 2) {
            return {"ERR SYNTAX"};
        }
        if (tokens[1] != "*" && !is_sym(tokens[1])) {
            return {"ERR SYM"};
        }
        return {compute_stats(store, tokens[1])};
    }
    return {"ERR SYNTAX"};
}

int main(void) {
    Store store;
    History history;
    vector<string> output;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT" || tokens[0] == "EOF") {
            if (tokens.size() == 1) {
                break;
            }
            output.push_back("ERR SYNTAX");
            continue;
        }
        vector<string> produced = handle_command(tokens, store, history);
        for (size_t index = 0; index < produced.size(); index += 1) {
            output.push_back(produced[index]);
        }
    }
    for (size_t index = 0; index < output.size(); index += 1) {
        cout << output[index] << "\n";
    }
    return 0;
}

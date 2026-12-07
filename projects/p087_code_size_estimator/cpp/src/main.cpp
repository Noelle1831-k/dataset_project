#include "app.hpp"

using namespace std;

namespace cse {

string run_add(Store &store, History &history, const vector<string> &parts) {
    if (history.batch_active) {
        string err = apply_add(store, parts);
        if (!err.empty()) {
            return "ERR " + err;
        }
        history.note_batch();
        return "OK ADD " + parts[1];
    }
    Snapshot before = store.snapshot();
    string err = apply_add(store, parts);
    if (!err.empty()) {
        return "ERR " + err;
    }
    history.record("ADD", before, store.snapshot());
    return "OK ADD " + parts[1];
}

string run_set(Store &store, History &history, const vector<string> &parts) {
    if (history.batch_active) {
        string err = apply_set(store, parts);
        if (!err.empty()) {
            return "ERR " + err;
        }
        history.note_batch();
        return "OK SET " + parts[1];
    }
    Snapshot before = store.snapshot();
    string err = apply_set(store, parts);
    if (!err.empty()) {
        return "ERR " + err;
    }
    history.record("SET", before, store.snapshot());
    return "OK SET " + parts[1];
}

string run_del(Store &store, History &history, const vector<string> &parts) {
    if (history.batch_active) {
        string err = apply_del(store, parts);
        if (!err.empty()) {
            return "ERR " + err;
        }
        history.note_batch();
        return "OK DEL " + parts[1];
    }
    Snapshot before = store.snapshot();
    string err = apply_del(store, parts);
    if (!err.empty()) {
        return "ERR " + err;
    }
    history.record("DEL", before, store.snapshot());
    return "OK DEL " + parts[1];
}

string dispatch(const vector<string> &parts, Store &store, History &history) {
    const string &cmd = parts[0];
    if (cmd == "ADD") {
        return run_add(store, history, parts);
    }
    if (cmd == "SET") {
        return run_set(store, history, parts);
    }
    if (cmd == "DEL") {
        return run_del(store, history, parts);
    }
    if (cmd == "LIST") {
        FilterArgs filter;
        string err = parse_filter(parts, filter);
        if (!err.empty()) {
            return "ERR " + err;
        }
        vector<string> ids = list_ids(store, filter.lang, filter.kind);
        if (ids.empty()) {
            return "OK LIST 0";
        }
        string line = "OK LIST " + to_string(ids.size());
        for (const string &fid : ids) {
            line += " " + fid;
        }
        return line;
    }
    if (cmd == "RANK") {
        RankArgs args;
        string err = parse_rank(parts, args);
        if (!err.empty()) {
            return "ERR " + err;
        }
        return format_rank(rank_entries(store, args.k, args.metric), args.metric);
    }
    if (cmd == "STATS") {
        FilterArgs filter;
        string err = parse_filter(parts, filter);
        if (!err.empty()) {
            return "ERR " + err;
        }
        return format_stats(compute_stats(filter_entries(store, filter.lang, filter.kind)));
    }
    if (cmd == "BATCH") {
        string action;
        string err = parse_batch(parts, action);
        if (!err.empty()) {
            return "ERR " + err;
        }
        if (action == "BEGIN") {
            if (!history.begin(store)) {
                return "ERR BATCH";
            }
            return "OK BATCH BEGIN";
        }
        if (action == "COMMIT") {
            int count = history.commit(store);
            if (count < 0) {
                return "ERR NO_BATCH";
            }
            return "OK BATCH COMMIT " + to_string(count);
        }
        int count = history.rollback(store);
        if (count < 0) {
            return "ERR NO_BATCH";
        }
        return "OK BATCH ROLLBACK " + to_string(count);
    }
    if (cmd == "UNDO" || cmd == "REDO") {
        if (history.batch_active) {
            return "ERR BATCH";
        }
        int count = 0;
        string err = parse_count(parts, count);
        if (!err.empty()) {
            return "ERR " + err;
        }
        if (cmd == "UNDO") {
            int done = history.undo(store, count);
            if (done == 0) {
                return "ERR NO_UNDO";
            }
            return "OK UNDO " + to_string(done);
        }
        int done = history.redo(store, count);
        if (done == 0) {
            return "ERR NO_REDO";
        }
        return "OK REDO " + to_string(done);
    }
    if (cmd == "HISTORY") {
        if (parts.size() != 1) {
            return "ERR ARGS";
        }
        int undo_depth = history.pos;
        int redo_depth = static_cast<int>(history.frames.size()) - history.pos;
        return "OK HISTORY undo=" + to_string(undo_depth) + " redo=" +
               to_string(redo_depth) + " last=" + history.last;
    }
    return "ERR CMD";
}

vector<string> run_stream(const vector<string> &lines) {
    Store store;
    History history;
    vector<string> outputs;
    for (const string &raw : lines) {
        istringstream stream(raw);
        vector<string> parts;
        string token;
        while (stream >> token) {
            parts.push_back(token);
        }
        if (parts.empty()) {
            continue;
        }
        if (parts[0] == "QUIT") {
            break;
        }
        outputs.push_back(dispatch(parts, store, history));
    }
    return outputs;
}

}  // namespace cse

int main() {
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(std::cin, line)) {
        lines.push_back(line);
    }
    std::vector<std::string> outputs = cse::run_stream(lines);
    for (const std::string &out : outputs) {
        std::cout << out << "\n";
    }
    return 0;
}

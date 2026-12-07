// Command router and stdin -> stdout execution loop.

#include "app.hpp"

#include <iostream>

using namespace std;

namespace app {

static bool parse_n(const vector<string> &tokens, int from, int count,
                    vector<long long> &out) {
    if (static_cast<int>(tokens.size()) != count) {
        return false;
    }
    return parse_args(tokens, from, static_cast<int>(tokens.size()), out);
}

static string handle_canvas(Store &st, const vector<string> &tokens) {
    vector<long long> args;
    if (!parse_n(tokens, 1, 3, args)) {
        return "ERR ARG";
    }
    string code = do_canvas(st, args[0], args[1]);
    if (code != "OK") {
        return "ERR " + code;
    }
    return "OK";
}

static string handle_create(Store &st, History &hist, const vector<string> &tokens) {
    vector<long long> args;
    if (!parse_n(tokens, 2, 9, args)) {
        return "ERR ARG";
    }
    if (!parse_id(tokens[1])) {
        return "ERR ARG";
    }
    const string tile_id = tokens[1];
    string code = do_create(st, tile_id, args[0], args[1], args[2], args[3],
                            args[4], args[5], args[6]);
    if (code != "OK") {
        return "ERR " + code;
    }
    history_record(hist, "create", Snapshot(), take_snapshot(st, tile_id));
    return "OK";
}

static string handle_move(Store &st, History &hist, const vector<string> &tokens) {
    vector<long long> args;
    if (!parse_n(tokens, 2, 4, args)) {
        return "ERR ARG";
    }
    if (!parse_id(tokens[1])) {
        return "ERR ARG";
    }
    Snapshot before = take_snapshot(st, tokens[1]);
    string code = do_move(st, tokens[1], args[0], args[1]);
    if (code != "OK") {
        return "ERR " + code;
    }
    history_record(hist, "move", before, take_snapshot(st, tokens[1]));
    return "OK";
}

static string handle_resize(Store &st, History &hist, const vector<string> &tokens) {
    vector<long long> args;
    if (!parse_n(tokens, 2, 5, args)) {
        return "ERR ARG";
    }
    if (!parse_id(tokens[1])) {
        return "ERR ARG";
    }
    Snapshot before = take_snapshot(st, tokens[1]);
    string code = do_resize(st, tokens[1], args[0], args[1], args[2]);
    if (code != "OK") {
        return "ERR " + code;
    }
    history_record(hist, "resize", before, take_snapshot(st, tokens[1]));
    return "OK";
}

static string handle_delete(Store &st, History &hist, const vector<string> &tokens) {
    if (static_cast<int>(tokens.size()) != 2) {
        return "ERR ARG";
    }
    if (!parse_id(tokens[1])) {
        return "ERR ARG";
    }
    Snapshot before = take_snapshot(st, tokens[1]);
    string code = do_delete(st, tokens[1]);
    if (code != "OK") {
        return "ERR " + code;
    }
    history_record(hist, "delete", before, Snapshot());
    return "OK";
}

vector<string> dispatch(Store &st, History &hist, const vector<string> &tokens) {
    vector<string> out;
    if (tokens.empty()) {
        return out;
    }
    const string cmd = tokens[0];
    if (cmd == "CANVAS") {
        out.push_back(handle_canvas(st, tokens));
        return out;
    }
    if (cmd == "CREATE") {
        out.push_back(handle_create(st, hist, tokens));
        return out;
    }
    if (cmd == "MOVE") {
        out.push_back(handle_move(st, hist, tokens));
        return out;
    }
    if (cmd == "RESIZE") {
        out.push_back(handle_resize(st, hist, tokens));
        return out;
    }
    if (cmd == "DELETE") {
        out.push_back(handle_delete(st, hist, tokens));
        return out;
    }
    if (cmd == "UNDO") {
        if (static_cast<int>(tokens.size()) != 1) {
            out.push_back("ERR ARG");
            return out;
        }
        Entry entry;
        bool has_entry = history_take_undo(hist, entry);
        if (!has_entry) {
            has_entry = history_take_redo(hist, entry);
        }
        if (!has_entry) {
            out.push_back("ERR EMPTY");
            return out;
        }
        history_apply(st, entry);
        out.push_back("OK");
        return out;
    }
    if (cmd == "LIST") {
        if (static_cast<int>(tokens.size()) != 1) {
            out.push_back("ERR ARG");
            return out;
        }
        return query_list(st);
    }
    if (cmd == "QUERY") {
        vector<long long> args;
        if (!parse_n(tokens, 1, 3, args)) {
            out.push_back("ERR ARG");
            return out;
        }
        out.push_back(query_point(st, args[0], args[1]));
        return out;
    }
    if (cmd == "RANK") {
        vector<long long> args;
        if (!parse_n(tokens, 1, 2, args)) {
            out.push_back("ERR ARG");
            return out;
        }
        if (args[0] < 0 || args[0] > 1000) {
            out.push_back("ERR RANGE");
            return out;
        }
        return rank_render(st, args[0]);
    }
    if (cmd == "STATS") {
        if (static_cast<int>(tokens.size()) != 1) {
            out.push_back("ERR ARG");
            return out;
        }
        out.push_back(analytics_stats(st));
        return out;
    }
    out.push_back("ERR CMD");
    return out;
}

vector<string> run_stream_text(const string &text) {
    Store st;
    History hist;
    store_init(st);
    history_init(hist);
    vector<string> lines;
    string line = "";
    size_t pos = 0;
    while (pos <= text.size()) {
        if (pos == text.size() || text[pos] == '\n') {
            vector<string> tokens = tokenize(line);
            line.clear();
            pos += 1;
            if (tokens.empty()) {
                continue;
            }
            if (tokens[0] == "QUIT") {
                break;
            }
            vector<string> produced = dispatch(st, hist, tokens);
            for (size_t i = 0; i < produced.size(); i += 1) {
                lines.push_back(produced[i]);
            }
            continue;
        }
        line.push_back(text[pos]);
        pos += 1;
    }
    return lines;
}

}

int main(void) {
    string text = "";
    string line;
    while (getline(cin, line)) {
        text += line + "\n";
    }
    vector<string> lines = app::run_stream_text(text);
    for (size_t i = 0; i < lines.size(); i += 1) {
        cout << lines[i] << "\n";
    }
    return 0;
}

#include "app.hpp"

#include <iostream>

using namespace std;
using namespace app;

vector<string> handle_add(const vector<string> &tokens, Store &store,
                          History &history) {
    if (tokens.size() != 6) {
        return {"ERR ARG_COUNT"};
    }
    const string &track_id = tokens[1];
    if (!valid_id(track_id)) {
        return {"ERR ID"};
    }
    int root = 0;
    if (!parse_root(tokens[2], root)) {
        return {"ERR ROOT"};
    }
    int mode = 0;
    if (!parse_mode(tokens[3], mode)) {
        return {"ERR MODE"};
    }
    int tempo = 0;
    if (!parse_int(tokens[4], tempo)) {
        return {"ERR NUMBER"};
    }
    int level = 0;
    if (!parse_int(tokens[5], level)) {
        return {"ERR NUMBER"};
    }
    history.push(store);
    string error = add_track(store, track_id, root, mode, tempo, level);
    if (!commit_or_rollback(history, error)) {
        return {error};
    }
    return {"ADDED " + track_id};
}

vector<string> handle_note(const vector<string> &tokens, Store &store,
                           History &history) {
    if (tokens.size() != 4) {
        return {"ERR ARG_COUNT"};
    }
    const string &track_id = tokens[1];
    if (!valid_id(track_id)) {
        return {"ERR ID"};
    }
    int pitch = 0;
    if (!parse_int(tokens[2], pitch)) {
        return {"ERR NUMBER"};
    }
    int duration = 0;
    if (!parse_int(tokens[3], duration)) {
        return {"ERR NUMBER"};
    }
    if (pitch < 0 || pitch > 127) {
        return {"ERR PITCH"};
    }
    if (duration < 1 || duration > 16) {
        return {"ERR DURATION"};
    }
    history.push(store);
    string error = add_note(store, track_id, pitch, duration);
    if (!commit_or_rollback(history, error)) {
        return {error};
    }
    Track *track = store.find(track_id);
    return {"NOTED " + track_id + " " + to_string(track->note_count())};
}

vector<string> handle_harmonize(const vector<string> &tokens, Store &store,
                                History &history) {
    if (tokens.size() != 3) {
        return {"ERR ARG_COUNT"};
    }
    const string &track_id = tokens[1];
    if (!valid_id(track_id)) {
        return {"ERR ID"};
    }
    int style = 0;
    if (!parse_style(tokens[2], style)) {
        return {"ERR STYLE"};
    }
    history.push(store);
    HarmonyResult result = harmonize_track(store, track_id, style);
    if (!commit_or_rollback(history, result.error)) {
        return {result.error};
    }
    return {"HARMONY " + track_id + " " + style_name(style) + " " +
            to_string(result.count) + " " + to_string(result.coverage) + " " +
            to_string(result.score)};
}

vector<string> handle_set(const vector<string> &tokens, Store &store,
                         History &history) {
    if (tokens.size() != 4) {
        return {"ERR ARG_COUNT"};
    }
    const string &track_id = tokens[1];
    if (!valid_id(track_id)) {
        return {"ERR ID"};
    }
    int field = 0;
    if (!parse_field(tokens[2], field)) {
        return {"ERR FIELD"};
    }
    int value = 0;
    string invalid = "ERR NUMBER";
    if (field == 2) {
        invalid = "ERR ROOT";
        if (!parse_root(tokens[3], value)) {
            return {invalid};
        }
    } else if (field == 3) {
        invalid = "ERR MODE";
        if (!parse_mode(tokens[3], value)) {
            return {invalid};
        }
    } else if (!parse_int(tokens[3], value)) {
        return {invalid};
    }
    history.push(store);
    string error = update_track(store, track_id, field, value);
    if (!commit_or_rollback(history, error)) {
        return {error};
    }
    return {"SET " + track_id + " " + field_name(field) + " " +
            normalized_set(field, value)};
}

vector<string> handle_delete(const vector<string> &tokens, Store &store,
                            History &history) {
    if (tokens.size() != 2) {
        return {"ERR ARG_COUNT"};
    }
    const string &track_id = tokens[1];
    if (!valid_id(track_id)) {
        return {"ERR ID"};
    }
    history.push(store);
    string error = delete_track(store, track_id);
    if (!commit_or_rollback(history, error)) {
        return {error};
    }
    return {"DELETED " + track_id};
}

vector<string> handle_list(const vector<string> &tokens, Store &store) {
    if (tokens.size() == 1 || (tokens.size() == 2 && tokens[1] == "ALL")) {
        return all_tracks(store);
    }
    if (tokens.size() < 2) {
        return {"ERR ARG_COUNT"};
    }
    const string &mode = tokens[1];
    if (mode == "STATS") {
        if (tokens.size() != 2) {
            return {"ERR ARG_COUNT"};
        }
        return {stats_line(store)};
    }
    if (mode == "TOP") {
        if (tokens.size() != 3) {
            return {"ERR ARG_COUNT"};
        }
        int limit = 0;
        if (!parse_int(tokens[2], limit)) {
            return {"ERR NUMBER"};
        }
        if (limit <= 0) {
            return {"ERR VALUE"};
        }
        return ranking_lines(store, limit);
    }
    if (mode == "FILTER") {
        if (tokens.size() != 3) {
            return {"ERR ARG_COUNT"};
        }
        int minimum = 0;
        if (!parse_int(tokens[2], minimum)) {
            return {"ERR NUMBER"};
        }
        if (minimum < 0 || minimum > 100) {
            return {"ERR LEVEL"};
        }
        return filter_tracks(store, minimum);
    }
    if (mode == "SHOW") {
        if (tokens.size() != 3) {
            return {"ERR ARG_COUNT"};
        }
        const string &track_id = tokens[2];
        if (!valid_id(track_id)) {
            return {"ERR ID"};
        }
        vector<string> lines;
        if (!show_track(store, track_id, lines)) {
            return {"ERR NOT_FOUND"};
        }
        return lines;
    }
    if (tokens.size() > 2) {
        return {"ERR ARG_COUNT"};
    }
    return {"ERR SUBCOMMAND"};
}

vector<string> execute(const vector<string> &tokens, Store &store,
                       History &history) {
    const string &command = tokens[0];
    if (command == "ADD") {
        return handle_add(tokens, store, history);
    }
    if (command == "NOTE") {
        return handle_note(tokens, store, history);
    }
    if (command == "HARMONIZE") {
        return handle_harmonize(tokens, store, history);
    }
    if (command == "SET") {
        return handle_set(tokens, store, history);
    }
    if (command == "DEL") {
        return handle_delete(tokens, store, history);
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            return {"ERR ARG_COUNT"};
        }
        int depth = history.undo(store);
        if (depth < 0) {
            return {"ERR UNDO_EMPTY"};
        }
        return {"UNDONE " + to_string(depth)};
    }
    if (command == "LIST") {
        return handle_list(tokens, store);
    }
    return {"ERR UNKNOWN"};
}

int main(void) {
    Store store;
    History history;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        vector<string> lines = execute(tokens, store, history);
        for (size_t index = 0; index < lines.size(); ++index) {
            cout << lines[index] << "\n";
        }
    }
    return 0;
}

#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

using namespace std;

namespace {

bool quit_requested(const vector<string> &tokens, vector<string> &out) {
    if (tokens.size() != 1) {
        out.push_back(command_error("ARGS"));
        return false;
    }
    return true;
}

void handle_init(AppState &state, const vector<string> &tokens, vector<string> &out) {
    if (tokens.size() != 3) {
        out.push_back(command_error("ARGS"));
        return;
    }
    int width = 0;
    int height = 0;
    if (!parse_int(tokens[1], width) || !parse_int(tokens[2], height)) {
        out.push_back(command_error("ARGS"));
        return;
    }
    if (width < 1 || width > 40 || height < 1 || height > 40) {
        out.push_back(command_error("RANGE"));
        return;
    }
    reset_state(state, width, height);
    out.push_back("OK INIT " + to_string(width) + " " + to_string(height));
}

void handle_add(AppState &state, const vector<string> &tokens, vector<string> &out) {
    if (tokens.size() != 4) {
        out.push_back(command_error("ARGS"));
        return;
    }
    if (!valid_id(tokens[1])) {
        out.push_back(command_error("ID"));
        return;
    }
    if (!valid_shape(tokens[2])) {
        out.push_back(command_error("SHAPE"));
        return;
    }
    int size = 0;
    if (!parse_int(tokens[3], size)) {
        out.push_back(command_error("ARGS"));
        return;
    }
    out.push_back(handle_add(state, tokens[1], tokens[2], size));
}

void handle_place(AppState &state, const vector<string> &tokens, vector<string> &out) {
    if (tokens.size() != 5) {
        out.push_back(command_error("ARGS"));
        return;
    }
    int x = 0;
    int y = 0;
    int rot = 0;
    if (!parse_int(tokens[2], x) || !parse_int(tokens[3], y) ||
        !parse_int(tokens[4], rot)) {
        out.push_back(command_error("ARGS"));
        return;
    }
    out.push_back(handle_place(state, tokens[1], x, y, rot));
}

void handle_remove(AppState &state, const vector<string> &tokens, vector<string> &out) {
    if (tokens.size() != 2) {
        out.push_back(command_error("ARGS"));
        return;
    }
    out.push_back(handle_remove(state, tokens[1]));
}

void handle_undo(AppState &state, const vector<string> &tokens, vector<string> &out) {
    if (tokens.size() > 2) {
        out.push_back(command_error("ARGS"));
        return;
    }
    int count = 1;
    if (tokens.size() == 2 && !parse_int(tokens[1], count)) {
        out.push_back(command_error("ARGS"));
        return;
    }
    if (count < 1) {
        out.push_back(command_error("RANGE"));
        return;
    }
    int done = undo_many(state, count);
    out.push_back("OK UNDO " + to_string(done));
}

void handle_query(AppState &state, const vector<string> &tokens, vector<string> &out) {
    if (tokens.size() < 2) {
        out.push_back(command_error("ARGS"));
        return;
    }
    const string &topic = tokens[1];
    if (topic == "BOARD") {
        if (tokens.size() != 2) {
            out.push_back(command_error("ARGS"));
            return;
        }
        vector<string> lines = query_board(state);
        out.insert(out.end(), lines.begin(), lines.end());
        return;
    }
    if (topic == "PIECE") {
        if (tokens.size() != 3) {
            out.push_back(command_error("ARGS"));
            return;
        }
        vector<string> lines = query_piece(state, tokens[2]);
        out.insert(out.end(), lines.begin(), lines.end());
        return;
    }
    if (topic == "FREE") {
        if (tokens.size() != 2) {
            out.push_back(command_error("ARGS"));
            return;
        }
        vector<string> lines = query_free(state);
        out.insert(out.end(), lines.begin(), lines.end());
        return;
    }
    if (topic == "TOP") {
        if (tokens.size() != 3) {
            out.push_back(command_error("ARGS"));
            return;
        }
        int limit = 0;
        if (!parse_int(tokens[2], limit)) {
            out.push_back(command_error("ARGS"));
            return;
        }
        if (limit < 1) {
            out.push_back(command_error("RANGE"));
            return;
        }
        vector<string> lines = query_top(state, limit);
        out.insert(out.end(), lines.begin(), lines.end());
        return;
    }
    if (topic == "HINT") {
        if (tokens.size() != 2) {
            out.push_back(command_error("ARGS"));
            return;
        }
        vector<string> lines = query_hint(state);
        out.insert(out.end(), lines.begin(), lines.end());
        return;
    }
    out.push_back(command_error("CMD"));
}

}

bool execute(AppState &state, const string &line, vector<string> &out) {
    vector<string> tokens = tokenize(line);
    if (tokens.empty()) {
        return true;
    }
    const string &command = tokens[0];
    if (command == "QUIT") {
        return !quit_requested(tokens, out);
    }
    if (command == "INIT") {
        handle_init(state, tokens, out);
        return true;
    }
    if (!state.initialized) {
        out.push_back(command_error("STATE"));
        return true;
    }
    if (command == "ADD") {
        handle_add(state, tokens, out);
    } else if (command == "PLACE") {
        handle_place(state, tokens, out);
    } else if (command == "REMOVE") {
        handle_remove(state, tokens, out);
    } else if (command == "UNDO") {
        handle_undo(state, tokens, out);
    } else if (command == "QUERY") {
        handle_query(state, tokens, out);
    } else if (command == "STATS") {
        if (tokens.size() != 1) {
            out.push_back(command_error("ARGS"));
        } else {
            out.push_back(stats_line(state));
        }
    } else {
        out.push_back(command_error("CMD"));
    }
    return true;
}

int main() {
    AppState state;
    string line;
    while (getline(cin, line)) {
        vector<string> output;
        if (!execute(state, line, output)) {
            break;
        }
        for (size_t i = 0; i < output.size(); ++i) {
            cout << output[i] << "\n";
        }
    }
    return 0;
}

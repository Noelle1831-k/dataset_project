#include "app.hpp"

using namespace std;

string upper_copy(const string &text) {
    string result = text;
    for (size_t i = 0; i < result.size(); i += 1) {
        if (result[i] >= 'a' && result[i] <= 'z') {
            result[i] = result[i] - 'a' + 'A';
        }
    }
    return result;
}

bool dispatch(State &state, const vector<string> &tokens, vector<string> &out) {
    string command = upper_copy(tokens[0]);
    if (command == "QUIT") {
        if (tokens.size() != 1) {
            throw ParseError("BAD_ARGS");
        }
        return false;
    }
    if (command == "CREATE") {
        out = create_challenge(state, tokens);
    } else if (command == "MISSION") {
        out = add_mission(state, tokens);
    } else if (command == "LIMIT") {
        out = set_limit(state, tokens);
    } else if (command == "PLAY") {
        out = add_play(state, tokens);
    } else if (command == "UNDO") {
        if (tokens.size() != 2) {
            throw ParseError("BAD_ARGS");
        }
        string cid = parse_id(tokens[1]);
        string kind = undo_last(state, cid);
        out = vector<string>(1, "OK UNDO " + cid + " " + kind);
    } else if (command == "QUERY") {
        if (tokens.size() != 3) {
            throw ParseError("BAD_ARGS");
        }
        string cid = parse_id(tokens[1]);
        Challenge &challenge = require_challenge(state, cid);
        out = answer(challenge, upper_copy(tokens[2]));
    } else if (command == "RANK") {
        if (tokens.size() != 3) {
            throw ParseError("BAD_ARGS");
        }
        string cid = parse_id(tokens[1]);
        Challenge &challenge = require_challenge(state, cid);
        int limit = parse_int(tokens[2], 1, 1000000);
        out = rank_lines(challenge, limit);
    } else if (command == "STATS") {
        if (tokens.size() != 2) {
            throw ParseError("BAD_ARGS");
        }
        string cid = parse_id(tokens[1]);
        Challenge &challenge = require_challenge(state, cid);
        out = stats_lines(challenge);
    } else {
        throw ParseError("UNKNOWN_COMMAND");
    }
    return true;
}

int main(void) {
    State state = make_state();
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        vector<string> out;
        try {
            bool keep_going = dispatch(state, tokens, out);
            if (!keep_going) {
                break;
            }
            for (size_t i = 0; i < out.size(); i += 1) {
                cout << out[i] << "\n";
            }
        } catch (const ParseError &error) {
            cout << "ERR " << error.code << "\n";
        }
    }
    return 0;
}

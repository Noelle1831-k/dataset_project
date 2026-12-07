#include "app.hpp"

#include <cctype>

using namespace std;

const string MUTATING[] = {"ADD", "TRIM", "MERGE", "EFFECT", "AUDIO", "OVERLAY"};

void fail(const string &code) {
    cout << "ERR " << code << "\n";
}

bool parse_time(const string &token, long long &value) {
    return parse_bounded(token, 0, MAX_TIME, value);
}

bool parse_span(const vector<string> &tokens, long long &low, long long &high) {
    if (tokens.size() != 3) {
        return false;
    }
    if (!parse_time(tokens[1], low) || !parse_time(tokens[2], high)) {
        return false;
    }
    return low <= high;
}

string handle_mutation(Store &store, const vector<string> &tokens) {
    const string &command = tokens[0];
    if (command == "ADD" && tokens.size() == 6) {
        long long start = 0;
        long long duration = 0;
        long long gain = 0;
        if (!valid_id(tokens[1]) || !parse_time(tokens[2], start) ||
            !parse_bounded(tokens[3], 1, MAX_TIME, duration) ||
            !valid_kind(tokens[4]) ||
            !parse_bounded(tokens[5], -MAX_GAIN, MAX_GAIN, gain)) {
            return "ARG";
        }
        return add_clip(store, tokens[1], start, duration, tokens[4][0], gain);
    }
    if (command == "TRIM" && tokens.size() == 3) {
        long long duration = 0;
        if (!valid_id(tokens[1]) || !parse_bounded(tokens[2], 1, MAX_TIME, duration)) {
            return "ARG";
        }
        return trim_clip(store, tokens[1], duration);
    }
    if (command == "MERGE" && tokens.size() == 4) {
        if (!valid_id(tokens[1]) || !valid_id(tokens[2]) || !valid_id(tokens[3])) {
            return "ARG";
        }
        return merge_clips(store, tokens[1], tokens[2], tokens[3]);
    }
    if (command == "EFFECT" && tokens.size() == 4) {
        long long intensity = 0;
        if (!valid_id(tokens[1]) || !valid_filter(tokens[2]) ||
            !parse_bounded(tokens[3], 0, MAX_INTENSITY, intensity)) {
            return "ARG";
        }
        return effect_clip(store, tokens[1], tokens[2], intensity);
    }
    if (command == "AUDIO" && tokens.size() == 3) {
        long long gain = 0;
        if (!valid_id(tokens[1]) || !parse_bounded(tokens[2], -MAX_GAIN, MAX_GAIN, gain)) {
            return "ARG";
        }
        return audio_clip(store, tokens[1], gain);
    }
    if (command == "OVERLAY" && tokens.size() == 3) {
        long long count = 0;
        if (!valid_id(tokens[1]) || !parse_bounded(tokens[2], 0, MAX_OVERLAYS, count)) {
            return "ARG";
        }
        return overlay_clip(store, tokens[1], count);
    }
    return "SYNTAX";
}

void dispatch(Store &store, History &history, const vector<string> &tokens) {
    const string &command = tokens[0];
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            fail("SYNTAX");
            return;
        }
        string action = history.undo(store);
        if (action.empty()) {
            fail("NOTHING");
        } else {
            cout << "OK UNDO " << action << "\n";
        }
        return;
    }
    if (command == "QUERY") {
        long long low = 0;
        long long high = 0;
        if (!parse_span(tokens, low, high)) {
            fail(tokens.size() == 3 ? "ARG" : "SYNTAX");
        } else {
            render_query(store, low, high);
        }
        return;
    }
    if (command == "RANK") {
        long long limit = 0;
        bool valid = tokens.size() == 2 &&
                     parse_bounded(tokens[1], 1, 1000000, limit);
        if (!valid) {
            fail(tokens.size() == 2 ? "ARG" : "SYNTAX");
        } else {
            render_rank(store, limit);
        }
        return;
    }
    if (command == "STATS") {
        if (tokens.size() != 1) {
            fail("SYNTAX");
        } else {
            render_stats(store);
        }
        return;
    }
    if (command == "EXPORT") {
        long long low = 0;
        long long high = 0;
        if (!parse_span(tokens, low, high)) {
            fail(tokens.size() == 3 ? "ARG" : "SYNTAX");
        } else {
            render_export(store, low, high);
        }
        return;
    }
    bool mutating = false;
    for (const string &name : MUTATING) {
        if (command == name) {
            mutating = true;
        }
    }
    if (!mutating) {
        fail("SYNTAX");
        return;
    }
    history.record(store, command);
    string result = handle_mutation(store, tokens);
    if (!result.empty()) {
        history.discard_last();
        fail(result);
        return;
    }
    if (command == "ADD") {
        cout << "OK ADD " << tokens[1] << "\n";
    } else if (command == "TRIM") {
        cout << "OK TRIM " << tokens[1] << "\n";
    } else if (command == "MERGE") {
        cout << "OK MERGE " << tokens[3] << "\n";
    } else if (command == "EFFECT") {
        cout << "OK EFFECT " << tokens[1] << "\n";
    } else if (command == "AUDIO") {
        cout << "OK AUDIO " << tokens[1] << "\n";
    } else {
        cout << "OK OVERLAY " << tokens[1] << "\n";
    }
}

int main() {
    Store store;
    History history;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = split_tokens(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        dispatch(store, history, tokens);
    }
    return 0;
}

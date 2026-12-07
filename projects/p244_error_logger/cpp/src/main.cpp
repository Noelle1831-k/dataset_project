#include "app.hpp"
#include <iostream>

using namespace std;

static void emit_all(vector<string> &out, const vector<string> &lines) {
    for (size_t i = 0; i < lines.size(); ++i) {
        out.push_back(lines[i]);
    }
}

vector<string> dispatch(Store &store, History &hist, const vector<string> &tokens) {
    vector<string> lines;
    const string &verb = tokens[0];
    MutationOutcome outcome;
    bool mutated = true;
    if (verb == "ADD") {
        outcome = mut_add(store, tokens);
    } else if (verb == "UPDATE") {
        outcome = mut_update(store, tokens);
    } else if (verb == "TAG") {
        outcome = mut_tag(store, tokens);
    } else if (verb == "UNTAG") {
        outcome = mut_untag(store, tokens);
    } else if (verb == "RESOLVE") {
        outcome = mut_resolve(store, tokens);
    } else if (verb == "REOPEN") {
        outcome = mut_reopen(store, tokens);
    } else if (verb == "DEL") {
        outcome = mut_del(store, tokens);
    } else {
        mutated = false;
    }
    if (mutated) {
        if (outcome.err != "") {
            lines.push_back("ERR " + outcome.err);
            return lines;
        }
        if (outcome.has_inverse) {
            history_push(hist, outcome.action, outcome.id, &outcome.inv);
        } else {
            history_push(hist, outcome.action, outcome.id, NULL);
        }
        lines.push_back(outcome.reply);
        return lines;
    }
    if (verb == "GET") {
        return cmd_get(store, tokens);
    }
    if (verb == "QUERY") {
        return cmd_query(store, tokens);
    }
    if (verb == "RANK") {
        return cmd_rank(store, tokens);
    }
    if (verb == "STATS") {
        return cmd_stats(store, tokens);
    }
    if (verb == "UNDO") {
        return cmd_undo(store, hist, tokens);
    }
    if (verb == "HISTORY") {
        return cmd_history(hist, tokens);
    }
    if (verb == "DEPTH") {
        return cmd_depth(hist);
    }
    lines.push_back("ERR CMD");
    return lines;
}

vector<string> run_stream(const string &text) {
    Store store;
    History hist;
    hist.seq = 0;
    vector<string> out;
    size_t pos = 0;
    while (pos <= text.size()) {
        size_t end = text.find('\n', pos);
        if (end == string::npos) {
            end = text.size();
        }
        string raw = text.substr(pos, end - pos);
        pos = end + 1;
        vector<string> tokens = split_tokens(raw);
        if (tokens.empty()) {
            if (end == text.size()) {
                break;
            }
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        vector<string> lines = dispatch(store, hist, tokens);
        emit_all(out, lines);
        if (end == text.size()) {
            break;
        }
    }
    return out;
}

int main(void) {
    string text;
    string line;
    while (getline(cin, line)) {
        text += line;
        text.push_back('\n');
    }
    vector<string> lines = run_stream(text);
    for (size_t i = 0; i < lines.size(); ++i) {
        printf("%s\n", lines[i].c_str());
    }
    return 0;
}

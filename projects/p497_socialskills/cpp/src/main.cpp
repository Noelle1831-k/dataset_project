#include "app.hpp"

static const string ERR_ARG = "ERR ARG";
static const string ERR_SYNTAX = "ERR SYNTAX";
static const string ERR_RANGE = "ERR RANGE";
static const string ERR_CMD = "ERR CMD";

static void handle_user(Store &store, History &history, const vector<string> &tokens, vector<string> &out) {
    if (tokens.size() != 3) {
        out.push_back(ERR_ARG);
        return;
    }
    const string &uid = tokens[1];
    const string &name = tokens[2];
    if (!is_uid(uid) || !is_name(name)) {
        out.push_back(ERR_SYNTAX);
        return;
    }
    string err = create_user(store, history, uid, name);
    if (!err.empty()) {
        out.push_back(err);
        return;
    }
    out.push_back("OK USER " + uid);
}

static void handle_score(Store &store, History &history, const vector<string> &tokens, vector<string> &out) {
    if (tokens.size() != 4) {
        out.push_back(ERR_ARG);
        return;
    }
    if (!is_uid(tokens[1])) {
        out.push_back(ERR_SYNTAX);
        return;
    }
    int skill = skill_index(tokens[2]);
    if (skill < 0) {
        out.push_back(ERR_SYNTAX);
        return;
    }
    long long delta = 0;
    if (!parse_int(tokens[3], delta)) {
        out.push_back(ERR_SYNTAX);
        return;
    }
    if (!in_range(delta, -100, 100)) {
        out.push_back(ERR_RANGE);
        return;
    }
    int value = 0;
    string err = apply_score(store, history, tokens[1], skill, delta, value);
    if (!err.empty()) {
        out.push_back(err);
        return;
    }
    out.push_back("OK SCORE " + tokens[1] + " " + tokens[2] + " " + to_string(value));
}

static void handle_log(Store &store, History &history, const vector<string> &tokens, vector<string> &out) {
    if (tokens.size() != 4) {
        out.push_back(ERR_ARG);
        return;
    }
    if (!is_uid(tokens[1])) {
        out.push_back(ERR_SYNTAX);
        return;
    }
    int skill = skill_index(tokens[2]);
    if (skill < 0) {
        out.push_back(ERR_SYNTAX);
        return;
    }
    long long minutes = 0;
    if (!parse_int(tokens[3], minutes)) {
        out.push_back(ERR_SYNTAX);
        return;
    }
    if (!in_range(minutes, 1, 600)) {
        out.push_back(ERR_RANGE);
        return;
    }
    int value = 0;
    string err = apply_log(store, history, tokens[1], skill, minutes, value);
    if (!err.empty()) {
        out.push_back(err);
        return;
    }
    out.push_back("OK LOG " + tokens[1] + " " + tokens[2] + " " + to_string(value));
}

static void handle_goal(Store &store, History &history, const vector<string> &tokens, vector<string> &out) {
    if (tokens.size() != 4) {
        out.push_back(ERR_ARG);
        return;
    }
    if (!is_uid(tokens[1])) {
        out.push_back(ERR_SYNTAX);
        return;
    }
    int skill = skill_index(tokens[2]);
    if (skill < 0) {
        out.push_back(ERR_SYNTAX);
        return;
    }
    long long target = 0;
    if (!parse_int(tokens[3], target)) {
        out.push_back(ERR_SYNTAX);
        return;
    }
    if (!in_range(target, 0, 1000)) {
        out.push_back(ERR_RANGE);
        return;
    }
    string err = set_goal(store, history, tokens[1], skill, target);
    if (!err.empty()) {
        out.push_back(err);
        return;
    }
    out.push_back("OK GOAL " + tokens[1] + " " + tokens[2] + " " + to_string(target));
}

static void handle_del(Store &store, History &history, const vector<string> &tokens, vector<string> &out) {
    if (tokens.size() != 2) {
        out.push_back(ERR_ARG);
        return;
    }
    if (!is_uid(tokens[1])) {
        out.push_back(ERR_SYNTAX);
        return;
    }
    string name;
    string err = delete_user(store, history, tokens[1], name);
    if (!err.empty()) {
        out.push_back(err);
        return;
    }
    out.push_back("OK DEL " + tokens[1] + " " + name);
}

static void handle_undo(Store &store, History &history, const vector<string> &tokens, vector<string> &out) {
    if (tokens.size() != 2) {
        out.push_back(ERR_ARG);
        return;
    }
    long long count = 0;
    if (!parse_int(tokens[1], count)) {
        out.push_back(ERR_SYNTAX);
        return;
    }
    if (!in_range(count, 1, 100)) {
        out.push_back(ERR_RANGE);
        return;
    }
    int done = history.undo(store, static_cast<int>(count));
    out.push_back("OK UNDO " + to_string(done));
}

static void handle_top(Store &store, const vector<string> &tokens, vector<string> &out) {
    if (tokens.size() != 3) {
        out.push_back(ERR_ARG);
        return;
    }
    long long limit = 0;
    if (!parse_int(tokens[1], limit)) {
        out.push_back(ERR_SYNTAX);
        return;
    }
    if (!in_range(limit, 1, 100)) {
        out.push_back(ERR_RANGE);
        return;
    }
    int skill = skill_index(tokens[2]);
    if (skill < 0) {
        out.push_back(ERR_SYNTAX);
        return;
    }
    if (store.count() == 0) {
        out.push_back("EMPTY");
        return;
    }
    vector<User> ranked = top_users(store, skill, static_cast<int>(limit));
    int rank = 1;
    for (const User &user : ranked) {
        out.push_back(format_rank(rank, user, skill));
        rank += 1;
    }
}

static void handle_stats(const Store &store, const History &history, const vector<string> &tokens, vector<string> &out) {
    if (tokens.size() != 1) {
        out.push_back(ERR_ARG);
        return;
    }
    vector<string> lines = stats_report(store, static_cast<int>(history.depth()));
    for (const string &line : lines) {
        out.push_back(line);
    }
}

static void dispatch(Store &store, History &history, const vector<string> &tokens, vector<string> &out) {
    const string &verb = tokens[0];
    if (verb == "USER") {
        handle_user(store, history, tokens, out);
    } else if (verb == "SCORE") {
        handle_score(store, history, tokens, out);
    } else if (verb == "LOG") {
        handle_log(store, history, tokens, out);
    } else if (verb == "GOAL") {
        handle_goal(store, history, tokens, out);
    } else if (verb == "DEL") {
        handle_del(store, history, tokens, out);
    } else if (verb == "UNDO") {
        handle_undo(store, history, tokens, out);
    } else if (verb == "TOP") {
        handle_top(store, tokens, out);
    } else if (verb == "STATS") {
        handle_stats(store, history, tokens, out);
    } else {
        out.push_back(ERR_CMD);
    }
}

int main() {
    Store store;
    History history;
    vector<string> out;
    string raw;
    while (getline(cin, raw)) {
        vector<string> tokens = tokenize(raw);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT" || tokens[0] == "quit" || tokens[0] == "EOF") {
            break;
        }
        dispatch(store, history, tokens, out);
    }
    for (const string &line : out) {
        cout << line << "\n";
    }
    return 0;
}

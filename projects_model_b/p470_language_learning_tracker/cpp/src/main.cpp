#include "common.hpp"
using namespace std;
using namespace engine;

static bool parse_register(const vector<string> &tokens, i64 &target) {
    return tokens.size() == 4 && is_id(tokens[1]) && is_name(tokens[2])
        && to_int(tokens[3], 1, 10000, target);
}

static vector<string> route_report(const vector<string> &tokens,
                                   Registry &registry) {
    if (tokens.size() < 2) {
        return {"ERR SYNTAX"};
    }
    if (tokens[1] == "ALL") {
        vector<string> option_tokens(tokens.begin() + 2, tokens.end());
        map<string, string> options;
        if (!decode_options(option_tokens, options)) {
            return {"ERR BAD_ARG"};
        }
        Query query;
        if (!build_query(options, query)) {
            return {"ERR BAD_ARG"};
        }
        auto rows = select_rows(registry.values(), query);
        vector<string> lines;
        for (const Learner *learner : rows) {
            lines.push_back(render_detail("ROW", *learner));
        }
        lines.push_back(render_summary(calculate(rows)));
        return lines;
    }
    if (tokens.size() != 2 || !is_id(tokens[1])) {
        return {"ERR SYNTAX"};
    }
    const Learner *learner = registry.get(tokens[1]);
    if (learner == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    return {render_detail("REPORT", *learner)};
}

static vector<string> route_leaderboard(const vector<string> &tokens,
                                        Registry &registry) {
    if (tokens.size() != 3) {
        return {"ERR SYNTAX"};
    }
    string metric = tokens[1];
    if (metric != "minutes" && metric != "vocab" && metric != "grammar"
        && metric != "mastery") {
        return {"ERR BAD_ARG"};
    }
    i64 limit = 0;
    if (!to_int(tokens[2], 1, 100, limit)) {
        return {"ERR BAD_ARG"};
    }
    auto rows = leaderboard(registry.values(), metric, limit);
    if (rows.empty()) {
        return {"ERR EMPTY"};
    }
    vector<string> lines;
    i64 position = 1;
    for (const Learner *learner : rows) {
        lines.push_back(render_rank(position, *learner, metric,
                                    metric_value(*learner, metric)));
        position += 1;
    }
    return lines;
}

static vector<string> execute(const vector<string> &tokens, Registry &registry,
                              Journal &journal) {
    string command = tokens[0];
    if (command == "REGISTER") {
        i64 target = 0;
        if (!parse_register(tokens, target)) {
            return {tokens.size() == 4 ? "ERR BAD_ARG" : "ERR SYNTAX"};
        }
        return register_learner(registry, journal, tokens[1], tokens[2], target);
    }
    if (command == "LOG") {
        if (tokens.size() != 5) {
            return {"ERR SYNTAX"};
        }
        if (!is_id(tokens[1])) {
            return {"ERR BAD_ARG"};
        }
        i64 minutes = 0;
        i64 vocab = 0;
        i64 grammar = 0;
        if (!to_int(tokens[2], 0, 1440, minutes)
            || !to_int(tokens[3], 0, 1000, vocab)
            || !to_int(tokens[4], 0, 1000, grammar)) {
            return {"ERR BAD_ARG"};
        }
        return log_session(registry, journal, tokens[1], minutes, vocab, grammar);
    }
    if (command == "UPDATE") {
        if (tokens.size() != 4) {
            return {"ERR SYNTAX"};
        }
        if (!is_id(tokens[1])) {
            return {"ERR BAD_ARG"};
        }
        return update_learner(registry, journal, tokens[1], tokens[2], tokens[3]);
    }
    if (command == "REMOVE") {
        if (tokens.size() != 2) {
            return {"ERR SYNTAX"};
        }
        return remove_learner(registry, journal, tokens[1]);
    }
    if (command == "ROLLBACK") {
        if (tokens.size() != 2) {
            return {"ERR SYNTAX"};
        }
        i64 steps = 0;
        if (!to_int(tokens[1], 0, 1000, steps)) {
            return {"ERR BAD_ARG"};
        }
        i64 restored = journal.replay(registry, steps);
        return {"OK ROLLBACK steps=" + to_string(steps) + " restored="
                + to_string(restored)};
    }
    if (command == "REPORT") {
        return route_report(tokens, registry);
    }
    if (command == "LEADERBOARD") {
        return route_leaderboard(tokens, registry);
    }
    return {"ERR SYNTAX"};
}

int main(void) {
    Registry registry;
    Journal journal;
    string line;
    while (getline(cin, line)) {
        auto tokens = split_line(line);
        if (tokens.empty()) {
            continue;
        }
        if ((tokens[0] == "EXIT" || tokens[0] == "QUIT") && tokens.size() == 1) {
            break;
        }
        auto lines = execute(tokens, registry, journal);
        for (const string &output : lines) {
            cout << output << "\n";
        }
    }
    return 0;
}

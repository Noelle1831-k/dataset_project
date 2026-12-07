#include "common.hpp"

using namespace std;
using namespace engine;

CommandResult engine::dispatch(Registry &registry, Journal &journal, i64 &sequence,
                               const string &command, const vector<string> &tokens) {
    if (command == "QUIT" || command == "EXIT") {
        if (!tokens.empty()) {
            return {false, {"ERR ARG"}};
        }
        return {true, {}};
    }
    if (command == "INIT") {
        map<string, i64> values;
        string error;
        set<string> allowed = {"seed", "players", "dice", "sides"};
        if (decode_args(tokens, allowed, values, error) != Status::Ok) {
            return {false, {"ERR " + error}};
        }
        return {false, initialize_session(registry, journal, sequence, values)};
    }
    if (command == "ROLL") {
        if (!tokens.empty()) {
            return {false, {"ERR ARG"}};
        }
        return {false, perform_roll(registry, journal, sequence)};
    }
    if (command == "UNDO") {
        if (!tokens.empty()) {
            return {false, {"ERR ARG"}};
        }
        return {false, perform_undo(registry, journal, sequence)};
    }
    if (command == "STATE") {
        if (!tokens.empty()) {
            return {false, {"ERR ARG"}};
        }
        return {false, render_state(registry)};
    }
    if (command == "FILTER") {
        if (!registry.is_ready()) {
            return {false, {"ERR STATE"}};
        }
        FilterSpec spec;
        string error;
        if (parse_filter(tokens, spec, error) != Status::Ok) {
            return {false, {"ERR " + error}};
        }
        if (!validate_filter(spec, registry.config.players)) {
            return {false, {"ERR RANGE"}};
        }
        return {false, render_selection(select(registry.rolls, spec))};
    }
    if (command == "STATS") {
        if (!tokens.empty()) {
            return {false, {"ERR ARG"}};
        }
        if (!registry.is_ready()) {
            return {false, {"ERR STATE"}};
        }
        if (registry.count() == 0) {
            return {false, {"ERR EMPTY"}};
        }
        return {false, render_stats(registry.rolls, registry.config.players)};
    }
    return {false, {"ERR CMD"}};
}

int engine::run() {
    Registry registry;
    Journal journal;
    i64 sequence = 0;
    string line;
    while (getline(cin, line)) {
        vector<string> parts = tokenize(line);
        if (parts.empty()) {
            continue;
        }
        string command = parts.front();
        vector<string> tokens(parts.begin() + 1, parts.end());
        CommandResult result = dispatch(registry, journal, sequence, command, tokens);
        for (const string &output : result.lines) {
            cout << output << '\n';
        }
        if (result.stop) {
            break;
        }
    }
    return 0;
}

int main() {
    return engine::run();
}

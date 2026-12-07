#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

namespace sg {

bool execute(State& state, History& history, const std::vector<std::string>& tokens,
             std::vector<std::string>& output, bool& quit) {
    const std::string& command = tokens[0];
    if (command == "DEVICE") {
        if (tokens.size() != 3) {
            output.push_back("ERR SYNTAX");
            return false;
        }
        const std::string& id = tokens[1];
        int trust = 0;
        if (!parser::is_id(id) || !parser::parse_ranged(tokens[2], 0, 1000, trust)) {
            output.push_back("ERR ARG");
            return false;
        }
        State saved = store::snapshot(state);
        Outcome outcome = mutations::create_device(state, id, trust);
        if (outcome.ok) {
            history.push(saved);
        }
        output.push_back(outcome.line);
        return false;
    }
    if (command == "SCAN") {
        if (tokens.size() != 4) {
            output.push_back("ERR SYNTAX");
            return false;
        }
        const std::string& id = tokens[1];
        int severity = 0;
        int duration = 0;
        bool valid = parser::is_id(id);
        valid = parser::parse_ranged(tokens[2], 1, 100, severity) && valid;
        valid = parser::parse_ranged(tokens[3], 0, 10000, duration) && valid;
        if (!valid) {
            output.push_back("ERR ARG");
            return false;
        }
        State saved = store::snapshot(state);
        Outcome outcome = mutations::scan_device(state, id, severity, duration);
        if (outcome.ok) {
            history.push(saved);
        }
        output.push_back(outcome.line);
        return false;
    }
    if (command == "PATCH") {
        if (tokens.size() != 3) {
            output.push_back("ERR SYNTAX");
            return false;
        }
        const std::string& id = tokens[1];
        int delta = 0;
        if (!parser::is_id(id) ||
            !parser::parse_ranged(tokens[2], -500, 500, delta, true)) {
            output.push_back("ERR ARG");
            return false;
        }
        State saved = store::snapshot(state);
        Outcome outcome = mutations::patch_trust(state, id, delta);
        if (outcome.ok) {
            history.push(saved);
        }
        output.push_back(outcome.line);
        return false;
    }
    if (command == "LIST") {
        if (tokens.size() != 2) {
            output.push_back("ERR SYNTAX");
            return false;
        }
        int minimum = 0;
        if (!parser::parse_ranged(tokens[1], 0, 1000, minimum)) {
            output.push_back("ERR ARG");
            return false;
        }
        std::vector<Device*> chosen = query::at_risk(state, minimum);
        ranking::sort_devices(chosen);
        for (std::size_t i = 0; i < chosen.size(); i += 1) {
            output.push_back(store::format_device(*chosen[i]));
        }
        output.push_back("END " + std::to_string(chosen.size()));
        return false;
    }
    if (command == "TOP") {
        if (tokens.size() != 2) {
            output.push_back("ERR SYNTAX");
            return false;
        }
        int limit = 0;
        if (!parser::parse_ranged(tokens[1], 1, 256, limit)) {
            output.push_back("ERR ARG");
            return false;
        }
        std::vector<Device*> chosen = ranking::top_devices(
            query::all_devices(state), limit);
        for (std::size_t i = 0; i < chosen.size(); i += 1) {
            output.push_back(store::format_device(*chosen[i]));
        }
        output.push_back("END " + std::to_string(chosen.size()));
        return false;
    }
    if (command == "STATS") {
        if (tokens.size() != 1) {
            output.push_back("ERR SYNTAX");
            return false;
        }
        output.push_back(analytics::stats_line(state));
        return false;
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            output.push_back("ERR SYNTAX");
            return false;
        }
        if (!history.has_undo()) {
            output.push_back("ERR NO_UNDO");
            return false;
        }
        int remaining = history.undo(state);
        output.push_back("OK UNDO " + std::to_string(remaining));
        return false;
    }
    if (command == "QUIT") {
        if (tokens.size() != 1) {
            output.push_back("ERR SYNTAX");
            return false;
        }
        quit = true;
        return true;
    }
    output.push_back("ERR UNKNOWN");
    return false;
}

int run() {
    State state = store::new_state();
    History history;
    std::vector<std::string> output;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = parser::tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        bool quit = false;
        execute(state, history, tokens, output, quit);
        if (quit) {
            break;
        }
    }
    for (std::size_t i = 0; i < output.size(); i += 1) {
        std::cout << output[i] << "\n";
    }
    return 0;
}

}

int main() {
    return sg::run();
}

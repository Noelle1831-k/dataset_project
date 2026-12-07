#include "app.hpp"

#include <iostream>

namespace {

void emit_error(const std::string &code) {
    std::cout << "ERR " << code << "\n";
}

void handle_rank(const State &state, const std::vector<std::string> &tokens) {
    if (!state.initialized) {
        emit_error("NOT_INITIALIZED");
        return;
    }
    if (tokens.size() > 2) {
        emit_error("ARG");
        return;
    }
    int limit = static_cast<int>(state.players.size());
    if (tokens.size() == 2) {
        int parsed = 0;
        if (!parser::parse_int(tokens[1], 1, 8, parsed)) {
            emit_error("ARG");
            return;
        }
        limit = parsed;
    }
    std::vector<std::string> lines = query::leaderboard_lines(state, limit);
    for (size_t index = 0; index < lines.size(); index += 1) {
        std::cout << lines[index] << "\n";
    }
}

}

int main(void) {
    State state;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = parser::tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        std::string command = tokens[0];
        for (size_t index = 0; index < command.size(); index += 1) {
            if (command[index] >= 'a' && command[index] <= 'z') {
                command[index] = static_cast<char>(command[index] - 32);
            }
        }
        if (command == "QUIT") {
            if (tokens.size() != 1) {
                emit_error("ARG");
                continue;
            }
            std::cout << "OK BYE\n";
            return 0;
        }
        if (command == "INIT") {
            if (tokens.size() < 3) {
                emit_error("ARG");
                continue;
            }
            std::vector<std::string> names(tokens.begin() + 2, tokens.end());
            std::string code = mutations::init_game(state, tokens[1], names);
            if (!code.empty()) {
                emit_error(code);
            } else {
                std::cout << "OK INIT " << state.game
                          << " players=" << state.players.size() << "\n";
            }
            continue;
        }
        if (command == "SCORE") {
            if (tokens.size() != 3) {
                emit_error("ARG");
                continue;
            }
            int raw = 0;
            if (!parser::parse_int(tokens[2], -1000, 1000, raw)) {
                emit_error("ARG");
                continue;
            }
            std::string code = mutations::score_player(state, tokens[1], raw);
            if (!code.empty()) {
                emit_error(code);
                continue;
            }
            int index = store::find_player(state, tokens[1]);
            const Player &player = state.players[index];
            std::cout << "OK SCORE " << player.name << " raw=" << raw
                      << " applied=" << player.last << " total=" << player.total
                      << " turn=" << state.turn << "\n";
        } else if (command == "RULE") {
            std::string rule_word = tokens.size() == 2 ? tokens[1] : "";
            for (size_t index = 0; index < rule_word.size(); index += 1) {
                if (rule_word[index] >= 'a' && rule_word[index] <= 'z') {
                    rule_word[index] = static_cast<char>(rule_word[index] - 32);
                }
            }
            if (tokens.size() == 2 && rule_word == "OFF") {
                std::string code = mutations::clear_rule(state);
                if (!code.empty()) {
                    emit_error(code);
                } else {
                    std::cout << "OK RULE OFF threshold=0 bonus=0\n";
                }
                continue;
            }
            if (tokens.size() != 3) {
                emit_error("ARG");
                continue;
            }
            int threshold = 0;
            int bonus = 0;
            if (!parser::parse_int(tokens[1], -500, 500, threshold) ||
                !parser::parse_int(tokens[2], -500, 500, bonus)) {
                emit_error("ARG");
                continue;
            }
            std::string code = mutations::set_rule(state, threshold, bonus);
            if (!code.empty()) {
                emit_error(code);
            } else {
                std::cout << "OK RULE ON threshold=" << threshold
                          << " bonus=" << bonus << "\n";
            }
        } else if (command == "UNDO") {
            if (tokens.size() > 2) {
                emit_error("ARG");
                continue;
            }
            int count = 1;
            if (tokens.size() == 2) {
                if (!parser::parse_int(tokens[1], 1, 100, count)) {
                    emit_error("ARG");
                    continue;
                }
            }
            if (state.history.empty()) {
                emit_error("NO_HISTORY");
                continue;
            }
            int done = history::undo_actions(state, count);
            std::cout << "OK UNDO " << done << " turn=" << state.turn << "\n";
        } else if (command == "RANK") {
            handle_rank(state, tokens);
        } else if (command == "QUERY") {
            if (!state.initialized) {
                emit_error("NOT_INITIALIZED");
                continue;
            }
            if (tokens.size() != 2) {
                emit_error("ARG");
                continue;
            }
            std::string report = query::query_player(state, tokens[1]);
            if (report.empty()) {
                emit_error("UNKNOWN_PLAYER");
            } else {
                std::cout << report << "\n";
            }
        } else if (command == "STATS") {
            if (!state.initialized) {
                emit_error("NOT_INITIALIZED");
            } else if (tokens.size() != 1) {
                emit_error("ARG");
            } else {
                std::cout << analytics::stats_line(state) << "\n";
            }
        } else {
            emit_error("UNKNOWN_COMMAND");
        }
    }
    return 0;
}

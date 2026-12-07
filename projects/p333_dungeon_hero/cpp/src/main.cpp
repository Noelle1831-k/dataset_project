#include "app.hpp"

#include <iostream>

namespace dungeon {

static std::string handle_init(State &state, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return "ERR BAD_CMD";
    }
    int maxhp = 0;
    int atk = 0;
    int defense = 0;
    int potions = 0;
    if (!in_range(args[0], 1, 9999, maxhp)) {
        return "ERR BAD_ARG";
    }
    if (!in_range(args[1], 1, 999, atk)) {
        return "ERR BAD_ARG";
    }
    if (!in_range(args[2], 0, 999, defense)) {
        return "ERR BAD_ARG";
    }
    if (!in_range(args[3], 0, 99, potions)) {
        return "ERR BAD_ARG";
    }
    state.hero = make_hero(maxhp, atk, defense, potions);
    state.has_hero = true;
    state.rooms.clear();
    state.history.clear();
    std::string line = "OK INIT hp=" + std::to_string(maxhp) + " atk=" + std::to_string(atk);
    line += " def=" + std::to_string(defense) + " potions=" + std::to_string(potions);
    return line;
}

static std::string handle_undo(State &state, const std::vector<std::string> &args) {
    if (!state.has_hero) {
        return "ERR NO_INIT";
    }
    if (args.size() > 1) {
        return "ERR BAD_CMD";
    }
    int steps = 1;
    if (args.size() == 1) {
        if (!in_range(args[0], 1, 1000, steps)) {
            return "ERR BAD_ARG";
        }
    }
    int actual = history_undo(state, steps);
    if (actual == 0) {
        return "ERR NO_UNDO";
    }
    return "OK UNDO " + std::to_string(actual) + " undoable=" + std::to_string(history_depth(state));
}

static std::string dispatch(State &state, const std::string &command,
                            const std::vector<std::string> &args) {
    if (command == "INIT") {
        return handle_init(state, args);
    }
    if (command == "ROOM") {
        return run_room(state, args);
    }
    if (command == "MOVE") {
        if (!state.has_hero) {
            return "ERR NO_INIT";
        }
        return move_hero(state, args);
    }
    if (command == "FIGHT") {
        if (!state.has_hero) {
            return "ERR NO_INIT";
        }
        return fight(state, args);
    }
    if (command == "UNDO") {
        return handle_undo(state, args);
    }
    if (command == "QUERY") {
        return run_query(state, args);
    }
    if (command == "STATS") {
        if (!state.has_hero) {
            return "ERR NO_INIT";
        }
        if (!args.empty()) {
            return "ERR BAD_CMD";
        }
        return stats_line(state);
    }
    return "ERR BAD_CMD";
}

}

int main() {
    dungeon::State state = dungeon::new_state();
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> words = dungeon::split_tokens(line);
        if (words.empty()) {
            continue;
        }
        std::string command = dungeon::upper_text(words[0]);
        if (command == "QUIT") {
            break;
        }
        std::vector<std::string> args(words.begin() + 1, words.end());
        std::cout << dungeon::dispatch(state, command, args) << "\n";
    }
    return 0;
}

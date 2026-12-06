#include "app.hpp"

#include <iostream>

static std::string init_line(const State &state) {
    return "OK INIT planet=" + state.planet + " pop=" + std::to_string(state.pop)
        + " cap=" + std::to_string(total_capacity(state))
        + " metal=" + std::to_string(state.metal)
        + " energy=" + std::to_string(state.energy)
        + " food=" + std::to_string(state.food)
        + " science=" + std::to_string(state.science);
}

static void print_lines(const std::vector<std::string> &lines) {
    for (std::size_t index = 0; index < lines.size(); index += 1) {
        std::cout << lines[index] << "\n";
    }
}

static void handle_query(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() < 2) {
        std::cout << "ERR ARGS\n";
        return;
    }
    std::string mode = normalize_word(tokens[1]);
    if (mode == "STATE") {
        if (tokens.size() != 2) {
            std::cout << "ERR ARGS\n";
        } else {
            std::cout << state_line(state) << "\n";
        }
    } else if (mode == "ALL") {
        if (tokens.size() != 2) {
            std::cout << "ERR ARGS\n";
        } else {
            print_lines(list_lines(state, -1));
        }
    } else if (mode == "TYPE") {
        if (tokens.size() != 3) {
            std::cout << "ERR ARGS\n";
            return;
        }
        int type_id = type_index(tokens[2]);
        if (type_id < 0) {
            std::cout << "ERR TYPE\n";
        } else {
            print_lines(list_lines(state, type_id));
        }
    } else if (mode == "GET") {
        if (tokens.size() != 3) {
            std::cout << "ERR ARGS\n";
            return;
        }
        int structure_id = 0;
        if (!parse_integer(tokens[2], structure_id)) {
            std::cout << "ERR ARGS\n";
            return;
        }
        Structure *item = lookup_structure(state, structure_id);
        if (item == nullptr) {
            std::cout << "ERR ID\n";
        } else {
            std::cout << format_structure(*item) << "\n";
        }
    } else if (mode == "TOP") {
        if (tokens.size() != 3) {
            std::cout << "ERR ARGS\n";
            return;
        }
        int limit = 0;
        if (!parse_integer(tokens[2], limit)) {
            std::cout << "ERR ARGS\n";
            return;
        }
        if (limit < 1 || limit > MAX_STRUCTURES) {
            std::cout << "ERR RANGE\n";
            return;
        }
        print_lines(top_lines(state, limit));
    } else if (mode == "STATS") {
        if (tokens.size() != 2) {
            std::cout << "ERR ARGS\n";
        } else {
            std::cout << stats_line(state) << "\n";
        }
    } else {
        std::cout << "ERR ARGS\n";
    }
}

int main() {
    State state;
    std::vector<HistoryEntry> history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        std::string command = normalize_word(tokens[0]);
        if (command == "QUIT") {
            return 0;
        }
        if (command == "INIT") {
            if (tokens.size() != 2) {
                std::cout << "ERR ARGS\n";
                continue;
            }
            std::string planet = normalize_word(tokens[1]);
            if (!is_planet(planet)) {
                std::cout << "ERR PLANET\n";
                continue;
            }
            state = create_state(planet);
            history_clear(history);
            std::cout << init_line(state) << "\n";
            continue;
        }
        if (!state.initialized) {
            std::cout << "ERR INIT\n";
            continue;
        }
        if (command == "BUILD") {
            if (tokens.size() != 2) {
                std::cout << "ERR ARGS\n";
                continue;
            }
            int type_id = type_index(tokens[1]);
            if (type_id < 0) {
                std::cout << "ERR TYPE\n";
                continue;
            }
            history_record(history, state, "BUILD");
            std::string error;
            if (!mutate_build(state, type_id, error)) {
                history.pop_back();
                std::cout << error << "\n";
            } else {
                const Structure &item = state.structures.back();
                std::cout << "OK BUILD id=" << item.id << " type="
                          << type_name(item.type) << " metal=" << state.metal
                          << " energy=" << state.energy << " food=" << state.food
                          << "\n";
            }
        } else if (command == "UPGRADE") {
            if (tokens.size() != 2) {
                std::cout << "ERR ARGS\n";
                continue;
            }
            int structure_id = 0;
            if (!parse_integer(tokens[1], structure_id)) {
                std::cout << "ERR ARGS\n";
                continue;
            }
            Structure *item = find_structure(state, structure_id);
            history_record(history, state, "UPGRADE");
            std::string error;
            if (!mutate_upgrade(state, structure_id, error)) {
                history.pop_back();
                std::cout << error << "\n";
            } else {
                std::cout << "OK UPGRADE id=" << structure_id << " type="
                          << type_name(item->type) << " level=" << item->level
                          << " metal=" << state.metal << " energy=" << state.energy
                          << "\n";
            }
        } else if (command == "DEMOLISH") {
            if (tokens.size() != 2) {
                std::cout << "ERR ARGS\n";
                continue;
            }
            int structure_id = 0;
            if (!parse_integer(tokens[1], structure_id)) {
                std::cout << "ERR ARGS\n";
                continue;
            }
            Structure *item = find_structure(state, structure_id);
            std::string kind = item == nullptr ? "NONE" : type_name(item->type);
            history_record(history, state, "DEMOLISH");
            std::string error;
            if (!mutate_demolish(state, structure_id, error)) {
                history.pop_back();
                std::cout << error << "\n";
            } else {
                std::cout << "OK DEMOLISH id=" << structure_id << " type=" << kind
                          << " metal=" << state.metal << " energy=" << state.energy
                          << " food=" << state.food << "\n";
            }
        } else if (command == "STEP") {
            if (tokens.size() != 2) {
                std::cout << "ERR ARGS\n";
                continue;
            }
            int ticks = 0;
            if (!parse_integer(tokens[1], ticks)) {
                std::cout << "ERR ARGS\n";
                continue;
            }
            if (ticks < 1 || ticks > MAX_STEP) {
                std::cout << "ERR RANGE\n";
                continue;
            }
            history_record(history, state, "STEP");
            advance_state(state, ticks);
            std::cout << "OK STEP ticks=" << ticks << " tick=" << state.tick
                      << " pop=" << state.pop << " cap=" << total_capacity(state)
                      << " metal=" << state.metal << " energy=" << state.energy
                      << " food=" << state.food << " science=" << state.science
                      << " alerts=" << state.alerts << "\n";
        } else if (command == "QUERY") {
            handle_query(state, tokens);
        } else if (command == "UNDO") {
            if (tokens.size() != 1) {
                std::cout << "ERR ARGS\n";
                continue;
            }
            std::string action;
            std::string error;
            if (!history_undo(history, action, state)) {
                std::cout << "ERR UNDO\n";
            } else {
                std::cout << "OK UNDO action=" << action << "\n";
            }
        } else {
            std::cout << "ERR CMD\n";
        }
    }
    return 0;
}

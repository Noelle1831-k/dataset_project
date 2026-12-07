#include "app.hpp"

namespace mutations {

std::string init_game(State &state, const std::string &game,
                      const std::vector<std::string> &names) {
    if (!parser::valid_name(game, 20)) {
        return "ARG";
    }
    if (names.size() < 2) {
        return "ARG";
    }
    if (names.size() > 8) {
        return "TOO_MANY_PLAYERS";
    }
    for (size_t left = 0; left < names.size(); left += 1) {
        if (!parser::valid_name(names[left], 16)) {
            return "ARG";
        }
        for (size_t right = left + 1; right < names.size(); right += 1) {
            if (names[left] == names[right]) {
                return "DUPLICATE_PLAYER";
            }
        }
    }
    store::reset_state(state, game, names);
    return "";
}

std::string score_player(State &state, const std::string &name, int raw) {
    if (!state.initialized) {
        return "NOT_INITIALIZED";
    }
    int index = store::find_player(state, name);
    if (index < 0) {
        return "UNKNOWN_PLAYER";
    }
    Player &player = state.players[index];
    int applied = raw;
    if (state.rule_enabled && raw >= state.threshold) {
        applied = raw + state.bonus;
    }
    Action action = history::score_action(index, player, state.turn);
    history::push_action(state, action);
    player.total += applied;
    player.plays += 1;
    player.last = applied;
    if (applied > player.best) {
        player.best = applied;
    }
    state.turn += 1;
    return "";
}

std::string set_rule(State &state, int threshold, int bonus) {
    if (!state.initialized) {
        return "NOT_INITIALIZED";
    }
    history::push_action(state, history::rule_action(state));
    state.rule_enabled = true;
    state.threshold = threshold;
    state.bonus = bonus;
    return "";
}

std::string clear_rule(State &state) {
    if (!state.initialized) {
        return "NOT_INITIALIZED";
    }
    history::push_action(state, history::rule_action(state));
    state.rule_enabled = false;
    state.threshold = 0;
    state.bonus = 0;
    return "";
}

}

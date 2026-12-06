#include "app.hpp"

History create_history() {
    return History();
}

void record_action(History &history, const Action &action) {
    history.actions.push_back(action);
    while (static_cast<int>(history.actions.size()) > MAX_HISTORY) {
        history.actions.erase(history.actions.begin());
    }
}

void restore_team(State &state, const Team &snapshot) {
    Team *team = find_team(state, snapshot.id);
    if (team == nullptr) {
        state.teams.push_back(snapshot);
        return;
    }
    *team = snapshot;
}

void restore_player(State &state, const Player &snapshot, bool active) {
    Player *player = find_player_any(state, snapshot.id);
    if (player == nullptr) {
        Player restored = snapshot;
        restored.active = active;
        state.players.push_back(restored);
        return;
    }
    *player = snapshot;
    player->active = active;
}

bool undo_one(State &state, History &history) {
    if (history.actions.empty()) {
        return false;
    }
    Action action = history.actions.back();
    history.actions.pop_back();
    if (action.kind == 1) {
        remove_team(state, action.team_a_id);
    } else if (action.kind == 2) {
        Player *player = find_player(state, action.player_id);
        if (player != nullptr) {
            player->active = false;
        }
        restore_team(state, action.team_a);
    } else if (action.kind == 3) {
        restore_team(state, action.team_a);
        restore_player(state, action.player, true);
    } else if (action.kind == 4) {
        restore_team(state, action.team_a);
        restore_player(state, action.player, true);
    } else if (action.kind == 5) {
        restore_team(state, action.team_a);
        restore_team(state, action.team_b);
    }
    return true;
}

std::string cmd_undo(State &state, History &history,
                     const std::string &raw_steps) {
    long long steps = 0;
    if (!parse_integer(raw_steps, steps)) {
        return "ERR SYNTAX";
    }
    if (steps < 1 || steps > MAX_HISTORY) {
        return "ERR VALUE";
    }
    int reverted = 0;
    while (reverted < steps && !history.actions.empty()) {
        undo_one(state, history);
        reverted += 1;
    }
    return "OK UNDO " + std::to_string(reverted) + " " +
           std::to_string(history.actions.size());
}

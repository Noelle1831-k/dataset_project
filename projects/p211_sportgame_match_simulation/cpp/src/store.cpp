#include "app.hpp"

MatchState new_state() {
    MatchState state;
    state.ready = false;
    state.sport = "";
    state.home = "";
    state.away = "";
    state.venue = "";
    state.weather = "";
    state.total_ticks = 0;
    state.tick = 0;
    state.home_score = 0;
    state.away_score = 0;
    state.momentum = 0;
    state.rng = 20261104;
    state.finished = false;
    return state;
}

void reset_state(MatchState &state, const MatchState &fresh) {
    state = fresh;
}

std::string side_name(const MatchState &state, const std::string &side) {
    if (side == "HOME") {
        return state.home;
    }
    return state.away;
}

std::string opponent(const std::string &side) {
    if (side == "HOME") {
        return "AWAY";
    }
    return "HOME";
}

std::string team_side(const MatchState &state, const std::string &name) {
    if (!state.ready) {
        return "";
    }
    if (name == state.home) {
        return "HOME";
    }
    if (name == state.away) {
        return "AWAY";
    }
    return "";
}

std::vector<Player *> roster(MatchState &state, const std::string &side) {
    std::vector<Player *> squad;
    for (int index = 0; index < (int)state.players.size(); index += 1) {
        if (state.players[index].team == side) {
            squad.push_back(&state.players[index]);
        }
    }
    return squad;
}

Player *find_player(MatchState &state, const std::string &name) {
    for (int index = 0; index < (int)state.players.size(); index += 1) {
        if (state.players[index].name == name) {
            return &state.players[index];
        }
    }
    return NULL;
}

int effective(int value, int stamina) {
    return (value * (60 + stamina)) / 100;
}

int team_attack(MatchState &state, const std::string &side) {
    std::vector<Player *> squad = roster(state, side);
    if (squad.size() == 0) {
        return 60;
    }
    int total = 0;
    for (int index = 0; index < (int)squad.size(); index += 1) {
        total += effective(squad[index]->attack, squad[index]->stamina);
    }
    return total;
}

int team_defense(MatchState &state, const std::string &side) {
    std::vector<Player *> squad = roster(state, side);
    if (squad.size() == 0) {
        return 60;
    }
    int total = 0;
    for (int index = 0; index < (int)squad.size(); index += 1) {
        total += effective(squad[index]->defense, squad[index]->stamina);
    }
    return total;
}

Player *scoring_player(MatchState &state, const std::string &side, int index) {
    std::vector<Player *> squad = roster(state, side);
    if (squad.size() == 0) {
        return NULL;
    }
    return squad[index % (int)squad.size()];
}

int sport_points(const std::string &sport, int roll) {
    if (sport == "SOCCER" || sport == "HOCKEY") {
        return 1;
    }
    if (sport == "BASKET") {
        if (roll % 7 == 0) {
            return 3;
        }
        return 2;
    }
    return clamp(roll % 4, 0, 3);
}

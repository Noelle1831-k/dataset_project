#include "app.hpp"

static const std::vector<std::string> VENUES = {"HOME", "AWAY", "NEUTRAL"};
static const std::vector<std::string> WEATHERS = {"CLEAR", "RAIN", "WIND"};
static const std::vector<std::string> ACTIONS = {"ATTACK", "DEFEND", "PRESS", "REST"};
static const int ACTION_ATK[4] = {12000, 8000, 10000, 6000};
static const int ACTION_DEF[4] = {8000, 12000, 10000, 9000};
static const int ACTION_COST[4] = {10, 4, 8, -14};
static const long long RNG_MOD = 2147483648LL;
static const long long RNG_MUL = 1664525LL;
static const long long RNG_ADD = 1013904223LL;

static int action_index(const std::string &action) {
    for (int index = 0; index < (int)ACTIONS.size(); index += 1) {
        if (ACTIONS[index] == action) {
            return index;
        }
    }
    return -1;
}

std::string init_match(MatchState &state, const std::vector<std::string> &args) {
    if (args.size() != 6) {
        return "INIT";
    }
    std::string sport = upper(args[0]);
    if (!is_sport(sport)) {
        return "SPORT";
    }
    std::string home = args[1];
    std::string away = args[2];
    if (!valid_name(home) || !valid_name(away)) {
        return "NAME";
    }
    if (home == away) {
        return "TEAM";
    }
    std::string venue = upper(args[3]);
    if (!contains(VENUES, venue)) {
        return "VENUE";
    }
    std::string weather = upper(args[4]);
    if (!contains(WEATHERS, weather)) {
        return "WEATHER";
    }
    int ticks = 0;
    if (!parse_int(args[5], 1, 60, ticks)) {
        return "TICKS";
    }
    MatchState fresh = new_state();
    fresh.ready = true;
    fresh.sport = sport;
    fresh.home = home;
    fresh.away = away;
    fresh.venue = venue;
    fresh.weather = weather;
    fresh.total_ticks = ticks;
    fresh.rng = (20261104LL + (long long)home.size() * 977LL +
                 (long long)away.size() * 131LL + (long long)ticks * 7LL) % RNG_MOD;
    reset_state(state, fresh);
    return "";
}

std::string sign_player(MatchState &state, const std::vector<std::string> &args) {
    if (!state.ready) {
        return "NOINIT";
    }
    if (args.size() != 5) {
        return "ARGS";
    }
    std::string side = team_side(state, args[0]);
    if (side == "") {
        return "TEAM";
    }
    std::string name = args[1];
    if (!valid_name(name)) {
        return "NAME";
    }
    if (find_player(state, name) != nullptr) {
        return "DUP";
    }
    int attack = 0;
    int defense = 0;
    int stamina = 0;
    bool ok = parse_int(args[2], 1, 99, attack);
    ok = parse_int(args[3], 1, 99, defense) && ok;
    ok = parse_int(args[4], 0, 100, stamina) && ok;
    if (!ok) {
        return "ATTR";
    }
    if ((int)roster(state, side).size() >= 5) {
        return "FULL";
    }
    Player player;
    player.team = side;
    player.name = name;
    player.attack = attack;
    player.defense = defense;
    player.stamina = stamina;
    player.points = 0;
    state.players.push_back(player);
    return "";
}

int drift_momentum(int value) {
    if (value > 0) {
        return clamp(value - 3, 0, 100);
    }
    if (value < 0) {
        return clamp(value + 3, -100, 0);
    }
    return 0;
}

void drain_squad(MatchState &state, const std::string &side, int cost) {
    std::vector<Player *> squad = roster(state, side);
    for (int index = 0; index < (int)squad.size(); index += 1) {
        squad[index]->stamina = clamp(squad[index]->stamina - cost, 0, 100);
    }
}

std::string act_tick(MatchState &state, const std::vector<std::string> &args,
                     std::vector<MatchState> &stack) {
    if (!state.ready) {
        return "NOINIT";
    }
    if (args.size() != 2) {
        return "ARGS";
    }
    std::string side = team_side(state, args[0]);
    if (side == "") {
        return "TEAM";
    }
    std::string action = upper(args[1]);
    int slot = action_index(action);
    if (slot < 0) {
        return "ACTION";
    }
    if (state.finished || state.tick >= state.total_ticks) {
        return "FINISHED";
    }
    int weather_bp = 9600;
    if (state.weather == "CLEAR") {
        weather_bp = 10000;
    } else if (state.weather == "RAIN") {
        weather_bp = 9200;
    }
    int venue_bp = 10000;
    if (state.venue == "HOME") {
        venue_bp = side == "HOME" ? 10600 : 9400;
    } else if (state.venue == "AWAY") {
        venue_bp = side == "HOME" ? 9400 : 10600;
    }
    int scaled_atk = team_attack(state, side) * ACTION_ATK[slot] / 10000;
    scaled_atk = scaled_atk * weather_bp / 10000;
    scaled_atk = scaled_atk * venue_bp / 10000;
    int scaled_def = team_defense(state, opponent(side)) * ACTION_DEF[slot] / 10000;
    int momentum_bp = state.momentum * 6;
    if (side == "AWAY") {
        momentum_bp = -momentum_bp;
    }
    int chance = 4500 + (scaled_atk - scaled_def) * 12 + momentum_bp;
    chance = clamp(chance, 500, 9200);
    push_snapshot(state, stack);
    state.rng = (state.rng * RNG_MUL + RNG_ADD) % RNG_MOD;
    int roll = (int)(state.rng % 10000);
    state.tick += 1;
    int gained = 0;
    std::string result = "MISS";
    if (roll < chance) {
        gained = sport_points(state.sport, roll);
        if (side == "HOME") {
            state.home_score += gained;
        } else {
            state.away_score += gained;
        }
        Player *scorer = scoring_player(state, side, state.tick +
                                             (side == "HOME" ? state.home_score : state.away_score));
        if (scorer != nullptr) {
            scorer->points += gained;
        }
        int swing = side == "HOME" ? 10 : -10;
        state.momentum = clamp(state.momentum + swing, -100, 100);
        result = state.sport != "BASKET" ? "GOAL" : "SCORE";
    } else {
        state.momentum = drift_momentum(state.momentum);
    }
    drain_squad(state, side, ACTION_COST[slot]);
    Event event;
    event.tick = state.tick;
    event.text = side_name(state, side) + " " + action + " " + result + " " +
                 std::to_string(gained);
    state.events.push_back(event);
    if (state.tick >= state.total_ticks) {
        state.finished = true;
    }
    return "";
}

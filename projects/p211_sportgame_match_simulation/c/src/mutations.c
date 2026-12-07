#include "app.h"

static const char *const VENUES[3] = {"HOME", "AWAY", "NEUTRAL"};
static const char *const WEATHERS[3] = {"CLEAR", "RAIN", "WIND"};
static const char *const ACTIONS[4] = {"ATTACK", "DEFEND", "PRESS", "REST"};
static const int ACTION_ATK[4] = {12000, 8000, 10000, 6000};
static const int ACTION_DEF[4] = {8000, 12000, 10000, 9000};
static const int ACTION_COST[4] = {10, 4, 8, -14};
static const long long RNG_MOD = 2147483648LL;
static const long long RNG_MUL = 1664525LL;
static const long long RNG_ADD = 1013904223LL;

static int action_index(const char *action) {
    for (int index = 0; index < 4; index += 1) {
        if (strcmp(ACTIONS[index], action) == 0) {
            return index;
        }
    }
    return -1;
}

const char *init_match(MatchState *state, const Tokens *args) {
    if (args->count != 6) {
        return "INIT";
    }
    char sport[10];
    upper_copy(args->items[0], sport, sizeof(sport));
    if (strcmp(sport, "SOCCER") != 0 && strcmp(sport, "BASKET") != 0 &&
        strcmp(sport, "HOCKEY") != 0) {
        return "SPORT";
    }
    if (!name_valid(args->items[1]) || !name_valid(args->items[2])) {
        return "NAME";
    }
    if (strcmp(args->items[1], args->items[2]) == 0) {
        return "TEAM";
    }
    char venue[10];
    char weather[10];
    upper_copy(args->items[3], venue, sizeof(venue));
    if (!list_contains(VENUES, 3, venue)) {
        return "VENUE";
    }
    upper_copy(args->items[4], weather, sizeof(weather));
    if (!list_contains(WEATHERS, 3, weather)) {
        return "WEATHER";
    }
    int ticks = 0;
    if (!parse_int(args->items[5], 1, 60, &ticks)) {
        return "TICKS";
    }
    MatchState fresh = state_new();
    fresh.ready = true;
    copy_text(fresh.sport, sizeof(fresh.sport), sport);
    copy_text(fresh.home, sizeof(fresh.home), args->items[1]);
    copy_text(fresh.away, sizeof(fresh.away), args->items[2]);
    copy_text(fresh.venue, sizeof(fresh.venue), venue);
    copy_text(fresh.weather, sizeof(fresh.weather), weather);
    fresh.total_ticks = ticks;
    fresh.rng = (20261104LL + (long long)strlen(args->items[1]) * 977LL +
                 (long long)strlen(args->items[2]) * 131LL + (long long)ticks * 7LL) % RNG_MOD;
    state_assign(state, &fresh);
    return NULL;
}

const char *sign_player(MatchState *state, const Tokens *args) {
    if (!state->ready) {
        return "NOINIT";
    }
    if (args->count != 5) {
        return "ARGS";
    }
    const char *side = team_side(state, args->items[0]);
    if (side == NULL) {
        return "TEAM";
    }
    if (!name_valid(args->items[1])) {
        return "NAME";
    }
    if (find_player_index(state, args->items[1]) >= 0) {
        return "DUP";
    }
    int attack = 0;
    int defense = 0;
    int stamina = 0;
    bool ok = parse_int(args->items[2], 1, 99, &attack);
    ok = parse_int(args->items[3], 1, 99, &defense) && ok;
    ok = parse_int(args->items[4], 0, 100, &stamina) && ok;
    if (!ok) {
        return "ATTR";
    }
    int squad[MAX_ROSTER];
    int count = roster_indices(state, side, squad, MAX_ROSTER);
    if (count >= MAX_ROSTER) {
        return "FULL";
    }
    if (state->player_count >= MAX_PLAYERS) {
        return "FULL";
    }
    Player *player = &state->players[state->player_count];
    copy_text(player->team, sizeof(player->team), side);
    copy_text(player->name, sizeof(player->name), args->items[1]);
    player->attack = attack;
    player->defense = defense;
    player->stamina = stamina;
    player->points = 0;
    state->player_count += 1;
    return NULL;
}

int drift_momentum(int value) {
    if (value > 0) {
        return clamp_int(value - 3, 0, 100);
    }
    if (value < 0) {
        return clamp_int(value + 3, -100, 0);
    }
    return 0;
}

void drain_squad(MatchState *state, const char *side, int cost) {
    int squad[MAX_ROSTER];
    int count = roster_indices(state, side, squad, MAX_ROSTER);
    for (int index = 0; index < count; index += 1) {
        Player *player = &state->players[squad[index]];
        player->stamina = clamp_int(player->stamina - cost, 0, 100);
    }
}

const char *act_tick(MatchState *state, const Tokens *args, History *history) {
    if (!state->ready) {
        return "NOINIT";
    }
    if (args->count != 2) {
        return "ARGS";
    }
    const char *side = team_side(state, args->items[0]);
    if (side == NULL) {
        return "TEAM";
    }
    char action[ACTION_CAP];
    upper_copy(args->items[1], action, ACTION_CAP);
    int slot = action_index(action);
    if (slot < 0) {
        return "ACTION";
    }
    if (state->finished || state->tick >= state->total_ticks) {
        return "FINISHED";
    }
    int weather_bp = 9600;
    if (strcmp(state->weather, "CLEAR") == 0) {
        weather_bp = 10000;
    } else if (strcmp(state->weather, "RAIN") == 0) {
        weather_bp = 9200;
    }
    int venue_bp = 10000;
    if (strcmp(state->venue, "HOME") == 0) {
        venue_bp = strcmp(side, "HOME") == 0 ? 10600 : 9400;
    } else if (strcmp(state->venue, "AWAY") == 0) {
        venue_bp = strcmp(side, "HOME") == 0 ? 9400 : 10600;
    }
    int scaled_atk = team_attack(state, side) * ACTION_ATK[slot] / 10000;
    scaled_atk = scaled_atk * weather_bp / 10000;
    scaled_atk = scaled_atk * venue_bp / 10000;
    int scaled_def = team_defense(state, opponent(side)) * ACTION_DEF[slot] / 10000;
    int momentum_bp = state->momentum * 6;
    if (strcmp(side, "AWAY") == 0) {
        momentum_bp = -momentum_bp;
    }
    int chance = 4500 + (scaled_atk - scaled_def) * 12 + momentum_bp;
    chance = clamp_int(chance, 500, 9200);
    history_push(history, state);
    state->rng = (state->rng * RNG_MUL + RNG_ADD) % RNG_MOD;
    int roll = (int)(state->rng % 10000);
    state->tick += 1;
    int gained = 0;
    const char *result = "MISS";
    if (roll < chance) {
        gained = sport_points(state->sport, roll);
        if (strcmp(side, "HOME") == 0) {
            state->home_score += gained;
        } else {
            state->away_score += gained;
        }
        int scorer = scoring_player_index(state, side, state->tick +
                     (strcmp(side, "HOME") == 0 ? state->home_score : state->away_score));
        if (scorer >= 0) {
            state->players[scorer].points += gained;
        }
        int swing = strcmp(side, "HOME") == 0 ? 10 : -10;
        state->momentum = clamp_int(state->momentum + swing, -100, 100);
        result = strcmp(state->sport, "BASKET") != 0 ? "GOAL" : "SCORE";
    } else {
        state->momentum = drift_momentum(state->momentum);
    }
    drain_squad(state, side, ACTION_COST[slot]);
    if (state->event_count < MAX_EVENTS) {
        Event *event = &state->events[state->event_count];
        event->tick = state->tick;
        snprintf(event->text, sizeof(event->text), "%s %s %s %d",
                 side_name(state, side), action, result, gained);
        state->event_count += 1;
    }
    if (state->tick >= state->total_ticks) {
        state->finished = true;
    }
    return NULL;
}

#include "app.h"

void print_player(const Player *player) {
    printf("PLAYER %s %s %d %d %d %d\n", player->name, player->team,
           player->attack, player->defense, player->stamina, player->points);
}

void print_state(const MatchState *state) {
    printf("STATE tick=%d/%d home=%s:%d away=%s:%d momentum=%d weather=%s venue=%s players=%d\n",
           state->tick, state->total_ticks, state->home, state->home_score,
           state->away, state->away_score, state->momentum, state->weather,
           state->venue, state->player_count);
}

void query_command(MatchState *state, const Tokens *args) {
    if (!state->ready) {
        printf("ERR NOINIT\n");
        return;
    }
    if (args->count < 1) {
        printf("ERR ARGS\n");
        return;
    }
    char sub[16];
    upper_copy(args->items[0], sub, sizeof(sub));
    if (strcmp(sub, "SCORE") == 0 && args->count == 1) {
        printf("SCORE %s %d %s %d\n", state->home, state->home_score,
               state->away, state->away_score);
        return;
    }
    if (strcmp(sub, "TICKS") == 0 && args->count == 1) {
        printf("TICKS %d %d\n", state->tick, state->total_ticks);
        return;
    }
    if (strcmp(sub, "PLAYER") == 0 && args->count == 2) {
        int found = find_player_index(state, args->items[1]);
        if (found < 0) {
            printf("ERR PLAYER\n");
            return;
        }
        print_player(&state->players[found]);
        return;
    }
    if (strcmp(sub, "ROSTER") == 0 && args->count == 2) {
        const char *side = team_side(state, args->items[1]);
        if (side == NULL) {
            printf("ERR TEAM\n");
            return;
        }
        int squad[MAX_ROSTER];
        int count = roster_indices(state, side, squad, MAX_ROSTER);
        printf("ROSTER %s %d\n", args->items[1], count);
        for (int index = 0; index < count; index += 1) {
            print_player(&state->players[squad[index]]);
        }
        return;
    }
    if (strcmp(sub, "EVENTS") == 0 && args->count == 2) {
        int wanted = 0;
        if (!parse_int(args->items[1], 1, 1000, &wanted)) {
            printf("ERR RANGE\n");
            return;
        }
        int started = state->event_count - wanted;
        if (started < 0) {
            started = 0;
        }
        printf("EVENTS %d\n", state->event_count - started);
        for (int index = started; index < state->event_count; index += 1) {
            printf("EVENT %d %s\n", state->events[index].tick, state->events[index].text);
        }
        return;
    }
    printf("ERR SUB\n");
}

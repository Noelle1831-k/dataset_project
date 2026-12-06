#include "app.h"

int avg_tier_milli(const State *state, const char *eid) {
    int total = 0;
    int count = 0;
    int i = 0;
    while (i < state->attendee_count) {
        if (strcmp(state->attendees[i].eid, eid) == 0) {
            int pi = find_player(state, state->attendees[i].pid);
            if (pi >= 0) {
                total += state->players[pi].tier;
                count += 1;
            }
        }
        i += 1;
    }
    if (count == 0) {
        return 0;
    }
    return total * 1000 / count;
}

int score_game(const Event *event, const Game *game, int party, int avg_milli) {
    int fit = 100 - abs(2 * party - (game->minp + game->maxp));
    if (fit < 0) {
        fit = 0;
    }
    int target = (avg_milli * 2 + 500) / 1000;
    int cx = 50 - 5 * abs(game->complexity - target);
    if (cx < 0) {
        cx = 0;
    }
    int dur = (event->minutes - game->minutes) * 100 / event->minutes;
    return fit * 3 + cx * 2 + dur;
}

static int comes_first(const Event *event, const Game *left, const Game *right,
                       int party, int avg_milli) {
    int ls = score_game(event, left, party, avg_milli);
    int rs = score_game(event, right, party, avg_milli);
    if (ls != rs) {
        return ls > rs;
    }
    if (left->minutes != right->minutes) {
        return left->minutes < right->minutes;
    }
    return strcmp(left->id, right->id) < 0;
}

int cmd_recommend(State *state, const Tokens *tokens) {
    if (tokens->argc != 2 && tokens->argc != 3) {
        printf("ERR BAD_ARGS\n");
        return 0;
    }
    const char *eid = tokens->argv[1];
    int k = 3;
    if (tokens->argc == 3) {
        if (!parse_int(tokens->argv[2], 1, MAX_K, &k)) {
            printf("ERR BAD_ARGS\n");
            return 0;
        }
    }
    int ev = find_event(state, eid);
    if (ev < 0) {
        printf("ERR NO_EVENT\n");
        return 0;
    }
    int party = party_size(state, eid);
    if (party == 0) {
        printf("ERR NO_ATTENDEES\n");
        return 0;
    }
    int avg_milli = avg_tier_milli(state, eid);
    Game *pool[MAX_GAMES];
    int count = 0;
    int i = 0;
    while (i < state->game_count) {
        Game *game = &state->games[i];
        if (party >= game->minp && party <= game->maxp &&
            game->minutes <= state->events[ev].minutes) {
            pool[count] = game;
            count += 1;
        }
        i += 1;
    }
    int pos = 1;
    while (pos < count) {
        Game *key = pool[pos];
        int slot = pos - 1;
        while (slot >= 0) {
            if (comes_first(&state->events[ev], pool[slot], key, party, avg_milli)) {
                break;
            }
            pool[slot + 1] = pool[slot];
            slot -= 1;
        }
        pool[slot + 1] = key;
        pos += 1;
    }
    int shown = count < k ? count : k;
    printf("REC %s n=%d party=%d\n", eid, shown, party);
    i = 0;
    while (i < shown) {
        Game *game = pool[i];
        printf("G %s %d %d %s\n", game->id,
               score_game(&state->events[ev], game, party, avg_milli),
               game->minutes, game->title);
        i += 1;
    }
    return 1;
}

#include "app.h"

int compare_players(const Player *left, const Player *right) {
    if (left->points != right->points) {
        return left->points > right->points ? -1 : 1;
    }
    if (left->attack != right->attack) {
        return left->attack > right->attack ? -1 : 1;
    }
    int order = strcmp(left->name, right->name);
    if (order < 0) {
        return -1;
    }
    if (order > 0) {
        return 1;
    }
    return 0;
}

void build_rank_order(MatchState *state, int *order, int *count) {
    int total = state->player_count;
    for (int index = 0; index < total; index += 1) {
        order[index] = index;
    }
    int position = 0;
    while (position < total) {
        int best = position;
        int scan = position + 1;
        while (scan < total) {
            Player *left = &state->players[order[scan]];
            Player *right = &state->players[order[best]];
            if (compare_players(left, right) < 0) {
                best = scan;
            }
            scan += 1;
        }
        if (best != position) {
            int swap = order[position];
            order[position] = order[best];
            order[best] = swap;
        }
        position += 1;
    }
    *count = total;
}

void rank_command(MatchState *state, const Tokens *args) {
    if (!state->ready) {
        printf("ERR NOINIT\n");
        return;
    }
    if (args->count != 1) {
        printf("ERR ARGS\n");
        return;
    }
    int limit = 0;
    if (!parse_int(args->items[0], 1, 100, &limit)) {
        printf("ERR RANGE\n");
        return;
    }
    int order[MAX_PLAYERS];
    int count = 0;
    build_rank_order(state, order, &count);
    if (count == 0) {
        printf("RANK EMPTY\n");
        return;
    }
    if (limit > count) {
        limit = count;
    }
    for (int position = 0; position < limit; position += 1) {
        Player *player = &state->players[order[position]];
        printf("RANK %d %s %s %d\n", position + 1, player->name, player->team, player->points);
    }
}

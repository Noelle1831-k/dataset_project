#include "app.h"

static int rank_compare(const void *left, const void *right) {
    const Player *a = *(const Player *const *)left;
    const Player *b = *(const Player *const *)right;
    if (a->revenue < b->revenue) {
        return 1;
    }
    if (a->revenue > b->revenue) {
        return -1;
    }
    ll left_avg = player_avg_x100(a);
    ll right_avg = player_avg_x100(b);
    if (left_avg < right_avg) {
        return 1;
    }
    if (left_avg > right_avg) {
        return -1;
    }
    if (a->trades < b->trades) {
        return 1;
    }
    if (a->trades > b->trades) {
        return -1;
    }
    int order = strcmp(a->pid, b->pid);
    if (order < 0) {
        return -1;
    }
    if (order > 0) {
        return 1;
    }
    return 0;
}

void cmd_rank(Board *board, char tokens[][MAX_TOKEN_LEN], int argc,
              char *out, size_t cap) {
    if (argc != 2) {
        output_set(out, cap, "ERR ARG");
        return;
    }
    ll limit = 0;
    if (!bounded_int(tokens[1], 0, 1000000000LL, &limit)) {
        output_set(out, cap, "ERR ARG");
        return;
    }
    const Player *sellers[MAX_PLAYERS];
    int count = 0;
    int i = 0;
    while (i < board->state.player_count) {
        const Player *player = &board->state.players[i];
        if (player->revenue > 0) {
            sellers[count] = player;
            count++;
        }
        i++;
    }
    qsort(sellers, (size_t)count, sizeof(const Player *), rank_compare);
    ll shown = limit;
    if (shown > (ll)count) {
        shown = count;
    }
    snprintf(out, cap, "RANK %lld", shown);
    ll pos = 0;
    while (pos < shown) {
        char line[300];
        const Player *player = sellers[pos];
        snprintf(line, sizeof(line), "\n%lld %s %lld %lld %lld",
                 pos + 1, player->pid, player->revenue, player->trades,
                 player_avg_x100(player));
        output_append(out, cap, line);
        pos++;
    }
}

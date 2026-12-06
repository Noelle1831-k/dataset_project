#include "app.h"

int rank_less(const Player *left, const Player *right) {
    int left_score = score_of(left);
    int right_score = score_of(right);
    if (left_score != right_score) {
        return left_score > right_score;
    }
    if (left->vp != right->vp) {
        return left->vp > right->vp;
    }
    return numeric_key(left) < numeric_key(right);
}

int ranked_order(const Game *game, int *order) {
    int count = game->count;
    int index;
    int slot;
    for (index = 0; index < count; index += 1) {
        order[index] = index;
    }
    for (index = 0; index < count; index += 1) {
        for (slot = index + 1; slot < count; slot += 1) {
            const Player *left = &game->players[order[index]];
            const Player *right = &game->players[order[slot]];
            if (rank_less(right, left)) {
                int swap = order[index];
                order[index] = order[slot];
                order[slot] = swap;
            }
        }
    }
    return count;
}

void cmd_state(Game *game, char *tokens[], int ntok, Out *out) {
    int order[MAX_PLAYERS];
    int count;
    int index;
    (void)tokens;
    (void)ntok;
    if (!game->ready) {
        out_add(out, "ERR NO_INIT");
        return;
    }
    count = ranked_order(game, order);
    out_format(out, "STATE %d", count);
    for (index = 0; index < count; index += 1) {
        const Player *player = &game->players[order[index]];
        out_format(out, "RANK %d %s %d", index + 1, player->pid, score_of(player));
    }
}

#include "common.h"

static int ranked_compare(const void *left, const void *right) {
    const Ranked *a = (const Ranked *)left;
    const Ranked *b = (const Ranked *)right;
    if (a->score != b->score) return a->score > b->score ? -1 : 1;
    if (a->player.goal != b->player.goal) return a->player.goal > b->player.goal ? -1 : 1;
    if (a->player.res != b->player.res) return a->player.res > b->player.res ? -1 : 1;
    return strcmp(a->player.id, b->player.id);
}

void srch_top_k(const Registry *registry, int64_t target, int limit, int role,
                int64_t min_score, BoardResult *board) {
    board->shown = 0;
    board->total = 0;
    for (int index = 0; index < registry->count; index++) {
        const Player *player = &registry->items[index];
        int64_t score = dom_score(player, target);
        if (role >= 0 && player->role != role) continue;
        if (score < min_score) continue;
        board->items[board->shown].player = *player;
        board->items[board->shown].score = score;
        board->shown++;
    }
    board->total = board->shown;
    qsort(board->items, (size_t)board->shown, sizeof(Ranked), ranked_compare);
    if (board->shown > limit) board->shown = limit;
}

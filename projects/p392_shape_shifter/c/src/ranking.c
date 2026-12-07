#include "app.h"

RankEntry contribution(const Game *game, const Piece *piece) {
    RankEntry entry;
    entry.id = piece->id;
    entry.score = 0;
    entry.hit = 0;
    entry.off = 0;
    if (!piece->placed) {
        return entry;
    }
    CellSet cells = piece_cells(piece);
    for (int index = 0; index < cells.count; ++index) {
        int x = cells.items[index].x;
        int y = cells.items[index].y;
        if (!in_board(game, x, y)) {
            continue;
        }
        if (game->target[y][x]) {
            entry.hit += 1;
        } else {
            entry.off += 1;
        }
    }
    entry.score = entry.hit * 10 - entry.off * 3;
    return entry;
}

static int compare_rank(const void *left, const void *right) {
    const RankEntry *a = (const RankEntry *)left;
    const RankEntry *b = (const RankEntry *)right;
    if (a->score != b->score) {
        return b->score - a->score;
    }
    if (a->id < b->id) {
        return -1;
    }
    if (a->id > b->id) {
        return 1;
    }
    return 0;
}

int rank_pieces(const Game *game, RankEntry *entries, int limit) {
    int count = 0;
    for (int index = 0; index < game->piece_count; ++index) {
        if (!game->pieces[index].placed) {
            continue;
        }
        entries[count] = contribution(game, &game->pieces[index]);
        count += 1;
    }
    qsort(entries, (size_t)count, sizeof(RankEntry), compare_rank);
    if (count > limit) {
        count = limit;
    }
    return count;
}

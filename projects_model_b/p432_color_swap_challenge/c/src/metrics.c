#include "common.h"

int64_t met_progress_bps(int64_t cleared, int64_t target) {
    int64_t value;
    if (target <= 0) {
        return 0;
    }
    value = (cleared * 10000) / target;
    return value > 10000 ? 10000 : value;
}

void met_print_init(const StartResult *result) {
    printf("INIT OK W=%" PRId64 " H=%" PRId64 " MOVES=%" PRId64 " TARGET=%" PRId64 "\n",
           result->width, result->height, result->moves, result->target);
}

void met_print_swap(const SwapResult *result) {
    printf("SWAP OK CHAIN=%" PRId64 " CLEARED=%" PRId64 " SCORE=%" PRId64 " MOVES=%" PRId64 "\n",
           result->chain, result->cleared, result->score, result->moves);
}

void met_print_undo(const UndoResult *result) {
    printf("UNDO OK MOVES=%" PRId64 " SCORE=%" PRId64 " CLEARED=%" PRId64 "\n",
           result->moves, result->score, result->cleared);
}

void met_print_filter(int color, const CellPos *positions, int count) {
    int index;
    printf("FILTER COLOR=%d COUNT=%d\n", color, count);
    for (index = 0; index < count; ++index) {
        printf("CELL x=%d y=%d c=%d\n", positions[index].x, positions[index].y,
               positions[index].color);
    }
}

void met_print_board(const Registry *registry) {
    int x;
    int y;
    printf("BOARD W=%d H=%d\n", registry->board.width, registry->board.height);
    for (y = 0; y < registry->board.height; ++y) {
        printf("ROW y=%d", y);
        for (x = 0; x < registry->board.width; ++x) {
            printf(" %d", dom_get(&registry->board, x, y));
        }
        printf("\n");
    }
    printf("STATUS ACTIVE=%d MOVES=%" PRId64 " SCORE=%" PRId64
           " CLEARED=%" PRId64 " TARGET=%" PRId64 "\n",
           registry->active ? 1 : 0, registry->moves_left, registry->score,
           registry->cleared, registry->target);
}

static void met_print_top(const Registry *registry) {
    ColorRank ranks[COLOR_COUNT];
    int count = srch_leaderboard(&registry->board, ranks, 3);
    int index;
    if (count == 0) {
        printf("-");
        return;
    }
    for (index = 0; index < count; ++index) {
        if (index > 0) {
            printf(",");
        }
        printf("%d:%" PRId64, ranks[index].color, ranks[index].count);
    }
}

void met_print_stats(const Registry *registry) {
    printf("STATS W=%d H=%d GAMES=%" PRId64 " ATTEMPTS=%" PRId64
           " VALID=%" PRId64 " INVALID=%" PRId64 " UNDOS=%" PRId64
           " SCORE=%" PRId64 " CLEARED=%" PRId64 " MOVES=%" PRId64
           " TARGET=%" PRId64 " MAX_CHAIN=%" PRId64 " PROGRESS_BPS=%" PRId64 " TOP=",
           registry->board.width, registry->board.height, registry->games,
           registry->attempts, registry->valid, registry->invalid, registry->undos,
           registry->score, registry->cleared, registry->moves_left, registry->target,
           registry->max_chain, met_progress_bps(registry->cleared, registry->target));
    met_print_top(registry);
    printf("\n");
}

#include "common.h"

void jrn_clear(Journal *journal) {
    journal->len = 0;
}

void jrn_record(Journal *journal, const GameState *game) {
    if (journal->len >= JOURNAL_CAP) {
        memmove(&journal->slots[0], &journal->slots[1],
                sizeof(GameState) * (size_t)(JOURNAL_CAP - 1));
        journal->len = JOURNAL_CAP - 1;
    }
    journal->slots[journal->len] = *game;
    journal->len += 1;
}

i64 jrn_available(const Journal *journal) {
    return (i64)journal->len;
}

const GameState *jrn_read_back(const Journal *journal, i64 steps) {
    if (steps <= 0 || steps > (i64)journal->len) {
        return NULL;
    }
    return &journal->slots[journal->len - (int)steps];
}

void jrn_discard(Journal *journal, i64 steps) {
    if (steps <= 0 || steps > (i64)journal->len) {
        return;
    }
    journal->len -= (int)steps;
}

void jrn_rollback(GameState *game, Journal *journal, i64 n, char *out, size_t cap) {
    const i64 avail = jrn_available(journal);
    const GameState *snap = NULL;
    if (n > avail) {
        snprintf(out, cap, "ERR ROLLBACK_RANGE n=%" PRId64 " available=%" PRId64, n, avail);
        return;
    }
    snap = jrn_read_back(journal, n);
    if (snap == NULL) {
        snprintf(out, cap, "ERR ROLLBACK_RANGE n=%" PRId64 " available=%" PRId64, n, avail);
        return;
    }
    *game = *snap;
    jrn_discard(journal, n);
    snprintf(out, cap, "OK ROLLBACK n=%" PRId64 " reverted=%" PRId64 " turns=%" PRId64,
             n, n, game->turns);
}

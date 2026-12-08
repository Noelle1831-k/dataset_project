#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

bool jrn_capture(Journal *journal, const Registry *reg, bool has_pref,
                 const Preferences *pref, Error *err) {
    if (journal->count >= JOURNAL_LIMIT) {
        free(journal->entries[0].games);
        for (size_t index = 1; index < journal->count; ++index)
            journal->entries[index - 1] = journal->entries[index];
        --journal->count;
    }
    size_t count = reg->count;
    Game *copy = NULL;
    if (count > 0) {
        copy = (Game *)malloc(count * sizeof(Game));
        if (copy == NULL) {
            err_set(err, "EMPTY", "memory");
            return false;
        }
        for (size_t index = 0; index < count; ++index) copy[index] = reg->games[index];
    }
    Snapshot *slot = &journal->entries[journal->count];
    slot->games = copy;
    slot->count = count;
    slot->has_pref = has_pref;
    memset(&slot->pref, 0, sizeof(slot->pref));
    if (has_pref && pref != NULL) slot->pref = *pref;
    ++journal->count;
    return true;
}

bool jrn_rollback(Journal *journal, int64_t steps, Registry *reg, bool *has_pref,
                  Preferences *pref, size_t *remaining, Error *err) {
    size_t count = journal->count;
    if (count == 0) {
        err_set(err, "EMPTY_HISTORY", "");
        return false;
    }
    if (steps < 1 || steps > (int64_t)count) {
        char detail[96];
        snprintf(detail, sizeof(detail), "steps=%" PRId64 " available=%zu", steps, count);
        err_set(err, "RANGE", detail);
        return false;
    }
    size_t index = count - (size_t)steps;
    Snapshot *target = &journal->entries[index];
    reg_restore(reg, target->games, target->count);
    *has_pref = target->has_pref;
    memset(pref, 0, sizeof(*pref));
    if (target->has_pref) *pref = target->pref;
    for (size_t slot = index; slot < count; ++slot) free(journal->entries[slot].games);
    journal->count = index;
    *remaining = index;
    return true;
}

void jrn_free(Journal *journal) {
    for (size_t index = 0; index < journal->count; ++index) free(journal->entries[index].games);
    journal->count = 0;
}

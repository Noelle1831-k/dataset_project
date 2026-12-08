#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
}

void jrn_record_register(Journal *journal, const char *player_id) {
    if (journal->count >= MAX_UNDO) {
        return;
    }
    UndoEntry *entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(*entry));
    entry->kind = UNDO_REGISTER;
    snprintf(entry->player_id, sizeof(entry->player_id), "%s", player_id);
    journal->count++;
}

void jrn_record_score(Journal *journal, const char *player_id,
                      const char *game_code, int64_t score, int64_t matches,
                      int64_t total, int64_t best, int64_t last) {
    if (journal->count >= MAX_UNDO) {
        return;
    }
    UndoEntry *entry = &journal->entries[journal->count];
    entry->kind = UNDO_RECORD;
    snprintf(entry->player_id, sizeof(entry->player_id), "%s", player_id);
    snprintf(entry->game_code, sizeof(entry->game_code), "%s", game_code);
    entry->score = score;
    entry->matches = matches;
    entry->total = total;
    entry->best = best;
    entry->last = last;
    journal->count++;
}

int jrn_remaining(const Journal *journal) {
    return journal->count;
}

bool jrn_replay_depth(const Journal *journal, int64_t requested) {
    return requested >= 1 && requested <= (int64_t)journal->count;
}

int jrn_rollback(Registry *reg, Journal *journal, int64_t steps) {
    if (steps < 1 || steps > (int64_t)journal->count) {
        return -1;
    }
    for (int64_t step = 0; step < steps; step++) {
        UndoEntry *entry = &journal->entries[journal->count - 1];
        journal->count--;
        if (entry->kind == UNDO_RECORD) {
            Player *player = reg_find(reg, entry->player_id);
            if (player == NULL) {
                return -1;
            }
            player->matches = entry->matches;
            player->total = entry->total;
            player->best = entry->best;
            player->last = entry->last;
            int64_t removed = 0;
            if (!reg_pop_score(reg, entry->game_code, &removed)) {
                return -1;
            }
        } else if (!reg_remove(reg, entry->player_id)) {
            return -1;
        }
    }
    return journal->count;
}

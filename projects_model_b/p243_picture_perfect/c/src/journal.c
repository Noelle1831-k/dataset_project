#include "common.h"

void jrn_reset(Journal *journal) {
    journal->length = 0;
}

void jrn_record(Journal *journal, const Piece *piece) {
    JournalEntry entry;
    entry.id = piece->id;
    entry.rot = piece->rot;
    entry.placed = piece->placed;
    entry.fit = piece->fit;
    if (journal->length == 256) {
        memmove(&journal->entries[0], &journal->entries[1], sizeof(JournalEntry) * 255);
        journal->entries[255] = entry;
        return;
    }
    journal->entries[journal->length] = entry;
    journal->length += 1;
}

int jrn_size(const Journal *journal) {
    return journal->length;
}

int jrn_undo(Journal *journal, Registry *reg, int64_t count) {
    int applied = 0;
    while ((int64_t)applied < count && journal->length > 0) {
        journal->length -= 1;
        JournalEntry entry = journal->entries[journal->length];
        Piece *piece = reg_get(reg, entry.id);
        if (piece == NULL) {
            continue;
        }
        piece->rot = entry.rot;
        piece->placed = entry.placed;
        piece->fit = entry.fit;
        applied += 1;
    }
    reg_recount(reg);
    return applied;
}

#include "common.h"

void jrn_clear(Journal *journal) { journal->count = 0; }

void jrn_record(Journal *journal, int64_t tick, const Registry *registry) {
    if (journal->count >= MAX_FRAMES) {
        memmove(&journal->frames[0], &journal->frames[1], sizeof(Snapshot) * (size_t)(MAX_FRAMES - 1));
        journal->count -= 1;
    }
    Snapshot *frame = &journal->frames[journal->count++];
    frame->tick = tick;
    frame->count = registry->count;
    for (int i = 0; i < registry->count; ++i) frame->units[i] = registry->items[i];
}

bool jrn_empty(const Journal *journal) {
    return journal->count == 0;
}

bool jrn_undo(Journal *journal, Snapshot *out) {
    if (journal->count <= 0) return false;
    *out = journal->frames[--journal->count];
    return true;
}

int jrn_depth(const Journal *journal) { return journal->count; }

#include "common.h"

void jrn_push(Journal *journal, const char *label, const Registry *registry) {
    if (journal->count >= JOURNAL_LIMIT) {
        for (int i = 1; i < journal->count; ++i) {
            journal->frames[i - 1] = journal->frames[i];
        }
        journal->count -= 1;
    }
    JournalFrame *frame = &journal->frames[journal->count];
    snprintf(frame->label, NAME_LEN, "%s", label);
    reg_clone(registry, frame->ninjas, &frame->ninja_count, frame->duels, &frame->duel_count);
    journal->count += 1;
}

const char *jrn_rollback(Registry *registry, Journal *journal, int64_t count, int64_t *depth) {
    if (count <= 0) {
        return "ARG";
    }
    if (count > journal->count) {
        return "LIMIT";
    }
    int index = journal->count - (int)count;
    JournalFrame *frame = &journal->frames[index];
    reg_restore(registry, frame->ninjas, frame->ninja_count, frame->duels, frame->duel_count);
    journal->count = index;
    *depth = journal->count;
    return NULL;
}

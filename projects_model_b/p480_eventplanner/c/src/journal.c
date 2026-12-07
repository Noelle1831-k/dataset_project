#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

void jrn_record(Journal *journal, const Frame *frame) {
    if (journal->depth == MAX_FRAMES) {
        for (int i = 1; i < MAX_FRAMES; i++) journal->frames[i - 1] = journal->frames[i];
        journal->depth--;
    }
    journal->frames[journal->depth++] = *frame;
    journal->total_records++;
}

const char *jrn_rollback(Journal *journal, Registry *reg, int count) {
    if (journal->depth == 0) return "ERR EMPTY";
    if (count <= 0 || count > journal->depth) return "ERR RANGE";
    Frame frame = journal->frames[0];
    for (int i = 0; i < count; i++) frame = journal->frames[--journal->depth];
    reg_restore(reg, &frame);
    reg->counters.rollbacks++;
    return NULL;
}

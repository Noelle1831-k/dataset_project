#include "common.h"

void jrn_init(Journal *journal)
{
    memset(journal, 0, sizeof(*journal));
}

void jrn_record(Journal *journal, const char *kind, const char *sid,
                const DomEntry *prior, int64_t seq)
{
    if (journal->count >= MAX_HISTORY) {
        memmove(&journal->frames[0], &journal->frames[1],
                sizeof(JournalFrame) * (size_t)(MAX_HISTORY - 1));
        journal->count = MAX_HISTORY - 1;
    }
    JournalFrame *frame = &journal->frames[journal->count];
    memset(frame, 0, sizeof(*frame));
    strcpy(frame->kind, kind);
    strcpy(frame->sid, sid);
    frame->seq = seq;
    if (prior != NULL) {
        frame->prior = *prior;
        frame->has_prior = true;
    }
    journal->count += 1;
}

int jrn_size(const Journal *journal)
{
    return journal->count;
}

const char *jrn_peek(const Journal *journal)
{
    if (journal->count == 0) {
        return "none";
    }
    return journal->frames[journal->count - 1].kind;
}

int64_t jrn_rollback(Journal *journal, Registry *reg, int64_t count)
{
    int64_t applied = 0;
    while (applied < count && journal->count > 0) {
        JournalFrame frame = journal->frames[journal->count - 1];
        journal->count -= 1;
        if (strcmp(frame.kind, "ADD") == 0) {
            reg_remove(reg, frame.sid);
        } else if (strcmp(frame.kind, "UPDATE") == 0 && frame.has_prior) {
            DomEntry entry = dom_restore(&frame.prior);
            reg_replace(reg, &entry, frame.seq);
        } else if (strcmp(frame.kind, "REMOVE") == 0 && frame.has_prior) {
            DomEntry entry = dom_restore(&frame.prior);
            reg_add(reg, &entry, frame.seq);
        }
        applied += 1;
    }
    journal->replayed += applied;
    reg->c_rollback = journal->replayed;
    return applied;
}

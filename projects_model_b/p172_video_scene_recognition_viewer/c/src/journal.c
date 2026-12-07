#include "common.h"

static bool jrn_reserve(JournalLog *journal) {
    if (journal->count < journal->capacity) {
        return true;
    }
    size_t next = journal->capacity == 0 ? 8 : journal->capacity * 2;
    JournalFrame *grown = (JournalFrame *)realloc(journal->frames, next * sizeof(JournalFrame));
    if (grown == NULL) {
        return false;
    }
    journal->frames = grown;
    journal->capacity = next;
    return true;
}

void jrn_init(JournalLog *journal) {
    journal->frames = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_free(JournalLog *journal) {
    for (size_t index = 0; index < journal->count; index++) {
        reg_state_free(&journal->frames[index].state);
    }
    free(journal->frames);
    journal->frames = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_record(JournalLog *journal, const char *action, const Registry *registry) {
    if (!jrn_reserve(journal)) {
        return;
    }
    JournalFrame *frame = &journal->frames[journal->count];
    snprintf(frame->action, sizeof(frame->action), "%s", action);
    if (!reg_snapshot(registry, &frame->state)) {
        return;
    }
    journal->count++;
}

size_t jrn_depth(const JournalLog *journal) {
    return journal->count;
}

int jrn_rewind(JournalLog *journal, Registry *registry, int64_t steps) {
    int applied = 0;
    while ((int64_t)applied < steps && journal->count > 0) {
        journal->count--;
        JournalFrame *frame = &journal->frames[journal->count];
        reg_restore(registry, &frame->state);
        reg_state_free(&frame->state);
        applied++;
    }
    return applied;
}

const char *jrn_last_action(const JournalLog *journal) {
    if (journal->count == 0) {
        return "NONE";
    }
    return journal->frames[journal->count - 1].action;
}

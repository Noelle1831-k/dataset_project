#include "app.h"

void journalInit(Journal *j) {
    j->frames = NULL;
    j->count = 0;
    j->cap = 0;
}

void journalFree(Journal *j) {
    int i;
    for (i = 0; i < j->count; i += 1) {
        snapshotFree(&j->frames[i].snap);
    }
    free(j->frames);
    j->frames = NULL;
    j->count = 0;
    j->cap = 0;
}

void recordFrame(Journal *j, const Mission *m, const char *verb) {
    Frame *frame;
    if (j->count >= j->cap) {
        int next = j->cap > 0 ? j->cap * 2 : 8;
        Frame *grown = (Frame *)realloc(j->frames, (size_t)next * sizeof(Frame));
        if (grown == NULL) {
            return;
        }
        j->frames = grown;
        j->cap = next;
    }
    frame = &j->frames[j->count];
    snprintf(frame->verb, sizeof(frame->verb), "%s", verb);
    snapshotTake(m, &frame->snap);
    j->count += 1;
    if (j->count > MAX_HISTORY) {
        snapshotFree(&j->frames[0].snap);
        memmove(&j->frames[0], &j->frames[1], (size_t)(j->count - 1) * sizeof(Frame));
        j->count -= 1;
    }
}

void discardFrame(Journal *j) {
    if (j->count <= 0) {
        return;
    }
    j->count -= 1;
    snapshotFree(&j->frames[j->count].snap);
}

int rollback(Journal *j, Mission *m, char *verbOut) {
    Frame *frame;
    if (j->count <= 0) {
        return 0;
    }
    j->count -= 1;
    frame = &j->frames[j->count];
    snprintf(verbOut, MAX_VERB_LEN, "%s", frame->verb);
    snapshotApply(m, &frame->snap);
    snapshotFree(&frame->snap);
    return 1;
}

#include "common.h"

void jrn_init(JrLog *log) {
    memset(log, 0, sizeof(*log));
}

void jrn_record(JrLog *log, const char *kind, const char *team,
                const DomMatch *match, int64_t weight) {
    JrEntry *entry;
    if (log->entryCount >= JR_CAPACITY) {
        return;
    }
    entry = &log->entries[log->entryCount];
    log->seq++;
    memset(entry, 0, sizeof(*entry));
    entry->seq = log->seq;
    if (kind != NULL) {
        strncpy(entry->kind, kind, MODE_CAP - 1);
    }
    if (team != NULL) {
        strncpy(entry->team, team, NAME_CAP - 1);
    }
    if (match != NULL) {
        strncpy(entry->mode, match->mode, MODE_CAP - 1);
        entry->tick = match->tick;
    }
    entry->weight = weight;
    log->entryCount++;
}

bool jrn_push(JrLog *log, const JrSnapshot *snap, const char *kind) {
    (void)kind;
    if (log->frameCount >= JR_CAPACITY) {
        return false;
    }
    log->frames[log->frameCount] = *snap;
    log->frameCount++;
    return true;
}

bool jrn_pop(JrLog *log, JrSnapshot *out) {
    if (log->frameCount == 0) {
        return false;
    }
    *out = log->frames[log->frameCount - 1];
    log->frameCount--;
    return true;
}

int jrn_size(const JrLog *log) {
    return log->entryCount;
}

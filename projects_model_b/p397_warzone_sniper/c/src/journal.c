#include "common.h"

static void jrn_fail(char *err, size_t cap, const char *code) {
    snprintf(err, cap, "%s", code);
}

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

void jrn_record(Journal *journal, const char *label, const Mission *mission,
                const Registry *registry) {
    if (journal->count >= MAX_SNAPSHOTS) {
        journal->head = (journal->head + 1) % MAX_SNAPSHOTS;
        --journal->count;
    }
    const int index = (journal->head + journal->count) % MAX_SNAPSHOTS;
    Snapshot *snapshot = &journal->snaps[index];
    memset(snapshot, 0, sizeof(*snapshot));
    snprintf(snapshot->label, sizeof(snapshot->label), "%s", label);
    snapshot->mission = *mission;
    snapshot->registry = *registry;
    ++journal->count;
}

StatusCode jrn_undo(Journal *journal, Mission *mission, Registry *registry,
                    char *label, size_t label_cap, char *err, size_t err_cap) {
    if (journal->count == 0) {
        jrn_fail(err, err_cap, "EMPTY_HISTORY");
        return ST_EMPTY;
    }
    const int index = (journal->head + journal->count - 1) % MAX_SNAPSHOTS;
    const Snapshot *snapshot = &journal->snaps[index];
    snprintf(label, label_cap, "%s", snapshot->label);
    *mission = snapshot->mission;
    *registry = snapshot->registry;
    --journal->count;
    return ST_OK;
}

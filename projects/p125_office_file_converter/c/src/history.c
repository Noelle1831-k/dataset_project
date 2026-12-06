#include "app.h"

History *history_create(void) {
    History *history = (History *)calloc(1, sizeof(History));
    return history;
}

void history_destroy(History *history) {
    free(history);
}

int history_push(History *history, const char *cmd, const char *jid, int has_snap,
                 const Job *snap) {
    Record *record = NULL;
    if (history->depth >= MAX_HISTORY) {
        return -1;
    }
    record = &history->records[history->depth];
    memset(record, 0, sizeof(Record));
    snprintf(record->cmd, sizeof(record->cmd), "%s", cmd);
    snprintf(record->id, sizeof(record->id), "%s", jid);
    record->has_snap = has_snap;
    if (has_snap && snap != NULL) {
        record->snap = *snap;
    }
    history->depth += 1;
    return 0;
}

int undo(Store *store, History *history, const char **err) {
    Record record;
    if (history->depth <= 0) {
        *err = "EMPTY";
        return -1;
    }
    history->depth -= 1;
    record = history->records[history->depth];
    store_restore(store, record.id, record.has_snap, &record.snap);
    printf("OK UNDO %s %s\n", record.cmd, record.id);
    return 0;
}

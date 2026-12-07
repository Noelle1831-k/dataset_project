#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

void history_record(History *history, const char *kind, const char *ds_id,
                    int existed, const Dataset *dataset) {
    if (history->count >= MAX_HISTORY) {
        memmove(&history->records[0], &history->records[1],
                sizeof(UndoRecord) * (size_t)(MAX_HISTORY - 1));
        history->count = MAX_HISTORY - 1;
    }
    UndoRecord *record = &history->records[history->count];
    strcpy(record->kind, kind);
    strcpy(record->ds_id, ds_id);
    record->existed = existed;
    record->total = 0;
    if (dataset != NULL) {
        record->total = dataset->total;
        for (int index = 0; index < dataset->total; index += 1) {
            strcpy(record->tokens[index], dataset->tokens[index]);
        }
    }
    history->count += 1;
}

int history_size(const History *history) {
    return history->count;
}

void cmd_undo(Store *store, History *history) {
    if (history->count == 0) {
        printf("ERR NOTHING\n");
        return;
    }
    UndoRecord *record = &history->records[history->count - 1];
    history->count -= 1;
    if (!replace_from_history(store, record->ds_id, record->existed,
                              record->tokens, record->total)) {
        printf("ERR CAP\n");
        return;
    }
    printf("UNDO %s\n", record->kind);
}

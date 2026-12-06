#include "app.h"

void history_init(History *hist) {
    hist->items = NULL;
    hist->count = 0;
    hist->capacity = 0;
}

void history_free(History *hist) {
    free(hist->items);
    hist->items = NULL;
    hist->count = 0;
    hist->capacity = 0;
}

void history_push(History *hist, const UndoRecord *record) {
    if (hist->count >= hist->capacity) {
        int capacity = hist->capacity == 0 ? 8 : hist->capacity * 2;
        UndoRecord *grown = (UndoRecord *)realloc(hist->items, (size_t)capacity * sizeof(UndoRecord));
        if (grown == NULL) {
            return;
        }
        hist->items = grown;
        hist->capacity = capacity;
    }
    hist->items[hist->count] = *record;
    hist->count += 1;
    if (hist->count > MAX_UNDO) {
        int i = 0;
        for (i = 0; i + 1 < hist->count; i++) {
            hist->items[i] = hist->items[i + 1];
        }
        hist->count -= 1;
    }
}

int history_pop(History *hist, UndoRecord *out) {
    if (hist->count == 0) {
        return 0;
    }
    *out = hist->items[hist->count - 1];
    hist->count -= 1;
    return 1;
}

static int apply_inverse(Store *store, const UndoRecord *record) {
    Track *track = NULL;
    if (strcmp(record->op, "ADD") == 0) {
        Track dropped;
        store_remove(store, record->id, &dropped);
        return 1;
    }
    if (strcmp(record->op, "SET") == 0) {
        track = store_get(store, record->id);
        if (track == NULL) {
            return 0;
        }
        if (strcmp(record->field, "instrument") == 0) {
            snprintf(track->instrument, sizeof(track->instrument), "%s", record->prev_text);
        } else {
            set_field_int(track, record->field, record->prev);
        }
        return 1;
    }
    if (strcmp(record->op, "DEL") == 0) {
        return store_add(store, &record->track);
    }
    return 0;
}

void cmd_undo(Store *store, History *hist, char *tokens[], int n) {
    UndoRecord record;
    (void)tokens;
    if (n != 1) {
        printf("ERR %s\n", ERR_SYNTAX);
        return;
    }
    if (!history_pop(hist, &record)) {
        printf("ERR %s\n", ERR_EMPTY);
        return;
    }
    apply_inverse(store, &record);
    printf("OK UNDO\n");
}

#include "app.h"

static char last_action[CMD_CAP];

static void copy_field(char *dst, size_t cap, const char *src) {
    size_t len = strlen(src);
    if (len >= cap) {
        len = cap - 1;
    }
    memcpy(dst, src, len);
    dst[len] = '\0';
}

static Record *history_new(History *history, const char *action) {
    if (history->count >= history->capacity) {
        int cap = history->capacity == 0 ? 8 : history->capacity * 2;
        Record **next = (Record **)realloc(history->records,
                                           sizeof(Record *) * (size_t)cap);
        if (next == NULL) {
            return NULL;
        }
        history->records = next;
        history->capacity = cap;
    }
    Record *rec = (Record *)calloc(1, sizeof(Record));
    if (rec == NULL) {
        return NULL;
    }
    copy_field(rec->action, CMD_CAP, action);
    rec->touched = NULL;
    rec->touched_count = 0;
    rec->risk = 0;
    rec->obs = 0;
    rec->id[0] = '\0';
    rec->status[0] = '\0';
    history->records[history->count] = rec;
    history->count += 1;
    return rec;
}

void history_init(History *history) {
    history->records = NULL;
    history->count = 0;
    history->capacity = 0;
}

void history_push_add(History *history, const char *id) {
    Record *rec = history_new(history, "ADD");
    if (rec != NULL) {
        copy_field(rec->id, ID_CAP, id);
    }
}

void history_push_item(History *history, const char *action, const Item *item) {
    Record *rec = history_new(history, action);
    if (rec != NULL) {
        copy_field(rec->id, ID_CAP, item->id);
        copy_field(rec->status, STATUS_CAP, item->status);
        rec->risk = item->risk;
        rec->obs = item->obs;
    }
}

void history_push_purge(History *history, Item **rows, int count) {
    Record *rec = history_new(history, "PURGE");
    if (rec == NULL || count <= 0) {
        return;
    }
    rec->touched = (PurgeEntry *)malloc(sizeof(PurgeEntry) * (size_t)count);
    if (rec->touched == NULL) {
        return;
    }
    rec->touched_count = count;
    for (int i = 0; i < count; i += 1) {
        copy_field(rec->touched[i].id, ID_CAP, rows[i]->id);
        copy_field(rec->touched[i].status, STATUS_CAP, rows[i]->status);
    }
}

const char *history_undo(Store *store, History *history) {
    if (history->count == 0) {
        return NULL;
    }
    Record *rec = history->records[history->count - 1];
    history->count -= 1;
    copy_field(last_action, CMD_CAP, rec->action);
    if (strcmp(rec->action, "ADD") == 0) {
        store_erase(store, rec->id);
    } else if (strcmp(rec->action, "OBSERVE") == 0) {
        Item *item = store_find(store, rec->id);
        if (item != NULL) {
            item->risk = rec->risk;
            item->obs = rec->obs;
            copy_field(item->status, STATUS_CAP, rec->status);
        }
    } else if (strcmp(rec->action, "QUARANTINE") == 0) {
        Item *item = store_find(store, rec->id);
        if (item != NULL) {
            copy_field(item->status, STATUS_CAP, rec->status);
        }
    } else if (strcmp(rec->action, "PURGE") == 0) {
        for (int i = 0; i < rec->touched_count; i += 1) {
            Item *item = store_find(store, rec->touched[i].id);
            if (item != NULL) {
                copy_field(item->status, STATUS_CAP, rec->touched[i].status);
            }
        }
    }
    free(rec->touched);
    free(rec);
    return last_action;
}

void history_free(History *history) {
    for (int i = 0; i < history->count; i += 1) {
        free(history->records[i]->touched);
        free(history->records[i]);
    }
    free(history->records);
    history->records = NULL;
    history->count = 0;
    history->capacity = 0;
}

#include "app.h"

void do_create(Store *store, Tokens *tokens) {
    if (tokens->count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *name = tokens->words[1];
    if (!is_ident(name)) {
        printf("ERR BAD_ARG\n");
        return;
    }
    if (store_find(store, name) != NULL) {
        printf("ERR EXISTS\n");
        return;
    }
    if (store->count >= MAX_DATASETS) {
        printf("ERR TOO_MANY\n");
        return;
    }
    store_create(store, name);
    printf("OK CREATED %s\n", name);
}

void do_add(Store *store, Tokens *tokens, History *history) {
    if (tokens->count != 5) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *name = tokens->words[1];
    if (!is_ident(name) || !is_ident(tokens->words[2]) ||
        !is_ident(tokens->words[3])) {
        printf("ERR BAD_ARG\n");
        return;
    }
    int value = 0;
    if (!parse_integer(tokens->words[4], &value)) {
        printf("ERR BAD_ARG\n");
        return;
    }
    Dataset *dataset = store_find(store, name);
    if (dataset == NULL) {
        printf("ERR NO_DS\n");
        return;
    }
    if (dataset->size >= MAX_ROWS || history->size >= MAX_HISTORY) {
        printf("ERR FULL\n");
        return;
    }
    int rid = store_allocate(dataset);
    Record *record = &dataset->rows[dataset->size];
    record->rid = rid;
    copy_str(record->name, tokens->words[2], sizeof(record->name));
    copy_str(record->group, tokens->words[3], sizeof(record->group));
    record->value = value;
    dataset->size += 1;
    Entry entry;
    memset(&entry, 0, sizeof(entry));
    copy_str(entry.kind, "add", sizeof(entry.kind));
    copy_str(entry.ds, name, sizeof(entry.ds));
    entry.rid = rid;
    entry.prev_next_id = rid;
    history_push(history, &entry);
    printf("OK ADDED %d\n", rid);
}

void do_update(Store *store, Tokens *tokens, History *history) {
    if (tokens->count != 5) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *name = tokens->words[1];
    if (!is_ident(name)) {
        printf("ERR BAD_ARG\n");
        return;
    }
    Dataset *dataset = store_find(store, name);
    if (dataset == NULL) {
        printf("ERR NO_DS\n");
        return;
    }
    int rid = 0;
    if (!parse_uint(tokens->words[2], &rid) || rid == 0) {
        printf("ERR BAD_ARG\n");
        return;
    }
    int index = store_row_index(dataset, rid);
    if (index < 0) {
        printf("ERR NO_ID\n");
        return;
    }
    const char *field = tokens->words[3];
    if (strcmp(field, "name") != 0 && strcmp(field, "group") != 0 &&
        strcmp(field, "value") != 0) {
        printf("ERR BAD_FIELD\n");
        return;
    }
    int new_int = 0;
    const char *new_text = tokens->words[4];
    if (strcmp(field, "value") == 0) {
        if (!parse_integer(new_text, &new_int)) {
            printf("ERR BAD_ARG\n");
            return;
        }
    } else if (!is_ident(new_text)) {
        printf("ERR BAD_ARG\n");
        return;
    }
    Record *record = &dataset->rows[index];
    Entry entry;
    memset(&entry, 0, sizeof(entry));
    copy_str(entry.kind, "update", sizeof(entry.kind));
    copy_str(entry.ds, name, sizeof(entry.ds));
    entry.rid = rid;
    copy_str(entry.field, field, sizeof(entry.field));
    if (strcmp(field, "name") == 0) {
        copy_str(entry.old_str, record->name, sizeof(entry.old_str));
        copy_str(record->name, new_text, sizeof(record->name));
    } else if (strcmp(field, "group") == 0) {
        copy_str(entry.old_str, record->group, sizeof(entry.old_str));
        copy_str(record->group, new_text, sizeof(record->group));
    } else {
        entry.old_int = record->value;
        record->value = new_int;
    }
    history_push(history, &entry);
    printf("OK UPDATED %d %s\n", rid, field);
}

void do_delete(Store *store, Tokens *tokens, History *history) {
    if (tokens->count != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *name = tokens->words[1];
    if (!is_ident(name)) {
        printf("ERR BAD_ARG\n");
        return;
    }
    Dataset *dataset = store_find(store, name);
    if (dataset == NULL) {
        printf("ERR NO_DS\n");
        return;
    }
    int rid = 0;
    if (!parse_uint(tokens->words[2], &rid) || rid == 0) {
        printf("ERR BAD_ARG\n");
        return;
    }
    int index = store_row_index(dataset, rid);
    if (index < 0) {
        printf("ERR NO_ID\n");
        return;
    }
    Record record;
    if (!store_remove_at(dataset, index, &record)) {
        printf("ERR NO_ID\n");
        return;
    }
    Entry entry;
    memset(&entry, 0, sizeof(entry));
    copy_str(entry.kind, "del", sizeof(entry.kind));
    copy_str(entry.ds, name, sizeof(entry.ds));
    entry.rid = rid;
    entry.pos = index;
    entry.record = record;
    history_push(history, &entry);
    printf("OK DELETED %d\n", rid);
}

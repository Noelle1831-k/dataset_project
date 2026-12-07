#include "app.h"

void cmd_add(Store *store, History *history, const Tokens *tokens)
{
    if (tokens->count != 6) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *rid = tokens->tokens[1];
    const char *name = tokens->tokens[2];
    if (!valid_id(rid) || !valid_name(name)) {
        printf("ERR ARG\n");
        return;
    }
    int64_t n = 0;
    int64_t ops = 0;
    int64_t space = 0;
    if (!parse_int(tokens->tokens[3], &n) ||
        !parse_int(tokens->tokens[4], &ops) ||
        !parse_int(tokens->tokens[5], &space)) {
        printf("ERR ARG\n");
        return;
    }
    if (!in_metric_bounds("n", n) || !in_metric_bounds("ops", ops) ||
        !in_metric_bounds("space", space)) {
        printf("ERR ARG\n");
        return;
    }
    Record record;
    memset(&record, 0, sizeof(record));
    strcpy(record.rid, rid);
    strcpy(record.name, name);
    record.n = n;
    record.ops = ops;
    record.space = space;
    if (!store_insert(store, &record)) {
        printf("ERR DUP\n");
        return;
    }
    Entry entry = make_add_entry(rid);
    history_push(history, &entry);
    printf("OK ADD %s %lld %s\n", rid, (long long)score_of(&record), band_of(&record));
}

void cmd_update(Store *store, History *history, const Tokens *tokens)
{
    if (tokens->count != 4) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *rid = tokens->tokens[1];
    if (!valid_id(rid)) {
        printf("ERR ARG\n");
        return;
    }
    const char *field = field_of(tokens->tokens[2]);
    if (field == NULL) {
        printf("ERR ARG\n");
        return;
    }
    int64_t value = 0;
    if (!parse_int(tokens->tokens[3], &value) || !in_metric_bounds(field, value)) {
        printf("ERR ARG\n");
        return;
    }
    Record *record = store_find(store, rid);
    if (record == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    int64_t old_value = 0;
    if (strcmp(field, "n") == 0) {
        old_value = record->n;
    } else if (strcmp(field, "ops") == 0) {
        old_value = record->ops;
    } else {
        old_value = record->space;
    }
    if (old_value != value) {
        if (strcmp(field, "n") == 0) {
            record->n = value;
        } else if (strcmp(field, "ops") == 0) {
            record->ops = value;
        } else {
            record->space = value;
        }
        Entry entry = make_update_entry(rid, field, old_value);
        history_push(history, &entry);
    }
    printf("OK UPDATE %s %s %lld %lld\n", rid, field, (long long)value,
           (long long)score_of(record));
}

void cmd_del(Store *store, History *history, const Tokens *tokens)
{
    if (tokens->count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *rid = tokens->tokens[1];
    if (!valid_id(rid)) {
        printf("ERR ARG\n");
        return;
    }
    int index = store_find_index(store, rid);
    if (index < 0) {
        printf("ERR NOTFOUND\n");
        return;
    }
    Record record;
    memset(&record, 0, sizeof(record));
    if (!store_remove_at(store, index, &record)) {
        printf("ERR NOTFOUND\n");
        return;
    }
    Entry entry = make_delete_entry(&record);
    history_push(history, &entry);
    printf("OK DEL %s %d\n", rid, store_count(store));
}

void cmd_undo(Store *store, History *history, const Tokens *tokens)
{
    if (tokens->count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    Entry entry;
    memset(&entry, 0, sizeof(entry));
    if (!history_pop(history, &entry)) {
        printf("ERR STATE\n");
        return;
    }
    if (entry.kind == KIND_ADD) {
        int index = store_find_index(store, entry.rid);
        if (index >= 0) {
            Record removed;
            store_remove_at(store, index, &removed);
        }
    } else if (entry.kind == KIND_UPDATE) {
        Record *record = store_find(store, entry.rid);
        if (record != NULL) {
            if (strcmp(entry.field, "n") == 0) {
                record->n = entry.old_value;
            } else if (strcmp(entry.field, "ops") == 0) {
                record->ops = entry.old_value;
            } else {
                record->space = entry.old_value;
            }
        }
    } else if (entry.has_record) {
        store_restore(store, &entry.record);
    }
    printf("OK UNDO %s %s %d\n", entry.kind == KIND_ADD ? "add" :
           (entry.kind == KIND_UPDATE ? "update" : "del"),
           entry.rid, store_count(store));
}

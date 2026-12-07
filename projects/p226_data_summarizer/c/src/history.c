#include "app.h"

bool history_push(History *history, const Entry *entry) {
    if (history->size >= MAX_HISTORY) {
        int cursor = 0;
        while (cursor + 1 < history->size) {
            history->items[cursor] = history->items[cursor + 1];
            cursor += 1;
        }
        history->size -= 1;
    }
    history->items[history->size] = *entry;
    history->size += 1;
    return true;
}

bool history_pop(History *history, Entry *out) {
    if (history->size <= 0) {
        return false;
    }
    history->size -= 1;
    *out = history->items[history->size];
    return true;
}

UndoResult undo_once(Store *store, History *history) {
    UndoResult result;
    memset(&result, 0, sizeof(result));
    Entry entry;
    if (!history_pop(history, &entry)) {
        return result;
    }
    Dataset *dataset = store_find(store, entry.ds);
    if (dataset == NULL) {
        result.present = true;
        copy_str(result.field, "missing", sizeof(result.field));
        return result;
    }
    result.present = true;
    result.rid = entry.rid;
    if (strcmp(entry.kind, "add") == 0) {
        int index = store_row_index(dataset, entry.rid);
        Record removed;
        if (index >= 0) {
            store_remove_at(dataset, index, &removed);
        }
        dataset->next_id = entry.prev_next_id;
        copy_str(result.field, "add", sizeof(result.field));
        return result;
    }
    if (strcmp(entry.kind, "del") == 0) {
        store_insert_at(dataset, &entry.record, entry.pos);
        copy_str(result.field, "del", sizeof(result.field));
        return result;
    }
    int index = store_row_index(dataset, entry.rid);
    if (index >= 0) {
        Record *record = &dataset->rows[index];
        if (strcmp(entry.field, "name") == 0) {
            copy_str(record->name, entry.old_str, sizeof(record->name));
        } else if (strcmp(entry.field, "group") == 0) {
            copy_str(record->group, entry.old_str, sizeof(record->group));
        } else {
            record->value = entry.old_int;
        }
    }
    copy_str(result.field, entry.field, sizeof(result.field));
    return result;
}

void do_undo(Store *store, Tokens *tokens, History *history) {
    if (tokens->count != 1 && tokens->count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    int count = 1;
    if (tokens->count == 2) {
        if (!parse_uint(tokens->words[1], &count) || count == 0) {
            printf("ERR BAD_ARG\n");
            return;
        }
    }
    if (history->size == 0) {
        printf("ERR NO_HISTORY\n");
        return;
    }
    int planned = history->size < count ? history->size : count;
    printf("OK UNDO %d\n", planned);
    int done = 0;
    while (done < count) {
        UndoResult result = undo_once(store, history);
        if (!result.present) {
            break;
        }
        if (strcmp(result.field, "missing") == 0) {
            continue;
        }
        printf("UNDO %d %s\n", result.rid, result.field);
        done += 1;
    }
}

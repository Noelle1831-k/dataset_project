#include "app.h"

void history_init(History *hist) {
    hist->count = 0;
    hist->limit = HISTORY_LIMIT;
}

void history_push(History *hist, int kind, const char *id, const Book *old, int has_old) {
    Entry *slot;
    if (hist->count >= hist->limit) {
        memmove(&hist->entries[0], &hist->entries[1],
                sizeof(Entry) * (size_t)(hist->count - 1));
        hist->count -= 1;
    }
    slot = &hist->entries[hist->count];
    memset(slot, 0, sizeof(Entry));
    slot->kind = kind;
    safe_copy(slot->id, sizeof(slot->id), id);
    slot->has_old = has_old;
    if (has_old && old != NULL) {
        slot->old = *old;
    }
    hist->count += 1;
}

void history_record_add(History *hist, const Book *book) {
    history_push(hist, 0, book->id, book, 0);
}

void history_record_update(History *hist, const char *id, const Book *old_book) {
    history_push(hist, 1, id, old_book, 1);
}

void history_record_delete(History *hist, const Book *book) {
    history_push(hist, 2, book->id, book, 1);
}

int history_pop(History *hist, Entry *out) {
    if (hist->count <= 0) {
        return 0;
    }
    hist->count -= 1;
    *out = hist->entries[hist->count];
    return 1;
}

MutationResult perform_undo(Store *lib, History *hist) {
    MutationResult result;
    Entry entry;
    Book *book;
    result.ok = 0;
    result.message[0] = '\0';
    if (!history_pop(hist, &entry)) {
        safe_copy(result.message, sizeof(result.message), ERR_EMPTY_HISTORY);
        return result;
    }
    if (entry.kind == 0) {
        store_drop(lib, entry.id);
    } else if (entry.kind == 1) {
        book = store_get(lib, entry.id);
        if (book == NULL) {
            if (!store_insert(lib, &entry.old)) {
                safe_copy(result.message, sizeof(result.message), ERR_LIMIT);
                return result;
            }
        } else {
            *book = entry.old;
        }
    } else if (entry.kind == 2) {
        if (store_has(lib, entry.id)) {
            store_drop(lib, entry.id);
        }
        if (store_full(lib)) {
            safe_copy(result.message, sizeof(result.message), ERR_LIMIT);
            return result;
        }
        store_reinsert(lib, &entry.old);
    }
    result.ok = 1;
    {
        const char *name = "ADD";
        if (entry.kind == 1) {
            name = "UPDATE";
        } else if (entry.kind == 2) {
            name = "DEL";
        }
        snprintf(result.message, sizeof(result.message), "OK UNDO %s|%s", name, entry.id);
    }
    return result;
}

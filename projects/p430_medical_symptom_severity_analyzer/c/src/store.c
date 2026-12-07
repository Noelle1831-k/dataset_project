#include "app.h"

static int compare_day_id(const void *left, const void *right) {
    const Record *a = (const Record *)left;
    const Record *b = (const Record *)right;
    if (a->day != b->day) {
        return a->day < b->day ? -1 : 1;
    }
    if (a->id != b->id) {
        return a->id < b->id ? -1 : 1;
    }
    return 0;
}

void store_init(Store *store) {
    store->size = 0;
    store->next_id = 1;
}

Record *store_find_id(Store *store, int record_id) {
    for (int index = 0; index < store->size; index += 1) {
        if (store->records[index].id == record_id) {
            return &store->records[index];
        }
    }
    return NULL;
}

Record *store_find_pair(Store *store, const char *sym, int day) {
    for (int index = 0; index < store->size; index += 1) {
        Record *rec = &store->records[index];
        if (rec->day == day && strcmp(rec->sym, sym) == 0) {
            return rec;
        }
    }
    return NULL;
}

bool store_add(Store *store, const char *sym, int day, int severity,
               int duration, Record *out) {
    if (store->size >= MAX_RECORDS) {
        return false;
    }
    Record *rec = &store->records[store->size];
    rec->id = store->next_id;
    snprintf(rec->sym, SYM_SIZE, "%s", sym);
    rec->day = day;
    rec->severity = severity;
    rec->duration = duration;
    store->next_id += 1;
    store->size += 1;
    *out = *rec;
    return true;
}

bool store_remove_id(Store *store, int record_id) {
    for (int index = 0; index < store->size; index += 1) {
        if (store->records[index].id == record_id) {
            for (int pos = index; pos + 1 < store->size; pos += 1) {
                store->records[pos] = store->records[pos + 1];
            }
            store->size -= 1;
            return true;
        }
    }
    return false;
}

bool store_replace(Store *store, const Record *rec) {
    for (int index = 0; index < store->size; index += 1) {
        if (store->records[index].id == rec->id) {
            store->records[index] = *rec;
            return true;
        }
    }
    return false;
}

bool store_restore(Store *store, const Record *rec) {
    if (store->size >= MAX_RECORDS) {
        return false;
    }
    if (store_find_pair(store, rec->sym, rec->day) != NULL) {
        return false;
    }
    store->records[store->size] = *rec;
    store->size += 1;
    if (rec->id >= store->next_id) {
        store->next_id = rec->id + 1;
    }
    return true;
}

int store_sorted(Store *store, Record *out, int max_records) {
    int count = store->size;
    if (count > max_records) {
        count = max_records;
    }
    for (int index = 0; index < count; index += 1) {
        out[index] = store->records[index];
    }
    qsort(out, (size_t)count, sizeof(Record), compare_day_id);
    return count;
}

int store_matching(Store *store, const char *sym, Record *out, int max_records) {
    int count = 0;
    for (int index = 0; index < store->size && count < max_records; index += 1) {
        Record *rec = &store->records[index];
        if (strcmp(sym, "*") == 0 || strcmp(rec->sym, sym) == 0) {
            out[count] = *rec;
            count += 1;
        }
    }
    return count;
}

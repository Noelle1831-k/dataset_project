#include "app.h"

void make_record(Record *rec, const char *id, const char *cat, int level,
                 const char *text, int mastery) {
    memset(rec, 0, sizeof(Record));
    strcpy(rec->id, id);
    strcpy(rec->cat, cat);
    rec->level = level;
    strcpy(rec->text, text);
    rec->mastery = mastery;
}

int record_cost(const Record *rec) {
    return rec->level * 20 + (int)strlen(rec->text);
}

void print_record(const Record *rec) {
    printf("%s %s %d %d %s\n", rec->id, rec->cat, rec->level, rec->mastery, rec->text);
}

void store_init(Store *store) {
    store->count = 0;
    store->attempts = 0;
    int i = 0;
    while (i < MAX_PHRASES) {
        store->items[i] = NULL;
        i += 1;
    }
}

int store_size(const Store *store) {
    return store->count;
}

int store_find(const Store *store, const char *id) {
    int lo = 0;
    int hi = store->count - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        int cmp = strcmp(store->items[mid]->id, id);
        if (cmp == 0) {
            return mid;
        }
        if (cmp < 0) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return -1;
}

Record *store_get(Store *store, const char *id) {
    int pos = store_find(store, id);
    if (pos < 0) {
        return NULL;
    }
    return store->items[pos];
}

bool store_put(Store *store, const Record *rec) {
    if (store->count >= MAX_PHRASES) {
        return false;
    }
    Record *slot = (Record *)malloc(sizeof(Record));
    if (slot == NULL) {
        return false;
    }
    *slot = *rec;
    int pos = 0;
    while (pos < store->count && strcmp(store->items[pos]->id, rec->id) < 0) {
        pos += 1;
    }
    int tail = store->count;
    while (tail > pos) {
        store->items[tail] = store->items[tail - 1];
        tail -= 1;
    }
    store->items[pos] = slot;
    store->count += 1;
    return true;
}

bool store_drop(Store *store, const char *id) {
    int pos = store_find(store, id);
    if (pos < 0) {
        return false;
    }
    free(store->items[pos]);
    int i = pos;
    while (i + 1 < store->count) {
        store->items[i] = store->items[i + 1];
        i += 1;
    }
    store->count -= 1;
    store->items[store->count] = NULL;
    return true;
}

void image_of(const Record *rec, Image *image) {
    if (rec == NULL) {
        image->present = 0;
        memset(&image->rec, 0, sizeof(Record));
        return;
    }
    image->present = 1;
    image->rec = *rec;
}

void restore_image(Store *store, const char *id, const Image *image) {
    if (!image->present) {
        store_drop(store, id);
        return;
    }
    int pos = store_find(store, id);
    if (pos >= 0) {
        Record *rec = store->items[pos];
        strcpy(rec->id, image->rec.id);
        strcpy(rec->cat, image->rec.cat);
        rec->level = image->rec.level;
        strcpy(rec->text, image->rec.text);
        rec->mastery = image->rec.mastery;
        return;
    }
    store_put(store, &image->rec);
}

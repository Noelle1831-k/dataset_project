#include "app.h"

void mutation_add(Store *store, History *history, const char *pid,
                  const Color *colors, int count)
{
    if (store_find(store, pid) != NULL) {
        printf("ERR DUP\n");
        return;
    }
    history_record(history, store);
    Photo photo;
    memset(&photo, 0, sizeof(photo));
    strncpy(photo.pid, pid, 16);
    photo.pid[16] = '\0';
    photo.color_count = count;
    for (int i = 0; i < count; i += 1) {
        photo.colors[i] = colors[i];
    }
    photo.palette_count = 0;
    photo.has_palette = 0;
    if (!store_add(store, &photo)) {
        printf("ERR CMD\n");
        return;
    }
    printf("OK PHOTO %s %d\n", pid, count);
}

void mutation_drop(Store *store, History *history, const char *pid)
{
    if (store_find(store, pid) == NULL) {
        printf("ERR MISSING\n");
        return;
    }
    history_record(history, store);
    store_remove(store, pid);
    printf("OK DROP %s\n", pid);
}

void mutation_extract(Store *store, History *history, const char *pid, int limit)
{
    Photo *record = store_find(store, pid);
    if (record == NULL) {
        printf("ERR MISSING\n");
        return;
    }
    if (limit > record->color_count) {
        printf("ERR RANGE\n");
        return;
    }
    history_record(history, store);
    record->palette_count = build_palette(record->colors, record->color_count, limit,
                                         record->palette);
    record->has_palette = 1;
    printf("OK EXTRACT %s %d\n", pid, record->palette_count);
}

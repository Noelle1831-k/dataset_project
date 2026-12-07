#include "app.h"

void record(Store *store, int kind, const char *key, const char *dev,
            long long prev_lines, long long prev_version, long long changed)
{
    HistRec *rec;
    if (store->nhist >= MAX_HISTORY) {
        memmove(&store->hist[0], &store->hist[1],
                sizeof(HistRec) * (size_t)(MAX_HISTORY - 1));
        store->nhist = MAX_HISTORY - 1;
    }
    rec = &store->hist[store->nhist];
    memset(rec, 0, sizeof(HistRec));
    rec->kind = kind;
    strcpy(rec->key, key);
    strcpy(rec->dev, dev);
    rec->prev_lines = prev_lines;
    rec->prev_version = prev_version;
    rec->changed = changed;
    store->nhist += 1;
}

void undo(Store *store, char **tokens, int ntok)
{
    HistRec rec;
    CodeFile *item;
    Dev *dev;
    (void)tokens;
    if (ntok != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (store->nhist <= 0) {
        printf("ERR EMPTY\n");
        return;
    }
    store->nhist -= 1;
    rec = store->hist[store->nhist];
    if (rec.kind == KIND_DEV) {
        remove_dev(store, rec.key);
        printf("UNDO DEV %s\n", rec.key);
        return;
    }
    if (rec.kind == KIND_FILE) {
        remove_file(store, rec.key);
        printf("UNDO FILE %s\n", rec.key);
        return;
    }
    item = find_file(store, rec.key);
    if (item == NULL) {
        printf("ERR EMPTY\n");
        return;
    }
    item->lines = rec.prev_lines;
    item->version = rec.prev_version;
    item->locked = true;
    strcpy(item->lock, rec.dev);
    item->npatch = 0;
    dev = find_dev(store, rec.dev);
    if (dev != NULL) {
        dev->commits -= 1;
        if (dev->commits < 0) {
            dev->commits = 0;
        }
        dev->lines_changed -= rec.changed;
        if (dev->lines_changed < 0) {
            dev->lines_changed = 0;
        }
    }
    store->total_commits -= 1;
    if (store->total_commits < 0) {
        store->total_commits = 0;
    }
    printf("UNDO COMMIT %s\n", item->fid);
}

#include "app.h"

typedef struct {
    const char *fid;
    int bps;
    int covered;
    int total;
} Entry;

static int cmp_entry(const void *pa, const void *pb) {
    const Entry *a = (const Entry *)pa;
    const Entry *b = (const Entry *)pb;
    if (a->bps != b->bps) {
        return (a->bps < b->bps) ? -1 : 1;
    }
    int cmp = strcmp(a->fid, b->fid);
    if (cmp != 0) {
        return cmp;
    }
    return 0;
}

void rank_cmd(Store *store, int argc, char **argv) {
    if (argc != 1) {
        printf("ERR ARGS\n");
        return;
    }
    long long k = 0;
    if (!parse_int(argv[0], &k)) {
        printf("ERR ARGS\n");
        return;
    }
    if (k < 0) {
        printf("ERR RANGE\n");
        return;
    }
    Entry entries[MAX_FILES];
    int n = 0;
    for (int i = 0; i < store->file_count; i++) {
        const char *fid = store->files[i].fid;
        int covered = store_covered(store, fid);
        entries[n].fid = fid;
        entries[n].bps = bps_of(covered, store->files[i].total);
        entries[n].covered = covered;
        entries[n].total = store->files[i].total;
        n++;
    }
    qsort(entries, (size_t)n, sizeof(entries[0]), cmp_entry);
    int limit = (k < (long long)n) ? (int)k : n;
    printf("RANK %d\n", limit);
    for (int pos = 0; pos < limit; pos++) {
        Entry *entry = &entries[pos];
        printf("R %d %s %d %d/%d\n", pos + 1, entry->fid, entry->bps, entry->covered, entry->total);
    }
    summary_line(store);
}

#include "app.h"

void store_init(Store *store)
{
    memset(store, 0, sizeof(Store));
}

Dev *find_dev(Store *store, const char *did)
{
    int idx;
    for (idx = 0; idx < store->ndev; idx++) {
        if (strcmp(store->devs[idx].did, did) == 0) {
            return &store->devs[idx];
        }
    }
    return NULL;
}

CodeFile *find_file(Store *store, const char *fid)
{
    int idx;
    for (idx = 0; idx < store->nfiles; idx++) {
        if (strcmp(store->files[idx].fid, fid) == 0) {
            return &store->files[idx];
        }
    }
    return NULL;
}

bool name_taken(Store *store, const char *name)
{
    int idx;
    for (idx = 0; idx < store->ndev; idx++) {
        if (strcmp(store->devs[idx].name, name) == 0) {
            return true;
        }
    }
    return false;
}

bool path_taken(Store *store, const char *path)
{
    int idx;
    for (idx = 0; idx < store->nfiles; idx++) {
        if (strcmp(store->files[idx].path, path) == 0) {
            return true;
        }
    }
    return false;
}

int lock_load(Store *store, const char *did)
{
    int load = 0;
    int idx;
    for (idx = 0; idx < store->nfiles; idx++) {
        if (store->files[idx].locked && strcmp(store->files[idx].lock, did) == 0) {
            load += 1;
        }
    }
    return load;
}

long long total_lines(Store *store)
{
    long long total = 0;
    int idx;
    for (idx = 0; idx < store->nfiles; idx++) {
        total += store->files[idx].lines;
    }
    return total;
}

long long total_changed(Store *store)
{
    long long total = 0;
    int idx;
    for (idx = 0; idx < store->ndev; idx++) {
        total += store->devs[idx].lines_changed;
    }
    return total;
}

void remove_dev(Store *store, const char *did)
{
    int idx;
    int pos = -1;
    for (idx = 0; idx < store->ndev; idx++) {
        if (strcmp(store->devs[idx].did, did) == 0) {
            pos = idx;
            break;
        }
    }
    if (pos < 0) {
        return;
    }
    if (pos + 1 < store->ndev) {
        memmove(&store->devs[pos], &store->devs[pos + 1],
                sizeof(Dev) * (size_t)(store->ndev - pos - 1));
    }
    store->ndev -= 1;
}

void remove_file(Store *store, const char *fid)
{
    int idx;
    int pos = -1;
    for (idx = 0; idx < store->nfiles; idx++) {
        if (strcmp(store->files[idx].fid, fid) == 0) {
            pos = idx;
            break;
        }
    }
    if (pos < 0) {
        return;
    }
    if (pos + 1 < store->nfiles) {
        memmove(&store->files[pos], &store->files[pos + 1],
                sizeof(CodeFile) * (size_t)(store->nfiles - pos - 1));
    }
    store->nfiles -= 1;
}

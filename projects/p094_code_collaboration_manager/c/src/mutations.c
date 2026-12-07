#include "app.h"

static int cmp_patch(const void *left, const void *right)
{
    const Patch *a = (const Patch *)left;
    const Patch *b = (const Patch *)right;
    if (a->start != b->start) {
        return a->start < b->start ? -1 : 1;
    }
    if (a->end != b->end) {
        return a->end < b->end ? -1 : 1;
    }
    if (a->seq != b->seq) {
        return a->seq < b->seq ? -1 : 1;
    }
    return 0;
}

int merge_patches(const Patch *patches, int count, Cluster *out)
{
    Patch ordered[MAX_PATCHES];
    int nclusters = 0;
    int idx;
    Cluster current;
    bool started = false;
    memcpy(ordered, patches, sizeof(Patch) * (size_t)count);
    qsort(ordered, (size_t)count, sizeof(Patch), cmp_patch);
    for (idx = 0; idx < count; idx++) {
        if (!started) {
            current.start = ordered[idx].start;
            current.end = ordered[idx].end;
            current.added = ordered[idx].added;
            started = true;
        } else if (ordered[idx].start <= current.end + 1) {
            if (ordered[idx].end > current.end) {
                current.end = ordered[idx].end;
            }
            current.added += ordered[idx].added;
        } else {
            out[nclusters] = current;
            nclusters += 1;
            current.start = ordered[idx].start;
            current.end = ordered[idx].end;
            current.added = ordered[idx].added;
        }
    }
    if (started) {
        out[nclusters] = current;
        nclusters += 1;
    }
    return nclusters;
}

void handle_dev(Store *store, char **tokens, int ntok)
{
    const char *did;
    const char *name;
    long long skill;
    Dev *dev;
    if (ntok != 4) {
        printf("ERR SYNTAX\n");
        return;
    }
    did = tokens[1];
    name = tokens[2];
    if (!valid_id(did) || !valid_text(name, ID_LIMIT, ID_CHARS)) {
        printf("ERR ARG\n");
        return;
    }
    if (!in_range(tokens[3], 1, 10, &skill)) {
        printf("ERR ARG\n");
        return;
    }
    if (store->ndev >= MAX_DEVS) {
        printf("ERR FULL\n");
        return;
    }
    if (find_dev(store, did) != NULL || name_taken(store, name)) {
        printf("ERR DUP\n");
        return;
    }
    dev = &store->devs[store->ndev];
    memset(dev, 0, sizeof(Dev));
    strcpy(dev->did, did);
    strcpy(dev->name, name);
    dev->skill = (int)skill;
    store->ndev += 1;
    record(store, KIND_DEV, did, did, 0, 0, 0);
    printf("OK DEV %s\n", did);
}

void handle_file(Store *store, char **tokens, int ntok)
{
    const char *fid;
    const char *path;
    const char *owner;
    long long size;
    CodeFile *item;
    if (ntok != 5) {
        printf("ERR SYNTAX\n");
        return;
    }
    fid = tokens[1];
    path = tokens[2];
    owner = tokens[3];
    if (!valid_id(fid) || !valid_path(path) || !valid_id(owner)) {
        printf("ERR ARG\n");
        return;
    }
    if (!in_range(tokens[4], 1, 100000, &size)) {
        printf("ERR ARG\n");
        return;
    }
    if (store->nfiles >= MAX_FILES) {
        printf("ERR FULL\n");
        return;
    }
    if (find_file(store, fid) != NULL || path_taken(store, path)) {
        printf("ERR DUP\n");
        return;
    }
    if (find_dev(store, owner) == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    item = &store->files[store->nfiles];
    memset(item, 0, sizeof(CodeFile));
    strcpy(item->fid, fid);
    strcpy(item->path, path);
    strcpy(item->owner, owner);
    item->lines = size;
    item->version = 1;
    item->locked = false;
    item->npatch = 0;
    store->nfiles += 1;
    record(store, KIND_FILE, fid, owner, size, 1, 0);
    printf("OK FILE %s %lld\n", fid, size);
}

void handle_open(Store *store, char **tokens, int ntok)
{
    const char *fid;
    const char *did;
    CodeFile *item;
    if (ntok != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    fid = tokens[1];
    did = tokens[2];
    if (!valid_id(fid) || !valid_id(did)) {
        printf("ERR ARG\n");
        return;
    }
    item = find_file(store, fid);
    if (item == NULL || find_dev(store, did) == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    if (item->locked) {
        if (strcmp(item->lock, did) == 0) {
            printf("ERR DUP\n");
        } else {
            printf("ERR BUSY\n");
        }
        return;
    }
    item->locked = true;
    strcpy(item->lock, did);
    item->npatch = 0;
    printf("OK OPEN %s %s v%lld\n", fid, did, item->version);
}

void handle_edit(Store *store, char **tokens, int ntok)
{
    const char *fid;
    const char *did;
    long long start;
    long long end;
    long long added;
    CodeFile *item;
    if (ntok != 6) {
        printf("ERR SYNTAX\n");
        return;
    }
    fid = tokens[1];
    did = tokens[2];
    if (!valid_id(fid) || !valid_id(did)) {
        printf("ERR ARG\n");
        return;
    }
    if (!in_range(tokens[3], 1, 100000, &start) ||
        !in_range(tokens[4], 1, 100000, &end) ||
        !in_range(tokens[5], 0, 100000, &added)) {
        printf("ERR ARG\n");
        return;
    }
    item = find_file(store, fid);
    if (item == NULL || find_dev(store, did) == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    if (!item->locked || strcmp(item->lock, did) != 0) {
        printf("ERR LOCK\n");
        return;
    }
    if (start > end || end > item->lines) {
        printf("ERR RANGE\n");
        return;
    }
    if (item->npatch >= MAX_PATCHES) {
        printf("ERR FULL\n");
        return;
    }
    item->patches[item->npatch].start = (int)start;
    item->patches[item->npatch].end = (int)end;
    item->patches[item->npatch].added = (int)added;
    item->patches[item->npatch].seq = item->npatch + 1;
    item->npatch += 1;
    printf("OK EDIT %s %d\n", fid, item->npatch);
}

void handle_commit(Store *store, char **tokens, int ntok)
{
    const char *fid;
    const char *did;
    CodeFile *item;
    Dev *dev;
    Cluster clusters[MAX_PATCHES];
    int nclusters;
    long long removed = 0;
    long long added = 0;
    long long delta;
    long long prev_lines;
    long long prev_version;
    int idx;
    if (ntok != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    fid = tokens[1];
    did = tokens[2];
    if (!valid_id(fid) || !valid_id(did)) {
        printf("ERR ARG\n");
        return;
    }
    item = find_file(store, fid);
    dev = find_dev(store, did);
    if (item == NULL || dev == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    if (!item->locked || strcmp(item->lock, did) != 0) {
        printf("ERR LOCK\n");
        return;
    }
    if (item->npatch == 0) {
        printf("ERR EMPTY\n");
        return;
    }
    nclusters = merge_patches(item->patches, item->npatch, clusters);
    for (idx = 0; idx < nclusters; idx++) {
        removed += (long long)(clusters[idx].end - clusters[idx].start + 1);
        added += clusters[idx].added;
    }
    delta = added - removed;
    prev_lines = item->lines;
    prev_version = item->version;
    if (prev_lines + delta < 1) {
        printf("ERR RANGE\n");
        return;
    }
    item->lines = prev_lines + delta;
    item->version = prev_version + 1;
    item->locked = false;
    item->lock[0] = '\0';
    item->npatch = 0;
    dev->commits += 1;
    dev->lines_changed += added;
    store->total_commits += 1;
    record(store, KIND_COMMIT, fid, did, prev_lines, prev_version, added);
    printf("OK COMMIT %s v%lld %lld d%+lld\n", fid, item->version, item->lines, delta);
}

#include "app.h"

typedef struct {
    char path[PATH_LIMIT + 1];
    char fid[ID_LIMIT + 1];
    long long lines;
    char owner[ID_LIMIT + 1];
} FindRow;

static int cmp_row(const void *left, const void *right)
{
    const FindRow *a = (const FindRow *)left;
    const FindRow *b = (const FindRow *)right;
    int cmp = strcmp(a->path, b->path);
    if (cmp != 0) {
        return cmp;
    }
    cmp = strcmp(a->fid, b->fid);
    if (cmp != 0) {
        return cmp;
    }
    if (a->lines != b->lines) {
        return a->lines < b->lines ? -1 : 1;
    }
    return strcmp(a->owner, b->owner);
}

void handle_query(Store *store, char **tokens, int ntok)
{
    const char *fid;
    CodeFile *item;
    if (ntok != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    fid = tokens[1];
    if (!valid_id(fid)) {
        printf("ERR ARG\n");
        return;
    }
    item = find_file(store, fid);
    if (item == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    printf("FILE %s %s %s %lld v%lld lock=%s patches=%d\n",
           item->fid, item->path, item->owner, item->lines, item->version,
           item->locked ? item->lock : "-", item->npatch);
}

void handle_find(Store *store, char **tokens, int ntok)
{
    FindRow rows[MAX_FILES];
    int nrows = 0;
    int idx;
    const char *needle;
    if (ntok != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    needle = tokens[1];
    if (!valid_path(needle)) {
        printf("ERR ARG\n");
        return;
    }
    for (idx = 0; idx < store->nfiles; idx++) {
        CodeFile *item = &store->files[idx];
        if (strstr(item->path, needle) == NULL) {
            continue;
        }
        strcpy(rows[nrows].path, item->path);
        strcpy(rows[nrows].fid, item->fid);
        rows[nrows].lines = item->lines;
        strcpy(rows[nrows].owner, item->owner);
        nrows += 1;
    }
    qsort(rows, (size_t)nrows, sizeof(FindRow), cmp_row);
    printf("FIND %d\n", nrows);
    for (idx = 0; idx < nrows; idx++) {
        printf("F %s %s %lld %s\n", rows[idx].fid, rows[idx].path,
               rows[idx].lines, rows[idx].owner);
    }
}

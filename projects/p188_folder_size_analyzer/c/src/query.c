#include "app.h"

static int compare_range(const void *left, const void *right) {
    const RangeRow *a = (const RangeRow *)left;
    const RangeRow *b = (const RangeRow *)right;
    if (a->size != b->size) {
        return a->size > b->size ? -1 : 1;
    }
    return strcmp(a->path, b->path);
}

int build_range_rows(State *st, long long low, long long high, RangeRow *rows) {
    int found = 0;
    char scratch[PATH_BUF];
    for (int i = 0; i < st->count; i += 1) {
        Folder *folder = &st->folders[i];
        if (low <= folder->size && folder->size <= high) {
            folder_path(st, folder, scratch);
            rows[found].id = folder->id;
            rows[found].path = dup_text(scratch);
            rows[found].size = folder->size;
            rows[found].files = folder->files;
            found += 1;
        }
    }
    if (found > 1) {
        qsort(rows, (size_t)found, sizeof(RangeRow), compare_range);
    }
    return found;
}

void free_range_rows(RangeRow *rows, int count) {
    for (int i = 0; i < count; i += 1) {
        free(rows[i].path);
        rows[i].path = NULL;
    }
}

int stat_report(State *st, int fid, StatReport *out) {
    Folder *folder = find_folder(st, fid);
    if (folder == NULL) {
        return 0;
    }
    char scratch[PATH_BUF];
    folder_path(st, folder, scratch);
    out->id = fid;
    out->path = dup_text(scratch);
    out->own = folder->size;
    out->files = folder->files;
    subtree_total(st, fid, &out->total, &out->total_files);
    out->depth = folder_depth(st, folder);
    out->children = child_count(st, fid);
    Folder rows[MAX_FOLDERS];
    out->descendants = descendant_rows(st, fid, rows);
    return 1;
}

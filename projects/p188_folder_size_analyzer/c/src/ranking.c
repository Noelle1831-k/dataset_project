#include "app.h"

void subtree_total(State *st, int fid, long long *tsize, long long *tfiles) {
    long long total_size = 0;
    long long total_files = 0;
    for (int i = 0; i < st->count; i += 1) {
        Folder *folder = &st->folders[i];
        int inside = 0;
        if (folder->id == fid) {
            inside = 1;
        } else {
            int current = folder->parent;
            int steps = 0;
            while (current != 0 && steps <= MAX_DEPTH) {
                if (current == fid) {
                    inside = 1;
                    break;
                }
                Folder *holder = find_folder(st, current);
                if (holder == NULL) {
                    break;
                }
                current = holder->parent;
                steps += 1;
            }
        }
        if (inside != 0) {
            total_size += folder->size;
            total_files += folder->files;
        }
    }
    *tsize = total_size;
    *tfiles = total_files;
}

static int compare_rank(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->total != b->total) {
        return a->total > b->total ? -1 : 1;
    }
    return strcmp(a->path, b->path);
}

int build_ranked(State *st, RankRow *rows) {
    char scratch[PATH_BUF];
    int found = 0;
    for (int i = 0; i < st->count; i += 1) {
        Folder *folder = &st->folders[i];
        folder_path(st, folder, scratch);
        rows[found].id = folder->id;
        rows[found].path = dup_text(scratch);
        subtree_total(st, folder->id, &rows[found].total, &rows[found].files);
        found += 1;
    }
    if (found > 1) {
        qsort(rows, (size_t)found, sizeof(RankRow), compare_rank);
    }
    return found;
}

void free_ranked_rows(RankRow *rows, int count) {
    for (int i = 0; i < count; i += 1) {
        free(rows[i].path);
        rows[i].path = NULL;
    }
}

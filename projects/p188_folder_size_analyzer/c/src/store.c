#include "app.h"

char *dup_text(const char *text) {
    size_t len = strlen(text);
    char *copy = (char *)malloc(len + 1);
    if (copy == NULL) {
        return NULL;
    }
    memcpy(copy, text, len + 1);
    return copy;
}

void state_init(State *st) {
    memset(st, 0, sizeof(State));
    for (int i = 0; i < MAX_HISTORY; i += 1) {
        st->history[i].records = NULL;
    }
}

void state_free(State *st) {
    for (int i = 0; i < st->hist_count; i += 1) {
        free(st->history[i].records);
        st->history[i].records = NULL;
    }
}

Folder *find_folder(State *st, int fid) {
    for (int i = 0; i < st->count; i += 1) {
        if (st->folders[i].id == fid) {
            return &st->folders[i];
        }
    }
    return NULL;
}

void folder_path(State *st, const Folder *folder, char *out) {
    const Folder *chain[MAX_DEPTH + 2];
    int depth = 0;
    chain[depth] = folder;
    depth += 1;
    int parent = folder->parent;
    int steps = 0;
    while (parent != 0 && steps <= MAX_DEPTH) {
        Folder *holder = find_folder(st, parent);
        if (holder == NULL) {
            break;
        }
        chain[depth] = holder;
        depth += 1;
        parent = holder->parent;
        steps += 1;
    }
    size_t pos = 0;
    for (int i = depth - 1; i >= 0; i -= 1) {
        out[pos] = '/';
        pos += 1;
        size_t len = strlen(chain[i]->name);
        memcpy(out + pos, chain[i]->name, len);
        pos += len;
    }
    out[pos] = '\0';
}

int folder_depth(State *st, const Folder *folder) {
    int depth = 1;
    int parent = folder->parent;
    int steps = 0;
    while (parent != 0 && steps <= MAX_DEPTH) {
        Folder *holder = find_folder(st, parent);
        if (holder == NULL) {
            break;
        }
        depth += 1;
        parent = holder->parent;
        steps += 1;
    }
    return depth;
}

Folder *path_exists(State *st, const char *path) {
    char scratch[PATH_BUF];
    for (int i = 0; i < st->count; i += 1) {
        folder_path(st, &st->folders[i], scratch);
        if (strcmp(scratch, path) == 0) {
            return &st->folders[i];
        }
    }
    return NULL;
}

int child_count(State *st, int fid) {
    int total = 0;
    for (int i = 0; i < st->count; i += 1) {
        if (st->folders[i].parent == fid) {
            total += 1;
        }
    }
    return total;
}

int descendant_rows(State *st, int fid, Folder *rows) {
    int frontier[MAX_FOLDERS];
    int head = 0;
    int tail = 0;
    int found = 0;
    frontier[tail] = fid;
    tail += 1;
    while (head < tail) {
        int current = frontier[head];
        head += 1;
        for (int i = 0; i < st->count; i += 1) {
            if (st->folders[i].parent == current) {
                rows[found] = st->folders[i];
                found += 1;
                frontier[tail] = st->folders[i].id;
                tail += 1;
            }
        }
    }
    return found;
}

int insert_folder(State *st, const Folder *folder) {
    if (st->count >= MAX_FOLDERS) {
        return 0;
    }
    st->folders[st->count] = *folder;
    st->count += 1;
    return 1;
}

int remove_folder(State *st, int fid) {
    for (int i = 0; i < st->count; i += 1) {
        if (st->folders[i].id == fid) {
            int tail = st->count - i - 1;
            if (tail > 0) {
                memmove(&st->folders[i], &st->folders[i + 1], (size_t)tail * sizeof(Folder));
            }
            st->count -= 1;
            return 1;
        }
    }
    return 0;
}

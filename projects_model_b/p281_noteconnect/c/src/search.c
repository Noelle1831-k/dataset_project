#include "common.h"

typedef struct PtrVec {
    char **items;
    size_t count;
    size_t cap;
} PtrVec;

static void pv_push(PtrVec *vec, char *value) {
    if (vec->count == vec->cap) {
        size_t next = vec->cap == 0 ? 4 : vec->cap * 2;
        char **grown = (char **)realloc(vec->items, next * sizeof(char *));
        if (grown == NULL) {
            return;
        }
        vec->items = grown;
        vec->cap = next;
    }
    vec->items[vec->count] = value;
    ++vec->count;
}

static bool pv_has(const PtrVec *vec, const char *value) {
    for (size_t index = 0; index < vec->count; ++index) {
        if (strcmp(vec->items[index], value) == 0) {
            return true;
        }
    }
    return false;
}

static void pv_free(PtrVec *vec) {
    free(vec->items);
    vec->items = NULL;
    vec->count = 0;
    vec->cap = 0;
}

static void list_push(NoteList *list, Note *note) {
    if (list->count == list->cap) {
        size_t next = list->cap == 0 ? 4 : list->cap * 2;
        Note **grown = (Note **)realloc(list->items, next * sizeof(Note *));
        if (grown == NULL) {
            return;
        }
        list->items = grown;
        list->cap = next;
    }
    list->items[list->count] = note;
    ++list->count;
}

void srch_list_init(NoteList *list) {
    list->items = NULL;
    list->count = 0;
    list->cap = 0;
}

void srch_list_free(NoteList *list) {
    free(list->items);
    list->items = NULL;
    list->count = 0;
    list->cap = 0;
}

void srch_filter(Registry *reg, const char *tag, int64_t min_score,
                 NoteList *out) {
    srch_list_init(out);
    for (size_t index = 0; index < reg->count; ++index) {
        Note *note = &reg->items[index];
        if (strcmp(tag, "all") != 0 && strcmp(note->tag, tag) != 0) {
            continue;
        }
        if (note->score < min_score) {
            continue;
        }
        list_push(out, note);
    }
}

static int rank_compare(const void *left_ptr, const void *right_ptr) {
    Note *left = *(Note *const *)left_ptr;
    Note *right = *(Note *const *)right_ptr;
    if (left->score != right->score) {
        return left->score > right->score ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

void srch_rank(NoteList *list) {
    qsort(list->items, list->count, sizeof(Note *), rank_compare);
}

void srch_top(const NoteList *list, size_t limit, NoteList *out) {
    srch_list_init(out);
    size_t take = list->count < limit ? list->count : limit;
    if (take == 0) {
        return;
    }
    out->items = (Note **)malloc(take * sizeof(Note *));
    if (out->items == NULL) {
        return;
    }
    out->cap = take;
    for (size_t index = 0; index < take; ++index) {
        out->items[index] = list->items[index];
    }
    out->count = take;
}

static bool level_push(Traversal *traversal, size_t depth, char **ids,
                       size_t count) {
    if (traversal->level_count == traversal->level_cap) {
        size_t next = traversal->level_cap == 0 ? 4 : traversal->level_cap * 2;
        Level *grown = (Level *)realloc(traversal->levels, next * sizeof(Level));
        if (grown == NULL) {
            return false;
        }
        traversal->levels = grown;
        traversal->level_cap = next;
    }
    traversal->levels[traversal->level_count].depth = depth;
    traversal->levels[traversal->level_count].ids = ids;
    traversal->levels[traversal->level_count].count = count;
    ++traversal->level_count;
    return true;
}

static int id_compare(const void *left_ptr, const void *right_ptr) {
    const char *left = *(const char *const *)left_ptr;
    const char *right = *(const char *const *)right_ptr;
    return strcmp(left, right);
}

StatusCode srch_traverse(Registry *reg, const char *start, size_t depth,
                         Traversal *out) {
    Note *start_note = reg_find(reg, start);
    if (start_note == NULL) {
        return ST_NOT_FOUND;
    }
    out->nodes = 0;
    out->edges = 0;
    out->levels = NULL;
    out->level_count = 0;
    out->level_cap = 0;

    PtrVec visited = {NULL, 0, 0};
    PtrVec frontier = {NULL, 0, 0};
    pv_push(&visited, start_note->id);
    pv_push(&frontier, start_note->id);
    char **zero = (char **)malloc(sizeof(char *));
    if (zero == NULL) {
        pv_free(&visited);
        pv_free(&frontier);
        return ST_BAD_ARG;
    }
    zero[0] = start_note->id;
    level_push(out, 0, zero, 1);

    size_t distance = 1;
    while (distance <= depth && frontier.count > 0) {
        PtrVec discovered = {NULL, 0, 0};
        for (size_t index = 0; index < frontier.count; ++index) {
            Note *current = reg_find(reg, frontier.items[index]);
            if (current == NULL) {
                continue;
            }
            for (size_t link = 0; link < current->link_count; ++link) {
                char *neighbor = current->links[link];
                if (!pv_has(&visited, neighbor) && !pv_has(&discovered, neighbor)) {
                    pv_push(&discovered, neighbor);
                }
            }
        }
        if (discovered.count == 0) {
            pv_free(&discovered);
            break;
        }
        qsort(discovered.items, discovered.count, sizeof(char *), id_compare);
        for (size_t index = 0; index < discovered.count; ++index) {
            pv_push(&visited, discovered.items[index]);
        }
        level_push(out, distance, discovered.items, discovered.count);

        free(frontier.items);
        frontier.items = (char **)malloc(discovered.count * sizeof(char *));
        frontier.cap = discovered.count;
        frontier.count = discovered.count;
        if (frontier.items != NULL) {
            memcpy(frontier.items, discovered.items, discovered.count * sizeof(char *));
        }
        ++distance;
    }

    size_t edge_count = 0;
    for (size_t index = 0; index < visited.count; ++index) {
        Note *note = reg_find(reg, visited.items[index]);
        if (note == NULL) {
            continue;
        }
        for (size_t link = 0; link < note->link_count; ++link) {
            if (pv_has(&visited, note->links[link])) {
                ++edge_count;
            }
        }
    }
    out->nodes = visited.count;
    out->edges = edge_count / 2;
    pv_free(&visited);
    pv_free(&frontier);
    return ST_OK;
}

void srch_traverse_free(Traversal *out) {
    for (size_t index = 0; index < out->level_count; ++index) {
        free(out->levels[index].ids);
    }
    free(out->levels);
    out->levels = NULL;
    out->level_count = 0;
    out->level_cap = 0;
}

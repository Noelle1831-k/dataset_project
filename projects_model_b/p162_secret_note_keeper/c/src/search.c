#include "common.h"

static SortMode active_sort = SORT_ID;

void srch_vec_init(NoteVec *vec)
{
    vec->items = NULL;
    vec->count = 0;
    vec->cap = 0;
}

void srch_vec_free(NoteVec *vec)
{
    free(vec->items);
    vec->items = NULL;
    vec->count = 0;
    vec->cap = 0;
}

static bool srch_push(NoteVec *vec, const Note *note)
{
    if (vec->count == vec->cap) {
        size_t next = vec->cap == 0 ? 16 : vec->cap * 2;
        Note *grown = realloc(vec->items, next * sizeof(Note));
        if (grown == NULL) {
            return false;
        }
        vec->items = grown;
        vec->cap = next;
    }
    vec->items[vec->count] = *note;
    ++vec->count;
    return true;
}

StatusCode srch_filter(const Registry *registry, const char *notebook,
                       int min_priority, NoteVec *out)
{
    srch_vec_init(out);
    for (size_t i = 0; i < registry->count; ++i) {
        const Note *note = &registry->notes[i];
        if (strcmp(notebook, "*") != 0 && strcmp(note->notebook, notebook) != 0) {
            continue;
        }
        if (note->priority < min_priority) {
            continue;
        }
        if (!srch_push(out, note)) {
            srch_vec_free(out);
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

static int compare_id(const void *left, const void *right)
{
    const Note *a = left;
    const Note *b = right;
    return a->id < b->id ? -1 : (a->id > b->id ? 1 : 0);
}

static int compare_priority(const void *left, const void *right)
{
    const Note *a = left;
    const Note *b = right;
    if (a->priority != b->priority) {
        return a->priority > b->priority ? -1 : 1;
    }
    return compare_id(left, right);
}

static int compare_title(const void *left, const void *right)
{
    const Note *a = left;
    const Note *b = right;
    int order = strcmp(a->title, b->title);
    if (order != 0) {
        return order;
    }
    return compare_id(left, right);
}

void srch_sort(NoteVec *vec, SortMode mode)
{
    active_sort = mode;
    if (active_sort == SORT_ID) {
        qsort(vec->items, vec->count, sizeof(Note), compare_id);
    } else if (active_sort == SORT_PRIORITY) {
        qsort(vec->items, vec->count, sizeof(Note), compare_priority);
    } else {
        qsort(vec->items, vec->count, sizeof(Note), compare_title);
    }
}

static int compare_rank(const void *left, const void *right)
{
    const Note *a = left;
    const Note *b = right;
    if (a->priority != b->priority) {
        return a->priority > b->priority ? -1 : 1;
    }
    int order = strcmp(a->title, b->title);
    if (order != 0) {
        return order;
    }
    return compare_id(left, right);
}

StatusCode srch_rank(const NoteVec *source, size_t limit, NoteVec *out)
{
    srch_vec_init(out);
    for (size_t i = 0; i < source->count; ++i) {
        if (!srch_push(out, &source->items[i])) {
            srch_vec_free(out);
            return ST_BAD_ARG;
        }
    }
    qsort(out->items, out->count, sizeof(Note), compare_rank);
    if (out->count > limit) {
        out->count = limit;
    }
    return ST_OK;
}

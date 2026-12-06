#include "app.h"

static int find_index(const Store *store, const char *sid) {
    for (int i = 0; i < store->count; i++) {
        if (strcmp(store->items[i].id, sid) == 0) {
            return i;
        }
    }
    return -1;
}

static int compare_ids(const void *left, const void *right) {
    const char *a = (const char *)left;
    const char *b = (const char *)right;
    return strcmp(a, b);
}

void store_init(Store *store) {
    store->count = 0;
}

int store_count(const Store *store) {
    return store->count;
}

int store_is_full(const Store *store) {
    return store->count >= CAPACITY;
}

int store_has(const Store *store, const char *sid) {
    return find_index(store, sid) >= 0;
}

Snippet *store_get(Store *store, const char *sid) {
    int at = find_index(store, sid);
    if (at < 0) {
        return NULL;
    }
    return &store->items[at];
}

void store_put(Store *store, const Snippet *snippet) {
    int at = find_index(store, snippet->id);
    if (at < 0) {
        if (store->count >= CAPACITY) {
            return;
        }
        at = store->count;
        store->count++;
    }
    snippet_copy(&store->items[at], snippet);
}

int store_remove(Store *store, const char *sid, Snippet *out) {
    int at = find_index(store, sid);
    if (at < 0) {
        return 0;
    }
    if (out != NULL) {
        snippet_copy(out, &store->items[at]);
    }
    for (int i = at; i + 1 < store->count; i++) {
        snippet_copy(&store->items[i], &store->items[i + 1]);
    }
    store->count--;
    return 1;
}

void store_sorted_ids(Store *store, char ids[][MAX_ID_LEN + 1], int *count) {
    *count = store->count;
    for (int i = 0; i < store->count; i++) {
        strcpy(ids[i], store->items[i].id);
    }
    qsort(ids[0], (size_t)store->count, sizeof(char[MAX_ID_LEN + 1]), compare_ids);
}

int snippet_line_count(const Snippet *snippet) {
    return snippet->body_count;
}

int snippet_tag_count(const Snippet *snippet) {
    return snippet->tag_count;
}

int snippet_char_count(const Snippet *snippet) {
    int total = 0;
    for (int i = 0; i < snippet->body_count; i++) {
        total += (int)strlen(snippet->body[i]);
    }
    return total;
}

int snippet_score(const Snippet *snippet) {
    int total = snippet_line_count(snippet) * 10;
    total += snippet_tag_count(snippet) * 4;
    total += snippet_char_count(snippet) / 8;
    return total;
}

void snippet_copy(Snippet *dst, const Snippet *src) {
    strcpy(dst->id, src->id);
    strcpy(dst->lang, src->lang);
    dst->tag_count = src->tag_count;
    for (int i = 0; i < src->tag_count; i++) {
        strcpy(dst->tags[i], src->tags[i]);
    }
    dst->body_count = src->body_count;
    for (int i = 0; i < src->body_count; i++) {
        strcpy(dst->body[i], src->body[i]);
    }
    strcpy(dst->title, src->title);
    dst->revs = src->revs;
}

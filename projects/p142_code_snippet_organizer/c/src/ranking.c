#include "app.h"

int snippet_relevance(const Snippet *item) {
    return item->score * 100 + item->uses * 7 + item->tag_count * 3 -
        item->size / 10;
}

static int rank_order(const void *left, const void *right) {
    const Snippet *a = (const Snippet *)left;
    const Snippet *b = (const Snippet *)right;
    int first = snippet_relevance(a);
    int second = snippet_relevance(b);
    if (first != second) {
        return first > second ? -1 : 1;
    }
    if (a->size != b->size) {
        return a->size < b->size ? -1 : 1;
    }
    return strcmp(a->sid, b->sid);
}

void print_rank(Store *store, const char *tag, int limit) {
    int amount = store->count > 0 ? store->count : 1;
    Snippet *rows = (Snippet *)malloc((size_t)amount * sizeof(Snippet));
    if (rows == NULL) {
        printf("RANK 0\n");
        return;
    }
    int count = 0;
    for (int i = 0; i < store->count; ++i) {
        if (strcmp(tag, "*") == 0) {
            rows[count] = store->items[i];
            count += 1;
            continue;
        }
        for (int t = 0; t < store->items[i].tag_count; ++t) {
            if (strcmp(store->items[i].tags[t], tag) == 0) {
                rows[count] = store->items[i];
                count += 1;
                break;
            }
        }
    }
    qsort(rows, (size_t)count, sizeof(Snippet), rank_order);
    if (count > limit) {
        count = limit;
    }
    printf("RANK %d\n", count);
    for (int i = 0; i < count; ++i) {
        printf("POS %d %s %d %d\n", i + 1, rows[i].sid,
            snippet_relevance(&rows[i]), rows[i].uses);
    }
    free(rows);
}

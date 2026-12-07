#include "app.h"

static int row_order(const void *left, const void *right) {
    const Snippet *a = (const Snippet *)left;
    const Snippet *b = (const Snippet *)right;
    if (a->size != b->size) {
        return a->size < b->size ? -1 : 1;
    }
    return strcmp(a->sid, b->sid);
}

int snippet_matches(const Snippet *item, const char *lang, const char *tag,
    int low, int high) {
    if (item->size < low || item->size > high) {
        return 0;
    }
    if (strcmp(lang, "*") != 0 && strcmp(item->lang, lang) != 0) {
        return 0;
    }
    if (strcmp(tag, "*") != 0) {
        int found = 0;
        for (int i = 0; i < item->tag_count; ++i) {
            if (strcmp(item->tags[i], tag) == 0) {
                found = 1;
                break;
            }
        }
        if (!found) {
            return 0;
        }
    }
    return 1;
}

void print_search(Store *store, const char *lang, const char *tag,
    int low, int high) {
    int amount = store->count > 0 ? store->count : 1;
    Snippet *rows = (Snippet *)malloc((size_t)amount * sizeof(Snippet));
    if (rows == NULL) {
        printf("RESULT 0\n");
        return;
    }
    int count = 0;
    for (int i = 0; i < store->count; ++i) {
        if (!snippet_matches(&store->items[i], lang, tag, low, high)) {
            continue;
        }
        rows[count] = store->items[i];
        count += 1;
    }
    qsort(rows, (size_t)count, sizeof(Snippet), row_order);
    printf("RESULT %d\n", count);
    for (int i = 0; i < count; ++i) {
        char csv[128];
        tag_csv(rows[i].tags, rows[i].tag_count, csv);
        printf("SNIP %s %s %d %d %d %s\n", rows[i].sid, rows[i].lang,
            rows[i].size, rows[i].score, rows[i].uses, csv);
    }
    free(rows);
}

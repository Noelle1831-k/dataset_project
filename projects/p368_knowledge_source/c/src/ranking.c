#include "app.h"

int item_score(const Item *item) {
    return item->rating * 100 + item->year + item->bookmark * 30 +
           item->highlight * 20 + item->note_count * 10;
}

static int rank_compare(const void *left, const void *right) {
    const Item *a = *(Item * const *)left;
    const Item *b = *(Item * const *)right;
    int left_score = item_score(a);
    int right_score = item_score(b);
    if (left_score != right_score) {
        return right_score - left_score;
    }
    if (a->rating != b->rating) {
        return b->rating - a->rating;
    }
    if (a->year != b->year) {
        return b->year - a->year;
    }
    return strcmp(a->ident, b->ident);
}

void run_rank(Store *store, char **args, int argc) {
    if (argc < 1 || argc > 2) {
        printf("ERR ARG\n");
        return;
    }
    int limit = 0;
    if (!parse_integer(args[0], &limit)) {
        printf("ERR ARG\n");
        return;
    }
    if (!in_range(limit, 1, 100)) {
        printf("ERR RANGE\n");
        return;
    }
    const char *category = NULL;
    if (argc == 2) {
        category = args[1];
        if (!valid_text(category, MAX_CATEGORY)) {
            printf("ERR ARG\n");
            return;
        }
    }
    Item *ordered[MAX_ITEMS];
    int count = store_collect(store, ordered, MAX_ITEMS);
    if (category != NULL) {
        int kept = 0;
        char wanted[MAX_CATEGORY + 1];
        lower_copy(category, wanted, sizeof(wanted));
        for (int index = 0; index < count; index += 1) {
            char current[MAX_CATEGORY + 1];
            lower_copy(ordered[index]->category, current, sizeof(current));
            if (strcmp(current, wanted) == 0) {
                ordered[kept] = ordered[index];
                kept += 1;
            }
        }
        count = kept;
    }
    qsort(ordered, (size_t)count, sizeof(Item *), rank_compare);
    int shown = limit < count ? limit : count;
    printf("RANK %d\n", shown);
    for (int position = 0; position < shown; position += 1) {
        Item *item = ordered[position];
        printf("ENTRY %d %s %d %d %d\n",
               position + 1, item->ident, item_score(item), item->rating, item->year);
    }
}

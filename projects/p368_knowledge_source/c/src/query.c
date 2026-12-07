#include "app.h"

typedef struct {
    Item *item;
    int score;
} SearchHit;

static int relevance(const Item *item, const char *needle) {
    int score = 0;
    char title[MAX_TITLE + 1];
    lower_copy(item->title, title, sizeof(title));
    if (strcmp(title, needle) == 0) {
        score += 80;
    }
    if (strstr(title, needle) != NULL) {
        score += 40;
    }
    char category[MAX_CATEGORY + 1];
    lower_copy(item->category, category, sizeof(category));
    if (strstr(category, needle) != NULL) {
        score += 15;
    }
    for (int index = 0; index < item->note_count; index += 1) {
        char note[MAX_NOTE + 1];
        lower_copy(item->notes[index], note, sizeof(note));
        if (strstr(note, needle) != NULL) {
            score += 10;
        }
    }
    return score;
}

static int hit_compare(const void *left, const void *right) {
    const SearchHit *a = (const SearchHit *)left;
    const SearchHit *b = (const SearchHit *)right;
    if (a->score != b->score) {
        return b->score - a->score;
    }
    if (a->item->rating != b->item->rating) {
        return b->item->rating - a->item->rating;
    }
    if (a->item->year != b->item->year) {
        return b->item->year - a->item->year;
    }
    return strcmp(a->item->ident, b->item->ident);
}

void run_search(Store *store, char **args, int argc) {
    if (argc < 1 || argc > 3) {
        printf("ERR ARG\n");
        return;
    }
    if (!valid_text(args[0], MAX_TITLE)) {
        printf("ERR ARG\n");
        return;
    }
    const char *category = NULL;
    int minimum = 0;
    bool has_minimum = false;
    if (argc >= 2) {
        category = args[1];
        if (!valid_text(category, MAX_CATEGORY)) {
            printf("ERR ARG\n");
            return;
        }
    }
    if (argc == 3) {
        if (!parse_integer(args[2], &minimum)) {
            printf("ERR ARG\n");
            return;
        }
        has_minimum = true;
        if (!in_range(minimum, 0, 100)) {
            printf("ERR RANGE\n");
            return;
        }
    }
    char needle[MAX_TITLE + 1];
    lower_copy(args[0], needle, sizeof(needle));
    Item *pool[MAX_ITEMS];
    int pool_count = store_collect(store, pool, MAX_ITEMS);
    SearchHit hits[MAX_ITEMS];
    int hit_count = 0;
    for (int index = 0; index < pool_count; index += 1) {
        Item *item = pool[index];
        if (category != NULL) {
            char item_category[MAX_CATEGORY + 1];
            char wanted[MAX_CATEGORY + 1];
            lower_copy(item->category, item_category, sizeof(item_category));
            lower_copy(category, wanted, sizeof(wanted));
            if (strcmp(item_category, wanted) != 0) {
                continue;
            }
        }
        if (has_minimum && item->rating < minimum) {
            continue;
        }
        int score = relevance(item, needle);
        if (score > 0) {
            hits[hit_count].item = item;
            hits[hit_count].score = score;
            hit_count += 1;
        }
    }
    qsort(hits, (size_t)hit_count, sizeof(SearchHit), hit_compare);
    printf("RESULT %d\n", hit_count);
    for (int index = 0; index < hit_count; index += 1) {
        Item *item = hits[index].item;
        printf("HIT %s %d %d %d %d %d %d %s %s\n",
               item->ident, hits[index].score, item->rating, item->year,
               item->bookmark, item->highlight, item->note_count,
               item->title, item->category);
    }
}

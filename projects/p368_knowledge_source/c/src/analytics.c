#include "app.h"

static int rating_compare(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

void run_stats(Store *store, char **args, int argc) {
    if (argc > 1) {
        printf("ERR ARG\n");
        return;
    }
    const char *category = NULL;
    if (argc == 1) {
        category = args[0];
        if (!valid_text(category, MAX_CATEGORY)) {
            printf("ERR ARG\n");
            return;
        }
    }
    Item *pool[MAX_ITEMS];
    int pool_count = store_collect(store, pool, MAX_ITEMS);
    Item *chosen[MAX_ITEMS];
    int count = 0;
    for (int index = 0; index < pool_count; index += 1) {
        if (category != NULL) {
            char current[MAX_CATEGORY + 1];
            char wanted[MAX_CATEGORY + 1];
            lower_copy(pool[index]->category, current, sizeof(current));
            lower_copy(category, wanted, sizeof(wanted));
            if (strcmp(current, wanted) != 0) {
                continue;
            }
        }
        chosen[count] = pool[index];
        count += 1;
    }
    if (count == 0) {
        printf("STATS 0 0 0 0 0 0 0 0\n");
        return;
    }
    int total = 0;
    int bookmarks = 0;
    int highlights = 0;
    int note_total = 0;
    int minimum_year = chosen[0]->year;
    int maximum_year = chosen[0]->year;
    int ratings[MAX_ITEMS];
    for (int index = 0; index < count; index += 1) {
        total += chosen[index]->rating;
        ratings[index] = chosen[index]->rating;
        if (chosen[index]->bookmark != 0) {
            bookmarks += 1;
        }
        if (chosen[index]->highlight != 0) {
            highlights += 1;
        }
        note_total += chosen[index]->note_count;
        if (chosen[index]->year < minimum_year) {
            minimum_year = chosen[index]->year;
        }
        if (chosen[index]->year > maximum_year) {
            maximum_year = chosen[index]->year;
        }
    }
    qsort(ratings, (size_t)count, sizeof(int), rating_compare);
    int middle = count / 2;
    int median = 0;
    if (count % 2 == 1) {
        median = ratings[middle];
    } else {
        median = (ratings[middle - 1] + ratings[middle]) / 2;
    }
    int average = total / count;
    printf("STATS %d %d %d %d %d %d %d %d\n",
           count, average, median, bookmarks, highlights, note_total,
           minimum_year, maximum_year);
}

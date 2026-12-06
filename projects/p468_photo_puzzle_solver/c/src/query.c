#include "app.h"

void query_print_list(Store *store, const char *category, int has_limit, int limit) {
    Puzzle *chosen[MAX_PUZZLES];
    int count = 0;
    int shown;
    int index;
    for (index = 0; index < store->count; index += 1) {
        if (strcmp(category, "*") == 0 ||
            strcmp(store->items[index].category, category) == 0) {
            chosen[count] = &store->items[index];
            count += 1;
        }
    }
    ranking_sort(chosen, count);
    shown = count;
    if (has_limit && limit < shown) {
        shown = limit;
    }
    printf("LIST %s %d\n", category, shown);
    for (index = 0; index < shown; index += 1) {
        int pct = analytics_completion_pct(chosen[index]);
        int fixed = analytics_count_fixed(chosen[index]);
        printf("ITEM %d %s %d %d %d\n", index + 1, chosen[index]->id,
               pct, fixed, chosen[index]->n);
    }
}

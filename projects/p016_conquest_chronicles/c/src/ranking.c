#include "app.h"

typedef struct {
    int score;
    int id;
} Ranked;

static int compare_rank(const void *left, const void *right) {
    const Ranked *first = (const Ranked *)left;
    const Ranked *second = (const Ranked *)right;
    if (first->score != second->score) {
        return first->score > second->score ? -1 : 1;
    }
    if (first->id < second->id) {
        return -1;
    }
    if (first->id > second->id) {
        return 1;
    }
    return 0;
}

void ranking_run(Store *store, char **tokens, int count) {
    if (count != 2) {
        print_error("SYNTAX");
        return;
    }
    int limit = 0;
    if (!parse_int(tokens[1], &limit) || limit < 1 || limit > 1000000) {
        print_error("ARG");
        return;
    }
    Ranked scored[MAX_ITEMS];
    for (int index = 0; index < store->count; index += 1) {
        Territory *item = &store->items[index];
        scored[index].score = territory_score(item->power, item->loyalty, item->terrain);
        scored[index].id = item->id;
    }
    qsort(scored, (size_t)store->count, sizeof(Ranked), compare_rank);
    int actual = limit < store->count ? limit : store->count;
    printf("OK RANK %d\n", actual);
    for (int index = 0; index < actual; index += 1) {
        printf("R %d %d %d\n", index + 1, scored[index].id, scored[index].score);
    }
}

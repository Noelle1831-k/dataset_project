#include "app.h"

static int compare_identifier(const void *left, const void *right) {
    const Territory *first = *(Territory * const *)left;
    const Territory *second = *(Territory * const *)right;
    if (first->id < second->id) {
        return -1;
    }
    if (first->id > second->id) {
        return 1;
    }
    return 0;
}

void query_run(Store *store, char **tokens, int count) {
    if (count != 3) {
        print_error("SYNTAX");
        return;
    }
    int terrain = terrain_id(tokens[1]);
    int minimum = 0;
    if (terrain < 0) {
        print_error("TERRAIN");
        return;
    }
    if (!parse_nonneg(tokens[2], &minimum)) {
        print_error("ARG");
        return;
    }
    Territory *matches[MAX_ITEMS];
    int found = 0;
    for (int index = 0; index < store->count; index += 1) {
        Territory *item = &store->items[index];
        if (terrain != 5 && item->terrain != terrain) {
            continue;
        }
        if (item->power < minimum) {
            continue;
        }
        matches[found] = item;
        found += 1;
    }
    qsort(matches, (size_t)found, sizeof(Territory *), compare_identifier);
    printf("OK QUERY %d\n", found);
    for (int index = 0; index < found; index += 1) {
        Territory *item = matches[index];
        int score = territory_score(item->power, item->loyalty, item->terrain);
        printf("T %d %s %s %d %d %d\n", item->id, item->name,
               terrain_name(item->terrain), item->power, item->loyalty, score);
    }
}

#include "app.h"

int ranking_key(const Threat *left, const Threat *right) {
    if (left->severity != right->severity) {
        return left->severity > right->severity ? -1 : 1;
    }
    if (left->confidence != right->confidence) {
        return left->confidence > right->confidence ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

static int compare_rank(const void *left, const void *right) {
    const Threat *first = *(const Threat * const *)left;
    const Threat *second = *(const Threat * const *)right;
    return ranking_key(first, second);
}

void ranking_rank(Store *store, int argc, char **argv) {
    if (!exact_args(argc, 2)) {
        printf("ERR ARGS\n");
        return;
    }
    int k = 0;
    if (!parse_int(argv[0], &k, 1, 1000)) {
        printf("ERR K_RANGE\n");
        return;
    }
    int minimum_confidence = 0;
    if (!parse_int(argv[1], &minimum_confidence, 0, 10000)) {
        printf("ERR CONF_RANGE\n");
        return;
    }
    Threat *selected[CAPACITY];
    int count = 0;
    int index = 0;
    while (index < store->count) {
        if (store->items[index].confidence >= minimum_confidence) {
            selected[count] = &store->items[index];
            count += 1;
        }
        index += 1;
    }
    qsort(selected, (size_t)count, sizeof(Threat *), compare_rank);
    int shown = count < k ? count : k;
    printf("RANK %d\n", shown);
    int cursor = 0;
    while (cursor < shown) {
        const Threat *record = selected[cursor];
        printf("%s %d %d %s\n", record->id, record->severity,
               record->confidence, record->source);
        cursor += 1;
    }
}

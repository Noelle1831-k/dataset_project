#include "app.h"

static int compare_rank(const void *left, const void *right) {
    const Road *first = *(const Road *const *)left;
    const Road *second = *(const Road *const *)right;
    if (first->queue != second->queue) {
        if (first->queue > second->queue) {
            return -1;
        }
        return 1;
    }
    return strcmp(first->id, second->id);
}

const char *cmd_rank(City *city, char **tokens, int ntok) {
    const Road *pool[MAX_ROADS];
    ll limit = 0;
    if (ntok < 2 || ntok > 3) {
        return "ARG";
    }
    if (!parse_int(tokens[1], &limit)) {
        return "ARG";
    }
    if (limit < 1 || limit > 1000) {
        return "RANGE";
    }
    const char *filter = NULL;
    if (ntok == 3) {
        if (!is_name(tokens[2])) {
            return "ARG";
        }
        filter = tokens[2];
    }
    int count = collect_matching(city, filter, 0, pool);
    qsort(pool, (size_t)count, sizeof(const Road *), compare_rank);
    ll shown = count;
    if (limit < shown) {
        shown = limit;
    }
    printf("RANK %lld\n", shown);
    ll position = 1;
    while (position <= shown) {
        const Road *road = pool[position - 1];
        printf("%lld %s %lld %lld %lld\n", position, road->id, road->queue,
               road->flow, congestion_bp(road));
        position += 1;
    }
    return NULL;
}

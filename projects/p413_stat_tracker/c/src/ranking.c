#include "app.h"

typedef struct {
    long long value;
    const Player *player;
} RankItem;

static int compare_rank(const void *left_raw, const void *right_raw) {
    const RankItem *left = (const RankItem *)left_raw;
    const RankItem *right = (const RankItem *)right_raw;
    if (left->value != right->value) {
        return left->value > right->value ? -1 : 1;
    }
    if (left->player->id != right->player->id) {
        return left->player->id < right->player->id ? -1 : 1;
    }
    return 0;
}

const char *cmd_rank(Store *store, const ParsedLine *parsed) {
    const char *metric;
    long long limit;
    const char *error;
    RankItem *items;
    long long position = 1;
    int index;
    if (parsed->argc != 2) {
        return "ERR SYNTAX";
    }
    metric = parse_metric(parsed->args[0]);
    if (metric == NULL) {
        return "ERR METRIC";
    }
    error = parse_int(parsed->args[1], 1, MAX_ID, &limit);
    if (error != NULL) {
        return error;
    }
    if (store->count == 0) {
        printf("NONE\n");
        return NULL;
    }
    items = (RankItem *)malloc((size_t)store->count * sizeof(RankItem));
    if (items == NULL) {
        return "ERR ARG";
    }
    for (index = 0; index < store->count; ++index) {
        items[index].value = metric_value(&store->items[index], metric);
        items[index].player = &store->items[index];
    }
    qsort(items, (size_t)store->count, sizeof(RankItem), compare_rank);
    while (position <= limit && position <= store->count) {
        const RankItem *entry = &items[position - 1];
        printf("RANK %lld %d %s %lld\n", position, entry->player->id,
               entry->player->name, entry->value);
        position += 1;
    }
    free(items);
    return NULL;
}

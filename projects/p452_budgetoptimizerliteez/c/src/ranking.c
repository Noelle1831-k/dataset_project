#include "app.h"

static int compare_rank(const void *left, const void *right) {
    const Item *a = *(const Item *const *)left;
    const Item *b = *(const Item *const *)right;
    if (a->cents != b->cents) {
        return a->cents > b->cents ? -1 : 1;
    }
    if (a->id != b->id) {
        return a->id < b->id ? -1 : 1;
    }
    return 0;
}

void handle_rank(Store *st, char tokens[][MAX_TOKEN], int count) {
    if (count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    long long wanted = parse_integer(tokens[1]);
    if (wanted < 0) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (wanted < 1 || wanted > 100) {
        printf("ERR BAD_N\n");
        return;
    }
    Item *picks[MAX_ITEMS];
    int n_picks = 0;
    int pos;
    for (pos = 0; pos < st->n_items; pos += 1) {
        if (st->items[pos].kind == 'E') {
            picks[n_picks] = &st->items[pos];
            n_picks += 1;
        }
    }
    qsort(picks, (size_t)n_picks, sizeof(Item *), compare_rank);
    int limit = (int)wanted;
    if (limit > n_picks) {
        limit = n_picks;
    }
    printf("RANK %d\n", limit);
    pos = 0;
    while (pos < limit) {
        printf("%d %d %s %lld\n", pos + 1, picks[pos]->id, picks[pos]->cat,
               picks[pos]->cents);
        pos += 1;
    }
}

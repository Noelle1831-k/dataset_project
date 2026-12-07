#include "app.h"

bool query_predicate(const Item *item, int min_score, int max_depth) {
    int score = score_of(item);
    if (score < min_score) {
        return false;
    }
    if (item->depth > max_depth) {
        return false;
    }
    return true;
}

int query_select(Store *store, Item **out, int min_score, int max_depth) {
    int total = store_size(store);
    int matched = 0;
    int idx = 0;
    Item **all = (Item **)malloc(sizeof(Item *) * (size_t)(total + 1));
    if (all == NULL) {
        return 0;
    }
    total = store_sorted(store, all);
    for (idx = 0; idx < total; idx += 1) {
        if (query_predicate(all[idx], min_score, max_depth)) {
            out[matched] = all[idx];
            matched += 1;
        }
    }
    free(all);
    return matched;
}

void cmd_query(Store *store, char **tok, int count) {
    int min_score = 0;
    int max_depth = 0;
    int status = PARSE_BAD;
    int matched = 0;
    int idx = 0;
    int total = 0;
    Item **out = NULL;
    if (!need_args(count, 3)) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    status = parse_int(tok[1], 0, 1000000, &min_score);
    if (status != PARSE_OK) {
        printf("ERR %s\n", parse_error(status));
        return;
    }
    status = parse_int(tok[2], 0, 1000, &max_depth);
    if (status != PARSE_OK) {
        printf("ERR %s\n", parse_error(status));
        return;
    }
    total = store_size(store);
    out = (Item **)malloc(sizeof(Item *) * (size_t)(total + 1));
    if (out == NULL) {
        printf("ERR CAPACITY\n");
        return;
    }
    matched = query_select(store, out, min_score, max_depth);
    printf("QUERY %d\n", matched);
    for (idx = 0; idx < matched; idx += 1) {
        printf("%s %d %s %d\n", out[idx]->id, score_of(out[idx]),
               grade_of(score_of(out[idx])), out[idx]->depth);
    }
    free(out);
}

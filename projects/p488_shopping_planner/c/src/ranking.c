#include "app.h"

long long line_cost(const Item *item) {
    return (long long)item->qty * item->price;
}

static int rank_compare(const void *left_ptr, const void *right_ptr) {
    const Item *left = (const Item *)left_ptr;
    const Item *right = (const Item *)right_ptr;
    long long cost_left = line_cost(left);
    long long cost_right = line_cost(right);
    if (cost_left != cost_right) {
        return cost_left > cost_right ? -1 : 1;
    }
    if (left->priority != right->priority) {
        return left->priority > right->priority ? -1 : 1;
    }
    if (left->id != right->id) {
        return left->id < right->id ? -1 : 1;
    }
    return 0;
}

int ranked_unchecked(int list_id, Item *out, int max_out) {
    int count = unchecked_of(list_id, out, max_out);
    if (count > 1) {
        qsort(out, (size_t)count, sizeof(Item), rank_compare);
    }
    return count;
}

void handle_top(char tokens[][TOKEN_MAX], int count) {
    static Item picks[MAX_ITEMS];
    int ok = 0;
    int list_id = 0;
    int limit = 0;
    int found = 0;
    int shown = 0;
    int pos = 0;
    if (count != 3) {
        printf("ERR ARG\n");
        return;
    }
    list_id = require_int(tokens[1], 1, 1000000, &ok);
    if (!ok) {
        return;
    }
    limit = require_int(tokens[2], 1, 1000, &ok);
    if (!ok) {
        return;
    }
    if (find_list(list_id) == NULL) {
        printf("ERR NO_LIST\n");
        return;
    }
    found = ranked_unchecked(list_id, picks, MAX_ITEMS);
    shown = found < limit ? found : limit;
    printf("TOP %d", shown);
    for (pos = 0; pos < shown; ++pos) {
        printf(" %d:%lld", picks[pos].id, line_cost(&picks[pos]));
    }
    printf("\n");
}

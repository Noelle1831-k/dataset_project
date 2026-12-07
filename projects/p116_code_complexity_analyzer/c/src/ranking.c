#include "app.h"

bool rank_before(const Item *left, const Item *right) {
    int left_score = score_of(left);
    int right_score = score_of(right);
    if (left_score != right_score) {
        return left_score > right_score;
    }
    return strcmp(left->id, right->id) < 0;
}

void rank_sort(Item **items, int count) {
    int idx = 1;
    while (idx < count) {
        Item *key = items[idx];
        int pos = idx - 1;
        while (pos >= 0) {
            if (rank_before(key, items[pos])) {
                items[pos + 1] = items[pos];
                pos -= 1;
            } else {
                break;
            }
        }
        items[pos + 1] = key;
        idx += 1;
    }
}

int rank_top(Store *store, Item **out, int k) {
    int total = store_sorted(store, out);
    int count = k;
    rank_sort(out, total);
    if (count > total) {
        count = total;
    }
    if (count < 0) {
        count = 0;
    }
    return count;
}

void cmd_top(Store *store, char **tok, int count) {
    int k = 0;
    int status = PARSE_BAD;
    int winners = 0;
    int pos = 0;
    int total = 0;
    Item **out = NULL;
    if (!need_args(count, 2)) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    status = parse_int(tok[1], 1, 10000, &k);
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
    winners = rank_top(store, out, k);
    printf("TOP %d\n", winners);
    for (pos = 0; pos < winners; pos += 1) {
        printf("%d %s %d %s\n", pos + 1, out[pos]->id, score_of(out[pos]),
               grade_of(score_of(out[pos])));
    }
    free(out);
}

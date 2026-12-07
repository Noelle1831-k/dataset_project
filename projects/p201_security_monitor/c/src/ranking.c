#include "app.h"

static int compare_flows(const void *left_raw, const void *right_raw) {
    const Flow *left = (const Flow *)left_raw;
    const Flow *right = (const Flow *)right_raw;
    int left_score = risk_score(left);
    int right_score = risk_score(right);
    if (left_score != right_score) {
        return right_score - left_score;
    }
    if (left->bytes != right->bytes) {
        if (left->bytes > right->bytes) {
            return -1;
        }
        return 1;
    }
    if (left->id < right->id) {
        return -1;
    }
    if (left->id > right->id) {
        return 1;
    }
    return 0;
}

void top_flows(Store *store, const Tokens *tokens, Buffer *out) {
    if (tokens->count != 2) {
        buf_line(out, "ERR ARGS");
        return;
    }
    long long limit = 0;
    if (!parse_bounded(tokens, 1, 1, MAX_COUNT, &limit)) {
        char code[24];
        classify_error(tokens, 1, 1, MAX_COUNT, code, sizeof(code));
        if (code[0] == '\0') {
            snprintf(code, sizeof(code), "ERR RANGE");
        }
        buf_line(out, "%s", code);
        return;
    }
    int count = store->len;
    int shown = 0;
    if (limit < (long long)count) {
        shown = (int)limit;
    } else {
        shown = count;
    }
    if (count > 0) {
        Flow *copy = malloc((size_t)count * sizeof(Flow));
        if (copy == NULL) {
            buf_line(out, "ERR ARGS");
            return;
        }
        int pos = 0;
        while (pos < count) {
            copy[pos] = store->items[pos];
            pos += 1;
        }
        qsort(copy, (size_t)count, sizeof(Flow), compare_flows);
        buf_line(out, "TOP %d", shown);
        int rank = 0;
        while (rank < shown) {
            rank += 1;
            buf_line(out, "RANK %d %d %d %lld", rank, copy[rank - 1].id, risk_score(&copy[rank - 1]),
                     copy[rank - 1].bytes);
        }
        free(copy);
    } else {
        buf_line(out, "TOP 0");
    }
}

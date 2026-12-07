#include "app.h"

int rank_less(const Vehicle *left, const Vehicle *right) {
    int a_kind = 3;
    int b_kind = 3;
    int a_first = 0;
    int b_first = 0;
    int a_second = 0;
    int b_second = 0;
    int code = left->status;
    if (code == FINISHED) {
        a_kind = 0;
        a_first = left->total_ms;
    } else if (code == RACING) {
        a_kind = 1;
        a_first = -left->done;
        a_second = left->total_ms;
    } else if (code == READY) {
        a_kind = 2;
    } else {
        a_first = -left->done;
    }
    code = right->status;
    if (code == FINISHED) {
        b_kind = 0;
        b_first = right->total_ms;
    } else if (code == RACING) {
        b_kind = 1;
        b_first = -right->done;
        b_second = right->total_ms;
    } else if (code == READY) {
        b_kind = 2;
    } else {
        b_first = -right->done;
    }
    if (a_kind != b_kind) {
        return a_kind < b_kind;
    }
    if (a_first != b_first) {
        return a_first < b_first;
    }
    if (a_second != b_second) {
        return a_second < b_second;
    }
    return strcmp(left->vid, right->vid) < 0;
}

int ordered(const Store *store, Vehicle *out, int max) {
    int i = 1;
    int n = store->count;
    if (n > max) {
        n = max;
    }
    for (i = 0; i < n; i += 1) {
        out[i] = store->vehicles[i];
    }
    i = 1;
    while (i < n) {
        Vehicle key = out[i];
        int j = i - 1;
        while (j >= 0 && rank_less(&key, &out[j])) {
            out[j + 1] = out[j];
            j -= 1;
        }
        out[j + 1] = key;
        i += 1;
    }
    return n;
}

int top_rows(const Store *store, int limit, Vehicle *out, int max) {
    int n = ordered(store, out, max);
    if (n > limit) {
        n = limit;
    }
    return n;
}

void format_row(int position, const Vehicle *vehicle, char *buf, size_t cap) {
    snprintf(buf, cap, "%d %s %s %d %d", position, vehicle->vid,
             status_name(vehicle), vehicle->total_ms, vehicle->damage);
}

int do_rank(Store *store, const Tokens *tokens, Out *out) {
    int limit = CAPACITY;
    int n = 0;
    int i = 0;
    Vehicle rows[CAPACITY];
    char buf[OUT_WIDTH];
    out_reset(out);
    if (!parse_count(tokens, 1, 2)) {
        out_line(out, ERR_ARGS);
        return 0;
    }
    if (tokens->count == 2) {
        if (!parse_integer(tokens->word[1], &limit)) {
            out_line(out, ERR_NUM);
            return 0;
        }
        if (!in_range(limit, 1, CAPACITY)) {
            out_line(out, ERR_RANGE);
            return 0;
        }
    }
    n = top_rows(store, limit, rows, CAPACITY);
    snprintf(buf, sizeof(buf), "RANK %d", n);
    out_line(out, buf);
    for (i = 0; i < n; i += 1) {
        format_row(i + 1, &rows[i], buf, sizeof(buf));
        out_line(out, buf);
    }
    return 0;
}

int finished_rows(const Store *store, Vehicle *out, int max) {
    int n = ordered(store, out, max);
    int i = 0;
    int used = 0;
    while (i < n) {
        if (out[i].status == FINISHED) {
            out[used] = out[i];
            used += 1;
        }
        i += 1;
    }
    return used;
}

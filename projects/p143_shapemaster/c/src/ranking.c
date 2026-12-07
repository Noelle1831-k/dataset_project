#include "app.h"

int rank_compare(const void *a, const void *b) {
    const Shape *left = *(const Shape *const *)a;
    const Shape *right = *(const Shape *const *)b;
    long long area_left = shape_area(left);
    long long area_right = shape_area(right);
    if (area_left != area_right) {
        return area_left > area_right ? -1 : 1;
    }
    if (left->id < right->id) {
        return -1;
    }
    if (left->id > right->id) {
        return 1;
    }
    return 0;
}

void cmd_rank(State *st, const TokenList *args, char *out, size_t cap) {
    out[0] = '\0';
    if (args->count < 1 || args->count > 2) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    long long k = 0;
    if (!parse_int(args->items[0], &k)) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    if (k < 1 || k > 1000) {
        snprintf(out, cap, "ERR RANGE");
        return;
    }
    TokenList tail;
    tail.count = 0;
    if (args->count == 2) {
        tail.count = 1;
        strncpy(tail.items[0], args->items[1], MAX_TOKEN_LEN - 1);
        tail.items[0][MAX_TOKEN_LEN - 1] = '\0';
    }
    long long group = 0;
    const char *error = parse_group_arg(&tail, &group);
    if (error != NULL) {
        snprintf(out, cap, "ERR %s", error);
        return;
    }
    Shape **items = (Shape **)malloc(sizeof(Shape *) * (size_t)(st->table.count + 1));
    if (items == NULL) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    int count = 0;
    collect_shapes(st, group, items, &count);
    qsort(items, (size_t)count, sizeof(Shape *), rank_compare);
    long long limit = k < (long long)count ? k : (long long)count;
    char header[32];
    snprintf(header, sizeof(header), "RANK %lld", limit);
    size_t used = append_text(out, cap, 0, header);
    long long rank = 1;
    int idx = 0;
    while (idx < count) {
        if (rank > limit) {
            break;
        }
        char row[128];
        snprintf(row, sizeof(row), "\n%lld %lld %lld", rank, items[idx]->id,
                 shape_area(items[idx]));
        used = append_text(out, cap, used, row);
        rank += 1;
        idx += 1;
    }
    free(items);
}

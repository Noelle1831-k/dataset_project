#include "app.h"

int rank_value(const Clip *clip, const char *key, int cost) {
    if (strcmp(key, "dur") == 0) {
        return clip->dur;
    }
    if (strcmp(key, "tier") == 0) {
        return clip->tier;
    }
    if (strcmp(key, "trans") == 0) {
        return clip->trans;
    }
    if (strcmp(key, "cost") == 0) {
        return cost;
    }
    return 0;
}

int rank_ascending(const char *key) {
    return strcmp(key, "trans") == 0;
}

static int row_before(const RankRow *a, const RankRow *b, int asc) {
    if (a->value != b->value) {
        if (asc) {
            return a->value < b->value;
        }
        return a->value > b->value;
    }
    return strcmp(a->id, b->id) < 0;
}

void cmd_rank(const Store *st, char **args, int argc, char *out) {
    RankRow rows[MAX_CLIPS];
    int rows_n = 0;
    int limit = 0;
    int asc = 0;
    int used = 0;
    int k = 0;
    if (argc != 2) {
        set_err(out, "ARGS");
        return;
    }
    if (!parse_uint(args[0], 0, 1000, &k)) {
        set_err(out, "NUM");
        return;
    }
    if (strcmp(args[1], "dur") != 0 && strcmp(args[1], "tier") != 0) {
        if (strcmp(args[1], "trans") != 0 && strcmp(args[1], "cost") != 0) {
            set_err(out, "DOMAIN");
            return;
        }
    }
    for (int pos = 0; pos < st->count; pos += 1) {
        snprintf(rows[rows_n].id, MAX_ID, "%s", st->clips[pos].id);
        rows[rows_n].value = rank_value(&st->clips[pos], args[1], cost_at(st, pos));
        rows_n += 1;
    }
    asc = rank_ascending(args[1]);
    for (int i = 1; i < rows_n; i += 1) {
        RankRow key = rows[i];
        int j = i - 1;
        while (j >= 0 && !row_before(&rows[j], &key, asc)) {
            rows[j + 1] = rows[j];
            j -= 1;
        }
        rows[j + 1] = key;
    }
    limit = k;
    if (limit > rows_n) {
        limit = rows_n;
    }
    used = snprintf(out, OUT_SIZE, "OK %d", limit);
    for (int i = 0; i < limit; i += 1) {
        if (used < 0 || used >= OUT_SIZE) {
            break;
        }
        used += snprintf(out + used, (size_t)(OUT_SIZE - used), " %s:%d", rows[i].id, rows[i].value);
    }
}

void best_cost_id(const Store *st, char *out, int cap) {
    int best_val = -1;
    char best[MAX_ID];
    snprintf(best, MAX_ID, "-");
    for (int pos = 0; pos < st->count; pos += 1) {
        int val = cost_at(st, pos);
        if (val > best_val) {
            best_val = val;
            snprintf(best, MAX_ID, "%s", st->clips[pos].id);
        } else if (val == best_val && strcmp(best, "-") != 0) {
            if (strcmp(st->clips[pos].id, best) < 0) {
                snprintf(best, MAX_ID, "%s", st->clips[pos].id);
            }
        }
    }
    snprintf(out, (size_t)cap, "%s", best);
}

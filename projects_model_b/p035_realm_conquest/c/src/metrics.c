#include "common.h"

typedef struct {
    const Realm *realm;
    int64_t score;
} ScoreRow;

typedef struct {
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t outliers;
} Stats;

static int compare_scores(const void *left_ptr, const void *right_ptr) {
    const ScoreRow *left = (const ScoreRow *)left_ptr;
    const ScoreRow *right = (const ScoreRow *)right_ptr;
    if (left->score != right->score) {
        return left->score > right->score ? -1 : 1;
    }
    if (left->realm->gold != right->realm->gold) {
        return left->realm->gold > right->realm->gold ? -1 : 1;
    }
    return strcmp(left->realm->name, right->realm->name);
}

static int compare_ints(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left < right) return -1;
    return left > right ? 1 : 0;
}

static Stats summarise(const int64_t *values, int count) {
    Stats stats;
    memset(&stats, 0, sizeof(stats));
    if (count == 0) {
        return stats;
    }
    int64_t *ordered = malloc((size_t)count * sizeof(int64_t));
    if (ordered == NULL) {
        return stats;
    }
    memcpy(ordered, values, (size_t)count * sizeof(int64_t));
    qsort(ordered, (size_t)count, sizeof(int64_t), compare_ints);
    int64_t total = 0;
    int index = 0;
    while (index < count) {
        total += ordered[index];
        ++index;
    }
    stats.mean = total / count;
    stats.median = ordered[(count - 1) / 2];
    index = 9 * count / 10;
    if (index >= count) {
        index = count - 1;
    }
    stats.p90 = ordered[index];
    index = 0;
    while (index < count) {
        if (ordered[index] > stats.mean * 2) {
            ++stats.outliers;
        }
        ++index;
    }
    free(ordered);
    return stats;
}

void met_report(const Registry *reg, const Pair *args, int nargs,
                char *out, size_t cap) {
    static const char *const fields[] = {"top"};
    if (!lex_accept(args, nargs, fields, 1, NULL, 0)) {
        snprintf(out, cap, "ERR BAD_ARGS");
        return;
    }
    int64_t top = 3;
    int at = lex_find(args, nargs, "top");
    if (at >= 0 && !lex_parse_int(args[at].value, &top)) {
        snprintf(out, cap, "ERR BAD_ARGS");
        return;
    }
    if (top < 1 || top > 8) {
        snprintf(out, cap, "ERR BAD_ARGS");
        return;
    }
    if (reg->realm_count == 0) {
        snprintf(out, cap, "ERR EMPTY");
        return;
    }
    ScoreRow scored[MAX_REALMS];
    int64_t values[MAX_REALMS];
    int index = 0;
    while (index < reg->realm_count) {
        const Realm *realm = &reg->realms[index];
        int64_t score = dom_realm_score(realm, reg_living_troops(reg, realm->name));
        scored[index].realm = realm;
        scored[index].score = score;
        values[index] = score;
        ++index;
    }
    Stats stats = summarise(values, reg->realm_count);
    qsort(scored, (size_t)reg->realm_count, sizeof(ScoreRow), compare_scores);
    char rows[4096];
    size_t used = 0;
    rows[0] = '\0';
    int shown = reg->realm_count < (int)top ? reg->realm_count : (int)top;
    index = 0;
    while (index < shown) {
        const Realm *realm = scored[index].realm;
        if (used > 0) {
            rows[used++] = ';';
            rows[used] = '\0';
        }
        snprintf(rows + used, sizeof(rows) - used, "%s:%lld:%lld:%lld:%s",
                 realm->name, (long long)scored[index].score,
                 (long long)realm->gold, (long long)realm->food, realm->status);
        used = strlen(rows);
        ++index;
    }
    snprintf(out, cap,
             "OK REPORT realms=%d armies=%d mean=%lld median=%lld p90=%lld "
             "outliers=%lld rows=%s",
             reg->realm_count, reg->army_count, (long long)stats.mean,
             (long long)stats.median, (long long)stats.p90,
             (long long)stats.outliers, rows);
}

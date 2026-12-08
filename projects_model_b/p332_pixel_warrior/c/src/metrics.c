#include "common.h"

void out_init(Output *out) {
    out->count = 0;
}

void out_add(Output *out, const char *fmt, ...) {
    va_list ap;
    if (out->count >= MAX_OUT) {
        return;
    }
    va_start(ap, fmt);
    vsnprintf(out->lines[out->count], LINE_LEN, fmt, ap);
    va_end(ap);
    out->count += 1;
}

void out_error(Output *out, const char *code) {
    out_add(out, "ERR %s", code);
}

static int met_compare(const void *left, const void *right) {
    const int64_t a = *(const int64_t *)left;
    const int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

int64_t met_mean(const int64_t *values, int count) {
    int64_t total = 0;
    if (count <= 0) {
        return 0;
    }
    for (int i = 0; i < count; i += 1) {
        total += values[i];
    }
    return total / count;
}

int64_t met_median(const int64_t *values, int count) {
    int64_t ordered[MAX_ENEMIES];
    if (count <= 0) {
        return 0;
    }
    memcpy(ordered, values, sizeof(int64_t) * (size_t)count);
    qsort(ordered, (size_t)count, sizeof(int64_t), met_compare);
    if (count % 2 == 1) {
        return ordered[count / 2];
    }
    return (ordered[count / 2 - 1] + ordered[count / 2]) / 2;
}

int64_t met_p90(const int64_t *values, int count) {
    int64_t ordered[MAX_ENEMIES];
    int64_t index = 0;
    if (count <= 0) {
        return 0;
    }
    memcpy(ordered, values, sizeof(int64_t) * (size_t)count);
    qsort(ordered, (size_t)count, sizeof(int64_t), met_compare);
    index = (9 * (int64_t)count + 9) / 10 - 1;
    if (index < 0) {
        index = 0;
    }
    if (index >= (int64_t)count) {
        index = (int64_t)count - 1;
    }
    return ordered[index];
}

void met_report(const OperationEngine *eng, const Enemy **ranked, int ranked_count, Output *out) {
    int64_t hp_values[MAX_ENEMIES];
    int hp_count = 0;
    for (int i = 0; i < eng->registry.count; i += 1) {
        if (eng->registry.items[i].alive) {
            hp_values[hp_count] = eng->registry.items[i].hp;
            hp_count += 1;
        }
    }
    out_add(out, "REPORT score=%" PRId64 " kills=%" PRId64 " turn=%" PRId64
            " alive=%d total=%d weapon=%s level=%" PRId64,
            eng->state.score, eng->state.kills, eng->state.turn,
            reg_alive_count(&eng->registry), eng->registry.count,
            eng->state.weapon, eng->state.level);
    out_add(out, "STATS hp_mean=%" PRId64 " hp_median=%" PRId64 " hp_p90=%" PRId64,
            met_mean(hp_values, hp_count), met_median(hp_values, hp_count),
            met_p90(hp_values, hp_count));
    for (int r = 0; r < ranked_count; r += 1) {
        out_add(out, "TOP rank=%d id=%" PRId64 " dmg=%" PRId64,
                r + 1, ranked[r]->id, ranked[r]->damage);
    }
}

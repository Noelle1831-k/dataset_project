#include "app.h"

static bool buffer_reserve(Buffer *buf, size_t need) {
    if (need <= buf->cap) {
        return true;
    }
    size_t next = buf->cap == 0 ? 64 : buf->cap;
    while (next < need) {
        next *= 2;
    }
    char *grown = (char *)realloc(buf->data, next);
    if (grown == NULL) {
        return false;
    }
    buf->data = grown;
    buf->cap = next;
    return true;
}

void buffer_init(Buffer *buf) {
    buf->data = NULL;
    buf->len = 0;
    buf->cap = 0;
}

void buffer_append(Buffer *buf, const char *text) {
    size_t add = strlen(text);
    if (!buffer_reserve(buf, buf->len + add + 1)) {
        return;
    }
    memcpy(buf->data + buf->len, text, add);
    buf->len += add;
    buf->data[buf->len] = '\0';
}

void buffer_appendf(Buffer *buf, const char *fmt, ...) {
    char temp[256];
    va_list marker;
    va_start(marker, fmt);
    vsnprintf(temp, sizeof(temp), fmt, marker);
    va_end(marker);
    buffer_append(buf, temp);
}

void buffer_free(Buffer *buf) {
    free(buf->data);
    buf->data = NULL;
    buf->len = 0;
    buf->cap = 0;
}

static void score_bounds(const Garage *garage, long long *best,
                         long long *worst) {
    *best = 0;
    *worst = 0;
    if (garage->race_count == 0) {
        return;
    }
    *best = garage->races[0].score;
    *worst = garage->races[0].score;
    size_t i = 0;
    while (i < garage->race_count) {
        long long value = garage->races[i].score;
        if (value > *best) {
            *best = value;
        }
        if (value < *worst) {
            *worst = value;
        }
        i += 1;
    }
}

static long long score_mean(const Garage *garage, long long total) {
    if (garage->race_count == 0) {
        return 0;
    }
    return total / (long long)garage->race_count;
}

void cmd_stats(Garage *garage, const ArgList *args, Buffer *out) {
    if (args->count != 0) {
        buffer_append(out, "ERR BAD_ARG");
        return;
    }
    long long cars = 0;
    long long races = 0;
    long long upgrades = 0;
    long long feats = 0;
    garage_totals(garage, &cars, &races, &upgrades, &feats);
    long long best = 0;
    long long worst = 0;
    score_bounds(garage, &best, &worst);
    long long total = 0;
    size_t i = 0;
    while (i < garage->race_count) {
        total += garage->races[i].score;
        i += 1;
    }
    long long mean = score_mean(garage, total);
    buffer_appendf(out,
                   "STATS cars=%lld races=%lld best=%lld worst=%lld mean=%lld "
                   "upgrades=%lld feats=%lld",
                   cars, races, best, worst, mean, upgrades, feats);
}

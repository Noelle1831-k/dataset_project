#include "common.h"

#include <stdarg.h>

void out_init(OutLines *out) {
    memset(out, 0, sizeof *out);
}

void out_free(OutLines *out) {
    size_t i;
    for (i = 0; i < out->count; ++i) {
        free(out->lines[i]);
    }
    free(out->lines);
    memset(out, 0, sizeof *out);
}

bool out_push(OutLines *out, const char *fmt, ...) {
    char buffer[512];
    char *copy;
    va_list ap;
    int written;
    va_start(ap, fmt);
    written = vsnprintf(buffer, sizeof buffer, fmt, ap);
    va_end(ap);
    if (written < 0) {
        return false;
    }
    if (out->count == out->cap) {
        size_t next_cap = out->cap == 0 ? 8 : out->cap * 2;
        char **next = (char **)realloc(out->lines, next_cap * sizeof(char *));
        if (next == NULL) {
            return false;
        }
        out->lines = next;
        out->cap = next_cap;
    }
    copy = (char *)malloc(strlen(buffer) + 1);
    if (copy == NULL) {
        return false;
    }
    strcpy(copy, buffer);
    out->lines[out->count] = copy;
    out->count += 1;
    return true;
}

void met_compute(const Entity *entities, size_t n, int64_t total, Stats *stats) {
    Entity *asc;
    size_t i;
    size_t j;
    int64_t distinct = 0;
    memset(stats, 0, sizeof *stats);
    stats->count = (int64_t)n;
    stats->total = total;
    if (n == 0) {
        return;
    }
    stats->mean = total / (int64_t)n;
    asc = (Entity *)malloc(n * sizeof(Entity));
    if (asc == NULL) {
        return;
    }
    memcpy(asc, entities, n * sizeof(Entity));
    for (i = 1; i < n; ++i) {
        Entity key = asc[i];
        j = i;
        while (j > 0 && (asc[j - 1].bytes > key.bytes
                         || (asc[j - 1].bytes == key.bytes
                             && strcmp(asc[j - 1].id, key.id) > 0))) {
            asc[j] = asc[j - 1];
            j -= 1;
        }
        asc[j] = key;
    }
    if (n % 2 == 1) {
        stats->median = asc[n / 2].bytes;
    } else {
        stats->median = (asc[n / 2 - 1].bytes + asc[n / 2].bytes) / 2;
    }
    stats->p90 = asc[(n - 1) * 90 / 100].bytes;
    stats->max = asc[n - 1].bytes;
    stats->min = asc[0].bytes;
    for (i = 0; i < n; ++i) {
        if (entities[i].bytes > 2 * stats->mean) {
            stats->outliers += 1;
        }
    }
    for (i = 0; i < n; ++i) {
        bool seen = false;
        for (j = 0; j < i; ++j) {
            if (strcmp(entities[i].tier, entities[j].tier) == 0) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            distinct += 1;
        }
    }
    stats->tiers = distinct;
    free(asc);
}

typedef struct {
    char name[LEX_TIER_MAX + 1];
    int64_t bytes;
    int64_t count;
} TierBucket;

bool met_report(const Registry *reg, OutLines *out) {
    Entity *anc = NULL;
    size_t n = 0;
    Stats stats;
    TierBucket buckets[MAX_ENTITIES];
    size_t bucket_n = 0;
    size_t i;
    srch_ancestors(reg, &anc, &n);
    met_compute(anc, n, reg_total(reg), &stats);
    (void)out_push(out,
                   "OK REPORT count=%" PRId64 " total=%" PRId64 " mean=%" PRId64
                   " median=%" PRId64 " p90=%" PRId64 " max=%" PRId64
                   " min=%" PRId64 " outliers=%" PRId64 " tiers=%" PRId64
                   " pressure=%s",
                   stats.count, stats.total, stats.mean, stats.median,
                   stats.p90, stats.max, stats.min, stats.outliers,
                   stats.tiers, ops_pressure(reg_total(reg)));
    for (i = 0; i < reg->count; ++i) {
        size_t k;
        bool found = false;
        for (k = 0; k < bucket_n; ++k) {
            if (strcmp(buckets[k].name, reg->items[i].tier) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            k = bucket_n;
            bucket_n += 1;
            memset(&buckets[k], 0, sizeof buckets[k]);
            snprintf(buckets[k].name, sizeof buckets[k].name, "%s", reg->items[i].tier);
        }
        buckets[k].bytes += reg->items[i].bytes;
        buckets[k].count += 1;
    }
    for (i = 1; i < bucket_n; ++i) {
        TierBucket key = buckets[i];
        size_t j = i;
        while (j > 0 && (buckets[j - 1].bytes < key.bytes
                         || (buckets[j - 1].bytes == key.bytes
                             && strcmp(buckets[j - 1].name, key.name) > 0))) {
            buckets[j] = buckets[j - 1];
            j -= 1;
        }
        buckets[j] = key;
    }
    for (i = 0; i < bucket_n; ++i) {
        (void)out_push(out, "TIER bytes=%" PRId64 " count=%" PRId64 " name=%s",
                       buckets[i].bytes, buckets[i].count, buckets[i].name);
    }
    for (i = 0; i < n && i < 3; ++i) {
        (void)out_push(out, "TOP rank=%zu id=%s bytes=%" PRId64,
                       i + 1, anc[i].id, anc[i].bytes);
    }
    free(anc);
    return true;
}

bool met_filter(const Registry *reg, const Args *args, OutLines *out, CliError *err) {
    FilterResult result;
    size_t i;
    memset(&result, 0, sizeof result);
    if (!srch_filter(reg, args, &result, err)) {
        return false;
    }
    (void)out_push(out, "OK FILTER count=%" PRId64 " total=%" PRId64 " shown=%zu",
                   result.count, result.total, result.shown);
    for (i = 0; i < result.shown; ++i) {
        const Entity *entity = &result.rows[i];
        (void)out_push(out,
                       "ROW rank=%" PRId64 " id=%s path=%s tier=%s bytes=%" PRId64
                       " files=%" PRId64 " depth=%" PRId64 " status=%s",
                       result.ranks[i], entity->id, entity->path, entity->tier,
                       entity->bytes, entity->files, entity->depth, entity->status);
    }
    free(result.rows);
    free(result.ranks);
    return true;
}

bool met_inspect(Registry *reg, const char *id, char *out, size_t cap, CliError *err) {
    Entity *entity = NULL;
    int64_t rank = 0;
    int64_t of = 0;
    if (!reg_require(reg, id, &entity, err)) {
        return false;
    }
    if (!srch_rank(reg, id, &rank, &of, err)) {
        return false;
    }
    snprintf(out, cap,
             "OK INSPECT id=%s path=%s tier=%s bytes=%" PRId64 " files=%" PRId64
             " depth=%" PRId64 " status=%s rank=%" PRId64 " of=%" PRId64
             " share_bp=%" PRId64,
             entity->id, entity->path, entity->tier, entity->bytes,
             entity->files, entity->depth, entity->status, rank, of,
             dom_share_bp(entity->bytes, reg_total(reg)));
    return true;
}

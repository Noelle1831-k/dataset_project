#include "common.h"

void out_init(OutBuf *out)
{
    out->len = 0;
    out->data[0] = '\0';
}

void out_add(OutBuf *out, const char *format, ...)
{
    if (out->len >= OUT_SIZE - 1) return;
    size_t room = OUT_SIZE - out->len;
    va_list args;
    va_start(args, format);
    int written = vsnprintf(out->data + out->len, room, format, args);
    va_end(args);
    if (written < 0) return;
    size_t added = (size_t)written;
    if (added >= room) added = room - 1;
    out->len += added;
}

static int cmp_i64(const void *left_ptr, const void *right_ptr)
{
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left < right) return -1;
    if (left > right) return 1;
    return 0;
}

void met_summarize(const int64_t *values, int count, Stats *stats)
{
    memset(stats, 0, sizeof(*stats));
    stats->n = count;
    if (count == 0) return;
    int64_t *ordered = malloc((size_t)count * sizeof(int64_t));
    if (ordered == NULL) return;
    memcpy(ordered, values, (size_t)count * sizeof(int64_t));
    qsort(ordered, (size_t)count, sizeof(int64_t), cmp_i64);
    stats->best = ordered[0];
    int64_t total = 0;
    for (int i = 0; i < count; ++i) total += ordered[i];
    stats->mean = total / count;
    int middle = count / 2;
    if (count % 2 == 1) {
        stats->median = ordered[middle];
    } else {
        stats->median = (ordered[middle - 1] + ordered[middle]) / 2;
    }
    int64_t p90_index = (stats->n * 90 + 99) / 100 - 1;
    if (p90_index < 0) p90_index = 0;
    stats->p90 = ordered[p90_index];
    stats->spread = ordered[count - 1] - stats->best;
    int64_t cutoff = stats->median > stats->best
        ? stats->median + 2 * (stats->median - stats->best) : stats->median;
    for (int i = 0; i < count; ++i) {
        if (ordered[i] > cutoff) stats->outliers += 1;
    }
    free(ordered);
}

void met_report(Registry *reg, const Vehicle *car, OutBuf *out)
{
    int attempts = reg_attempts_for(reg, car->id);
    int finishes = reg_status_for(reg, car->id, "finished");
    int dnfs = reg_status_for(reg, car->id, "dnf");
    int64_t *values = malloc((size_t)(attempts > 0 ? attempts : 1) * sizeof(int64_t));
    int count = 0;
    if (values != NULL) {
        for (int i = 0; i < reg->rcount; ++i) {
            if (strcmp(reg->results[i].id, car->id) == 0
                && strcmp(reg->results[i].status, "finished") == 0) {
                values[count++] = reg->results[i].time_ms;
            }
        }
    }
    Stats stats;
    met_summarize(values == NULL ? NULL : values, count, &stats);
    out_add(out, "REPORT id=%s name=%s class=%s grip=%" PRId64 " power=%" PRId64
            " mass=%" PRId64 " durability=%" PRId64 " tunes=%" PRId64 "\n",
            car->id, car->name, car->klass, car->grip, car->power,
            car->mass, car->durability, car->tunes);
    out_add(out, "STATS id=%s attempts=%d finishes=%d dnfs=%d best_ms=%" PRId64
            " mean_ms=%" PRId64 " median_ms=%" PRId64 " p90_ms=%" PRId64
            " spread_ms=%" PRId64 " outliers=%" PRId64 "\n",
            car->id, attempts, finishes, dnfs, stats.best, stats.mean,
            stats.median, stats.p90, stats.spread, stats.outliers);
    free(values);
}

#include "app.h"

typedef struct {
    int total;
    int pending;
    int done;
    long long done_pixels;
    long long done_bytes;
    long long source_total;
    long long saved;
    long long avg_bp;
    int best_id;
} Stats;

static void collect_stats(const State *state, Stats *stats) {
    int index = 0;
    long long best_value = 0;
    memset(stats, 0, sizeof(Stats));
    stats->total = state->table.count;
    for (index = 0; index < state->table.count; index += 1) {
        const Image *item = table_at_const(&state->table, index);
        if (strcmp(item->status, "PENDING") == 0) {
            stats->pending += 1;
            continue;
        }
        stats->done += 1;
        stats->done_pixels += (long long)item->out_w * item->out_h;
        stats->done_bytes += item->out_bytes;
        stats->source_total += image_source_bytes(item);
        if (stats->best_id == 0 || item->saved > best_value ||
            (item->saved == best_value && item->image_id < stats->best_id)) {
            stats->best_id = item->image_id;
            best_value = item->saved;
        }
    }
    stats->saved = stats->source_total - stats->done_bytes;
    if (stats->source_total > 0) {
        stats->avg_bp = stats->done_bytes * 10000 / stats->source_total;
    }
}

void analytics_print(const State *state) {
    Stats stats;
    collect_stats(state, &stats);
    printf("STATS total=%d pending=%d done=%d done_pixels=%lld "
           "done_bytes=%lld source_bytes=%lld saved=%lld avg_bp=%lld "
           "best_id=%d\n",
           stats.total, stats.pending, stats.done, stats.done_pixels,
           stats.done_bytes, stats.source_total, stats.saved,
           stats.avg_bp, stats.best_id);
}

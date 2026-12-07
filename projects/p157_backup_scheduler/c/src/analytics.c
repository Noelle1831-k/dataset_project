#include "app.h"

Stats compute_stats(Store *store) {
    Stats stats;
    stats.count = store->count;
    stats.enabled = 0;
    stats.total_size = 0;
    stats.average = 0;
    stats.local = 0;
    stats.external = 0;
    stats.cloud = 0;
    for (int i = 0; i < store->count; i += 1) {
        Job *job = &store->jobs[i];
        stats.total_size += job->size;
        if (job->enabled == 1) {
            stats.enabled += 1;
        }
        if (strcmp(job->dest, "LOCAL") == 0) {
            stats.local += job->size;
        } else if (strcmp(job->dest, "EXTERNAL") == 0) {
            stats.external += job->size;
        } else {
            stats.cloud += job->size;
        }
    }
    if (stats.count > 0) {
        stats.average = stats.total_size / stats.count;
    }
    return stats;
}

void stats_print(const Stats *stats) {
    printf("STATS %d %d %d %d %d %d %d\n", stats->count, stats->enabled,
           stats->total_size, stats->average, stats->local,
           stats->external, stats->cloud);
}

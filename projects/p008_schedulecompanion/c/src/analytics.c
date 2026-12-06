#include "app.h"

int average_hundredths(int total, int count) {
    if (count <= 0) {
        return 0;
    }
    return (total * 100 + count / 2) / count;
}

void format_average(int total, int count, char *buffer, int size) {
    int value = average_hundredths(total, count);
    snprintf(buffer, (size_t)size, "%d.%02d", value / 100, value % 100);
}

void load_buckets(const Task *tasks, int count, int *buckets) {
    int i;
    for (i = 0; i < BUCKETS; i++) {
        buckets[i] = 0;
    }
    for (i = 0; i < count; i++) {
        int index;
        if (tasks[i].slot <= 0) {
            continue;
        }
        index = tasks[i].slot / BUCKET;
        if (index >= BUCKETS) {
            index = BUCKETS - 1;
        }
        buckets[index]++;
    }
}

void busiest_bucket(const int *buckets, int *minute, int *best) {
    int index = -1;
    int i;
    *best = 0;
    for (i = 0; i < BUCKETS; i++) {
        if (buckets[i] > *best) {
            *best = buckets[i];
            index = i;
        }
    }
    *minute = index >= 0 ? index * BUCKET : 0;
}

void cmd_stats(const Store *store, const TokenList *tokens) {
    int counts[4] = {0, 0, 0, 0};
    int total_priority = 0;
    int total_progress = 0;
    int total_duration = 0;
    int allocated = 0;
    char priority_text[32];
    char progress_text[32];
    int i;
    if (tokens->count != 1) {
        printf("ERR ARGS\n");
        return;
    }
    for (i = 0; i < store->count; i++) {
        const Task *task = &store->tasks[i];
        total_priority += task->priority;
        total_progress += task->progress;
        total_duration += task->duration;
        counts[task_status(task)]++;
        if (task->slot > 0) {
            allocated++;
        }
    }
    format_average(total_priority, store->count, priority_text, (int)sizeof(priority_text));
    format_average(total_progress, store->count, progress_text, (int)sizeof(progress_text));
    printf("STATS %d %s %s %d %d\n", store->count, priority_text, progress_text,
           total_duration, allocated);
    printf("S plan=%d active=%d progressing=%d done=%d\n",
           counts[0], counts[1], counts[2], counts[3]);
}

void cmd_report(const Store *store, const TokenList *tokens) {
    int buckets[BUCKETS];
    int minute = 0;
    int best = 0;
    int i;
    if (tokens->count != 1) {
        printf("ERR ARGS\n");
        return;
    }
    load_buckets(store->tasks, store->count, buckets);
    printf("REPORT %d\n", BUCKETS);
    for (i = 0; i < BUCKETS; i++) {
        printf("LOAD %d %d\n", i * BUCKET, buckets[i]);
    }
    busiest_bucket(buckets, &minute, &best);
    printf("BUSIEST %d %d\n", minute, best);
}

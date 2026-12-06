#include "app.h"

#include <stddef.h>
#include <stdio.h>
#include <string.h>

static int rating(const Store *store, int total, int done) {
    if (total == 0) {
        return 0;
    }
    long long weight_total = 0;
    long long weight_done = 0;
    int index = 0;
    while (index < store->task_count) {
        const Task *task = &store->tasks[index];
        long long weight = (long long)task->priority * task->duration;
        weight_total += weight;
        if (task->status == STATUS_DONE) {
            weight_done += weight;
        }
        index += 1;
    }
    long long ratio = ((long long)done * 100) / total;
    long long weighted = 0;
    if (weight_total > 0) {
        weighted = (weight_done * 100) / weight_total;
    }
    long long score = (ratio + weighted) / 2;
    if (score < 0) {
        return 0;
    }
    if (score > 100) {
        return 100;
    }
    return (int)score;
}

const char *stats_report(const Store *store) {
    int done = 0;
    int active = 0;
    int pending = 0;
    int blocked = 0;
    int index = 0;
    while (index < store->task_count) {
        const Task *task = &store->tasks[index];
        if (task->status == STATUS_DONE) {
            done += 1;
        } else if (task->status == STATUS_ACTIVE) {
            active += 1;
        } else {
            pending += 1;
            if (!store_dep_done(store, task)) {
                blocked += 1;
            }
        }
        index += 1;
    }
    int score = rating(store, store->task_count, done);
    printf("STATS budget=%lld spent=%lld day=%lld tasks=%d done=%d active=%d pending=%d blocked=%d members=%d rating=%d\n",
           store->budget, store->spent, store->day, store->task_count, done, active,
           pending, blocked, store->member_count, score);
    return NULL;
}

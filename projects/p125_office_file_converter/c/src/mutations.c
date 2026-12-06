#include "app.h"

int cmd_add(Store *store, History *history, char **args, int nargs, const char **err) {
    char src[8];
    char dst[8];
    long long nbytes = 0;
    long long pages = 0;
    Job job;
    if (expect_args(nargs, 5, err) != 0) {
        return -1;
    }
    if (validate_id(args[0], err) != 0) {
        return -1;
    }
    if (resolve_conversion(args[1], args[2], src, dst, err) != 0) {
        return -1;
    }
    if (parse_int_token(args[3], 1, MAX_BYTES, &nbytes, err) != 0) {
        return -1;
    }
    if (parse_int_token(args[4], 1, MAX_PAGES, &pages, err) != 0) {
        return -1;
    }
    if (store_find(store, args[0]) != NULL) {
        *err = "DUP";
        return -1;
    }
    memset(&job, 0, sizeof(Job));
    snprintf(job.id, sizeof(job.id), "%s", args[0]);
    snprintf(job.src, sizeof(job.src), "%s", src);
    snprintf(job.dst, sizeof(job.dst), "%s", dst);
    snprintf(job.status, sizeof(job.status), "%s", "PENDING");
    job.bytes = nbytes;
    job.pages = pages;
    job.priority = DEFAULT_PRIORITY;
    job.cost = 0;
    job.quality = 0;
    job.used = 1;
    store_put(store, &job);
    history_push(history, "ADD", job.id, 0, NULL);
    printf("OK ADD %s PENDING\n", job.id);
    return 0;
}

int cmd_set(Store *store, History *history, char **args, int nargs, const char **err) {
    Job *job = NULL;
    Job snap;
    long long priority = 0;
    if (expect_args(nargs, 2, err) != 0) {
        return -1;
    }
    if (validate_id(args[0], err) != 0) {
        return -1;
    }
    if (parse_int_token(args[1], 0, 100, &priority, err) != 0) {
        return -1;
    }
    job = store_must_get(store, args[0], err);
    if (job == NULL) {
        return -1;
    }
    memset(&snap, 0, sizeof(Job));
    store_snapshot(store, args[0], &snap);
    job->priority = priority;
    history_push(history, "SET", job->id, 1, &snap);
    printf("OK SET %s %lld\n", job->id, priority);
    return 0;
}

int cmd_run(Store *store, History *history, char **args, int nargs, const char **err) {
    Job *job = NULL;
    Job snap;
    long long cost = 0;
    long long quality = 0;
    if (expect_args(nargs, 1, err) != 0) {
        return -1;
    }
    if (validate_id(args[0], err) != 0) {
        return -1;
    }
    job = store_must_get(store, args[0], err);
    if (job == NULL) {
        return -1;
    }
    if (strcmp(job->status, "DONE") == 0) {
        *err = "STATE";
        return -1;
    }
    memset(&snap, 0, sizeof(Job));
    store_snapshot(store, args[0], &snap);
    cost = cost_of(job->src, job->dst, job->bytes, job->pages);
    quality = quality_of(job->dst, job->bytes);
    snprintf(job->status, sizeof(job->status), "%s", "DONE");
    job->cost = cost;
    job->quality = quality;
    history_push(history, "RUN", job->id, 1, &snap);
    printf("OK RUN %s %lld %lld\n", job->id, cost, quality);
    return 0;
}

int cmd_del(Store *store, History *history, char **args, int nargs, const char **err) {
    Job *job = NULL;
    Job snap;
    if (expect_args(nargs, 1, err) != 0) {
        return -1;
    }
    if (validate_id(args[0], err) != 0) {
        return -1;
    }
    job = store_must_get(store, args[0], err);
    if (job == NULL) {
        return -1;
    }
    memset(&snap, 0, sizeof(Job));
    store_snapshot(store, args[0], &snap);
    store_drop(store, args[0]);
    history_push(history, "DEL", snap.id, 1, &snap);
    printf("OK DEL %s\n", snap.id);
    return 0;
}

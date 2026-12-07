#include "app.h"

static int rank_compare(const void *left, const void *right) {
    Job *a = *(Job **)left;
    Job *b = *(Job **)right;
    if (a->priority != b->priority) {
        return b->priority - a->priority;
    }
    if (a->size != b->size) {
        return b->size - a->size;
    }
    return a->id - b->id;
}

static int plan_compare(const void *left, const void *right) {
    Job *a = *(Job **)left;
    Job *b = *(Job **)right;
    if (a->priority != b->priority) {
        return b->priority - a->priority;
    }
    if (a->size != b->size) {
        return a->size - b->size;
    }
    return a->id - b->id;
}

int rank_jobs(Store *store, const char *raw, Job **out, int max_out,
              int *out_count, char *err) {
    int k;
    int count;
    if (!parse_int_token(raw, 1, 1000000, &k, err)) {
        return 0;
    }
    count = store->count;
    for (int i = 0; i < count; i += 1) {
        out[i] = &store->jobs[i];
    }
    qsort(out, (size_t)count, sizeof(Job *), rank_compare);
    if (k < count) {
        count = k;
    }
    if (count > max_out) {
        count = max_out;
    }
    *out_count = count;
    err[0] = '\0';
    return 1;
}

int is_due(const Job *job, int day) {
    int age;
    if (job->last_day < 0) {
        return 1;
    }
    if (day < job->last_day) {
        return 0;
    }
    age = day - job->last_day;
    if (strcmp(job->freq, "DAILY") == 0) {
        return age >= 1;
    }
    if (strcmp(job->freq, "WEEKLY") == 0) {
        return age >= 7;
    }
    return age >= 30;
}

Job **due_jobs(Store *store, int day, int *count) {
    Job **selected;
    int matched = 0;
    if (store->count == 0) {
        *count = 0;
        return NULL;
    }
    selected = (Job **)malloc((size_t)store->count * sizeof(Job *));
    if (selected == NULL) {
        *count = 0;
        return NULL;
    }
    for (int i = 0; i < store->count; i += 1) {
        Job *job = &store->jobs[i];
        if (job->enabled == 1 && is_due(job, day)) {
            selected[matched] = job;
            matched += 1;
        }
    }
    qsort(selected, (size_t)matched, sizeof(Job *), plan_compare);
    *count = matched;
    return selected;
}

void ranking_print(Job **jobs, int count) {
    printf("RANK %d\n", count);
    for (int i = 0; i < count; i += 1) {
        Job *job = jobs[i];
        printf("RANKED %d %d %s %d %d\n", i + 1, job->id, job->name,
               job->priority, job->size);
    }
}

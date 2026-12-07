#include "common.h"

static int64_t weight_of(const char *freq) {
    if (strcmp(freq, "daily") == 0) {
        return 30;
    }
    if (strcmp(freq, "weekly") == 0) {
        return 20;
    }
    if (strcmp(freq, "monthly") == 0) {
        return 10;
    }
    return -1;
}

StatusCode dom_check_freq(const char *freq) {
    if (weight_of(freq) < 0) {
        err_set("BAD_FREQ");
        return ST_BAD_ARG;
    }
    return ST_OK;
}

int64_t dom_freq_weight(const char *freq) {
    return weight_of(freq);
}

StatusCode dom_check_size(int64_t value) {
    if (value < 0 || value > 1000000) {
        err_set("BAD_SIZE");
        return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode dom_check_priority(int64_t value) {
    if (value < 0 || value > 100) {
        err_set("BAD_PRIORITY");
        return ST_BAD_ARG;
    }
    return ST_OK;
}

bool dom_valid_status(const char *status) {
    return strcmp(status, "READY") == 0 || strcmp(status, "DEGRADED") == 0 ||
           strcmp(status, "SUSPENDED") == 0;
}

int64_t dom_score(const Job *job) {
    return (job->size * dom_freq_weight(job->freq)) / 10 + job->priority * 100;
}

StatusCode dom_make_job(Job *job, const char *id, const char *src, const char *dest,
                        const char *freq, int64_t size, int64_t priority) {
    if (dom_check_freq(freq) != ST_OK || dom_check_size(size) != ST_OK ||
        dom_check_priority(priority) != ST_OK) {
        return ST_BAD_ARG;
    }
    memset(job, 0, sizeof(Job));
    snprintf(job->id, sizeof(job->id), "%s", id);
    snprintf(job->src, sizeof(job->src), "%s", src);
    snprintf(job->dest, sizeof(job->dest), "%s", dest);
    snprintf(job->freq, sizeof(job->freq), "%s", freq);
    job->size = size;
    job->priority = priority;
    snprintf(job->status, sizeof(job->status), "%s", "READY");
    snprintf(job->last, sizeof(job->last), "%s", "none");
    job->runs = 0;
    job->failures = 0;
    job->bytes = 0;
    return ST_OK;
}

void dom_settle(Job *job) {
    job->failures = 0;
    snprintf(job->status, sizeof(job->status), "%s", "READY");
}

void dom_bump(Job *job) {
    job->failures += 1;
    if (job->failures >= 3) {
        snprintf(job->status, sizeof(job->status), "%s", "SUSPENDED");
    } else {
        snprintf(job->status, sizeof(job->status), "%s", "DEGRADED");
    }
}

#include "common.h"

static const char *STATUS_NAMES[6] = {
    "PENDING", "ACTIVE", "BLOCKED", "REVIEW", "READY", "FINALIZED"
};

Job dom_make_job(const char *id, const char *lang, int64_t total, int64_t chars) {
    Job job;
    memset(&job, 0, sizeof(job));
    snprintf(job.id, sizeof(job.id), "%s", id);
    snprintf(job.lang, sizeof(job.lang), "%s", lang);
    job.total = total;
    job.chars = chars;
    snprintf(job.status, sizeof(job.status), "%s", STATUS_NAMES[0]);
    job.final_score = -1;
    return job;
}

Snapshot dom_snapshot(const Job *job) {
    Snapshot snapshot;
    snapshot.exists = true;
    snapshot.job = *job;
    return snapshot;
}

bool dom_valid_status(const char *status) {
    return dom_status_index(status) >= 0;
}

int dom_status_index(const char *status) {
    for (int index = 0; index < 6; index++) {
        if (strcmp(status, STATUS_NAMES[index]) == 0) {
            return index;
        }
    }
    return -1;
}

const char *dom_derive_status(int64_t translated, int64_t quality, int64_t total) {
    if (quality < 2500) {
        return STATUS_NAMES[2];
    }
    if (translated >= total && quality >= 8000) {
        return STATUS_NAMES[4];
    }
    if (translated >= total) {
        return STATUS_NAMES[3];
    }
    if (translated > 0) {
        return STATUS_NAMES[1];
    }
    return STATUS_NAMES[0];
}

int64_t dom_coverage_bps(const Job *job) {
    if (job->total <= 0) {
        return 0;
    }
    return job->translated * 10000 / job->total;
}

int64_t dom_projected_score(const Job *job) {
    int64_t efficiency = 10000 - (job->attempts - 1) * 400;
    if (efficiency < 0) {
        efficiency = 0;
    }
    return (job->quality * 6 + dom_coverage_bps(job) * 3 + efficiency) / 10;
}

int64_t dom_score_of(const Job *job) {
    return job->final_score >= 0 ? job->final_score : dom_projected_score(job);
}

void dom_progress_text(const Job *job, char *buffer, size_t size) {
    snprintf(buffer, size, "%" PRId64 "/%" PRId64, job->translated, job->total);
}

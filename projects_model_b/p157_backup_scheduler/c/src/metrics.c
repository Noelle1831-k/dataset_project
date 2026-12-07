#include "common.h"

void met_summarize(const Job *jobs, int count, Stats *stats) {
    int64_t values[MAX_JOBS];
    memset(stats, 0, sizeof(Stats));
    stats->n = (int64_t)count;
    if (count <= 0) {
        return;
    }
    if (count > MAX_JOBS) {
        count = MAX_JOBS;
        stats->n = (int64_t)count;
    }
    for (int index = 0; index < count; index++) {
        values[index] = jobs[index].size;
        stats->total += jobs[index].size;
    }
    for (int outer = 1; outer < count; outer++) {
        int64_t key = values[outer];
        int inner = outer - 1;
        while (inner >= 0 && values[inner] > key) {
            values[inner + 1] = values[inner];
            inner--;
        }
        values[inner + 1] = key;
    }
    stats->mean = stats->total / stats->n;
    int mid = count / 2;
    if (count % 2 == 1) {
        stats->median = values[mid];
    } else {
        stats->median = (values[mid - 1] + values[mid]) / 2;
    }
    int64_t index = ((stats->n - 1) * 95) / 100;
    stats->p95 = values[index];
    for (int scan = 0; scan < count; scan++) {
        if (values[scan] > stats->median * 2) {
            stats->outliers += 1;
        }
    }
}

int met_render_job(const Job *job, char *out, size_t cap) {
    return snprintf(out, cap, "JOB id=%s freq=%s dest=%s size=%" PRId64
                    " status=%s priority=%" PRId64,
                    job->id, job->freq, job->dest, job->size, job->status, job->priority);
}

int met_render_rank(int position, const Job *job, char *out, size_t cap) {
    return snprintf(out, cap, "RANK n=%d id=%s score=%" PRId64, position, job->id,
                    dom_score(job));
}

int met_render_inspect(const Job *job, char *out, size_t cap) {
    return snprintf(out, cap,
                    "INSPECT id=%s src=%s dest=%s freq=%s size=%" PRId64
                    " priority=%" PRId64 " status=%s runs=%" PRId64
                    " failures=%" PRId64 " bytes=%" PRId64 " score=%" PRId64,
                    job->id, job->src, job->dest, job->freq, job->size, job->priority,
                    job->status, job->runs, job->failures, job->bytes, dom_score(job));
}

int met_render_report_jobs(const Stats *stats, char *out, size_t cap) {
    return snprintf(out, cap, "REPORT jobs=%" PRId64, stats->n);
}

int met_render_report_status(const Registry *reg, char *out, size_t cap) {
    int64_t ready = 0;
    int64_t degraded = 0;
    int64_t suspended = 0;
    for (int index = 0; index < reg->count; index++) {
        const char *state = reg->jobs[index].status;
        if (strcmp(state, "READY") == 0) {
            ready += 1;
        } else if (strcmp(state, "DEGRADED") == 0) {
            degraded += 1;
        } else if (strcmp(state, "SUSPENDED") == 0) {
            suspended += 1;
        }
    }
    return snprintf(out, cap, "STATUS READY=%" PRId64 " DEGRADED=%" PRId64
                    " SUSPENDED=%" PRId64, ready, degraded, suspended);
}

int met_render_report_bytes(const Stats *stats, char *out, size_t cap) {
    return snprintf(out, cap, "BYTES total=%" PRId64, stats->total);
}

int met_render_report_sizes(const Stats *stats, char *out, size_t cap) {
    return snprintf(out, cap, "SIZE mean=%" PRId64 " median=%" PRId64 " p95=%" PRId64
                    " outliers=%" PRId64,
                    stats->mean, stats->median, stats->p95, stats->outliers);
}

int met_render_report_journal(const JournalLog *jrn, char *out, size_t cap) {
    return snprintf(out, cap, "JOURNAL depth=%d last=%s", jrn->depth, jrn_last(jrn));
}

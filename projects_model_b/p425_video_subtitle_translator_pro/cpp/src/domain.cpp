#include "common.hpp"

using namespace std;
using namespace engine;

Job engine::make_job(const string &id, const string &lang, i64 total, i64 chars) {
    Job job;
    job.id = id;
    job.lang = lang;
    job.total = total;
    job.chars = chars;
    return job;
}

Snapshot engine::make_snapshot(const Job &job) {
    Snapshot snapshot;
    snapshot.exists = true;
    snapshot.job = job;
    return snapshot;
}

Job engine::job_from_snapshot(const Snapshot &snapshot) {
    return snapshot.job;
}

bool engine::valid_status(const string &status) {
    return find(STATUSES.begin(), STATUSES.end(), status) != STATUSES.end();
}

string engine::derive_status(i64 translated, i64 quality, i64 total) {
    if (quality < QUALITY_FLOOR) {
        return BLOCKED;
    }
    if (translated >= total && quality >= READY_QUALITY) {
        return READY;
    }
    if (translated >= total) {
        return REVIEW;
    }
    if (translated > 0) {
        return ACTIVE;
    }
    return PENDING;
}

i64 engine::coverage_bps(const Job &job) {
    if (job.total <= 0) {
        return 0;
    }
    return job.translated * 10000 / job.total;
}

i64 engine::projected_score(const Job &job) {
    i64 efficiency = 10000 - (job.attempts - 1) * 400;
    if (efficiency < 0) {
        efficiency = 0;
    }
    return (job.quality * 6 + coverage_bps(job) * 3 + efficiency) / 10;
}

i64 engine::score_of(const Job &job) {
    return job.final_score >= 0 ? job.final_score : projected_score(job);
}

string engine::progress_text(const Job &job) {
    return to_string(job.translated) + "/" + to_string(job.total);
}

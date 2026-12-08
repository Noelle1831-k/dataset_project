#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::add(const Job &job) {
    if (jobs_.count(job.id) != 0) {
        return false;
    }
    jobs_.emplace(job.id, job);
    return true;
}

void Registry::put(const Job &job) {
    jobs_[job.id] = job;
}

bool Registry::remove(const string &job_id) {
    return jobs_.erase(job_id) > 0;
}

bool Registry::has(const string &job_id) const {
    return jobs_.count(job_id) != 0;
}

Job *Registry::get(const string &job_id) {
    auto found = jobs_.find(job_id);
    return found == jobs_.end() ? nullptr : &found->second;
}

const Job *Registry::get(const string &job_id) const {
    auto found = jobs_.find(job_id);
    return found == jobs_.end() ? nullptr : &found->second;
}

vector<Job> Registry::values() const {
    vector<string> keys;
    keys.reserve(jobs_.size());
    for (const auto &item : jobs_) {
        keys.push_back(item.first);
    }
    sort(keys.begin(), keys.end());
    vector<Job> output;
    output.reserve(keys.size());
    for (const string &key : keys) {
        output.push_back(jobs_.at(key));
    }
    return output;
}

size_t Registry::count() const {
    return jobs_.size();
}

map<string, i64> Registry::status_counts() const {
    map<string, i64> counts;
    for (const string &status : STATUSES) {
        counts[status] = 0;
    }
    for (const auto &item : jobs_) {
        counts[item.second.status] += 1;
    }
    return counts;
}

Snapshot Registry::snapshot(const string &job_id) const {
    Snapshot saved;
    const Job *job = get(job_id);
    if (job != nullptr) {
        saved.exists = true;
        saved.job = *job;
    }
    return saved;
}

void Registry::restore(const string &job_id, const Snapshot &snapshot) {
    if (!snapshot.exists) {
        jobs_.erase(job_id);
    } else {
        jobs_[job_id] = snapshot.job;
    }
}

pair<i64, i64> Registry::totals() const {
    i64 total = 0;
    i64 translated = 0;
    for (const auto &item : jobs_) {
        total += item.second.total;
        translated += item.second.translated;
    }
    return {total, translated};
}

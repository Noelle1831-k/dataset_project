#include "app.hpp"

namespace app {

Job::Job()
    : bytes(0), pages(0), priority(DEFAULT_PRIORITY), cost(0), quality(0) {
    status = "PENDING";
}

Record::Record() : has_snap(false) {}

std::size_t Store::size() const {
    return jobs.size();
}

bool Store::has(const std::string &jid) const {
    return jobs.find(jid) != jobs.end();
}

Job *Store::find(const std::string &jid) {
    std::map<std::string, Job>::iterator it = jobs.find(jid);
    if (it == jobs.end()) {
        return nullptr;
    }
    return &it->second;
}

const Job *Store::find(const std::string &jid) const {
    std::map<std::string, Job>::const_iterator it = jobs.find(jid);
    if (it == jobs.end()) {
        return nullptr;
    }
    return &it->second;
}

Job &Store::must_get(const std::string &jid) {
    Job *job = find(jid);
    if (job == nullptr) {
        throw AppError("MISSING");
    }
    return *job;
}

void Store::put(const Job &job) {
    jobs[job.id] = job;
}

bool Store::drop(const std::string &jid) {
    return jobs.erase(jid) > 0;
}

std::vector<std::string> Store::ids() const {
    std::vector<std::string> keys;
    std::map<std::string, Job>::const_iterator it = jobs.begin();
    while (it != jobs.end()) {
        keys.push_back(it->first);
        ++it;
    }
    return keys;
}

bool Store::snapshot(const std::string &jid, Job &out) const {
    const Job *job = find(jid);
    if (job == nullptr) {
        return false;
    }
    out = *job;
    return true;
}

void Store::restore(const std::string &jid, bool present, const Job &snap) {
    if (present) {
        jobs[jid] = snap;
    } else {
        jobs.erase(jid);
    }
}

std::vector<Job> Store::pending() const {
    std::vector<Job> picked;
    std::map<std::string, Job>::const_iterator it = jobs.begin();
    while (it != jobs.end()) {
        if (it->second.status == "PENDING") {
            picked.push_back(it->second);
        }
        ++it;
    }
    return picked;
}

std::vector<Job> Store::done() const {
    std::vector<Job> picked;
    std::map<std::string, Job>::const_iterator it = jobs.begin();
    while (it != jobs.end()) {
        if (it->second.status == "DONE") {
            picked.push_back(it->second);
        }
        ++it;
    }
    return picked;
}

long long Store::total_bytes() const {
    long long total = 0;
    std::map<std::string, Job>::const_iterator it = jobs.begin();
    while (it != jobs.end()) {
        total += it->second.bytes;
        ++it;
    }
    return total;
}

}  // namespace app

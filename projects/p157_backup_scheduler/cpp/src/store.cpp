#include "app.hpp"

Job::Job()
    : id(0), name(), dest(), freq(), priority(0), size(0),
      enabled(1), last_day(-1) {
}

Job::Job(int job_id, const std::string &job_name, const std::string &job_dest,
         const std::string &job_freq, int job_priority, int job_size)
    : id(job_id), name(job_name), dest(job_dest), freq(job_freq),
      priority(job_priority), size(job_size), enabled(1), last_day(-1) {
}

Job Job::copy() const {
    Job other = *this;
    return other;
}

Job *Store::find(int job_id) {
    std::map<int, Job>::iterator it = jobs.find(job_id);
    if (it == jobs.end()) {
        return nullptr;
    }
    return &it->second;
}

bool Store::remove(int job_id) {
    return jobs.erase(job_id) > 0;
}

std::vector<Job> Store::ordered() const {
    std::vector<Job> result;
    for (std::map<int, Job>::const_iterator it = jobs.begin();
         it != jobs.end(); ++it) {
        result.push_back(it->second);
    }
    return result;
}

Store Store::clone() const {
    Store result;
    result.jobs = jobs;
    return result;
}


#include "app.hpp"

static bool rankLess(const Job &a, const Job &b) {
    if (a.priority != b.priority) {
        return a.priority > b.priority;
    }
    if (a.size != b.size) {
        return a.size > b.size;
    }
    return a.id < b.id;
}

static bool planLess(const Job &a, const Job &b) {
    if (a.priority != b.priority) {
        return a.priority > b.priority;
    }
    if (a.size != b.size) {
        return a.size < b.size;
    }
    return a.id < b.id;
}

bool rankJobs(const Store &store, const std::string &raw,
              std::vector<Job> &out, std::string &err) {
    int k;
    if (!parseIntToken(raw, 1, 1000000, k, err)) {
        return false;
    }
    out = store.ordered();
    std::sort(out.begin(), out.end(), rankLess);
    if (out.size() > static_cast<std::size_t>(k)) {
        out.resize(static_cast<std::size_t>(k));
    }
    return true;
}

bool isDue(const Job &job, int day) {
    if (job.last_day < 0) {
        return true;
    }
    if (day < job.last_day) {
        return false;
    }
    int age = day - job.last_day;
    if (job.freq == "DAILY") {
        return age >= 1;
    }
    if (job.freq == "WEEKLY") {
        return age >= 7;
    }
    return age >= 30;
}

std::vector<Job> dueJobs(const Store &store, int day) {
    std::vector<Job> selected;
    std::vector<Job> all = store.ordered();
    for (std::size_t i = 0; i < all.size(); i += 1) {
        if (all[i].enabled == 1 && isDue(all[i], day)) {
            selected.push_back(all[i]);
        }
    }
    std::sort(selected.begin(), selected.end(), planLess);
    return selected;
}

std::vector<std::string> renderRanked(const std::vector<Job> &jobs) {
    std::vector<std::string> lines;
    lines.push_back("RANK " + std::to_string(jobs.size()));
    int position = 1;
    for (std::size_t i = 0; i < jobs.size(); i += 1) {
        const Job &job = jobs[i];
        lines.push_back("RANKED " + std::to_string(position) + " " +
            std::to_string(job.id) + " " + job.name + " " +
            std::to_string(job.priority) + " " + std::to_string(job.size));
        position += 1;
    }
    return lines;
}

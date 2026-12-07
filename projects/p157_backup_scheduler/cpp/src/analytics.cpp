#include "app.hpp"

Stats computeStats(const Store &store) {
    Stats stats;
    stats.count = 0;
    stats.enabled = 0;
    stats.total_size = 0;
    stats.average = 0;
    stats.local = 0;
    stats.external = 0;
    stats.cloud = 0;
    std::vector<Job> jobs = store.ordered();
    for (std::size_t i = 0; i < jobs.size(); i += 1) {
        const Job &job = jobs[i];
        stats.total_size += job.size;
        if (job.dest == "LOCAL") {
            stats.local += job.size;
        } else if (job.dest == "EXTERNAL") {
            stats.external += job.size;
        } else {
            stats.cloud += job.size;
        }
        if (job.enabled == 1) {
            stats.enabled += 1;
        }
    }
    stats.count = static_cast<int>(jobs.size());
    if (stats.count > 0) {
        stats.average = stats.total_size / stats.count;
    }
    return stats;
}

std::string renderStats(const Stats &stats) {
    return "STATS " + std::to_string(stats.count) + " " +
        std::to_string(stats.enabled) + " " + std::to_string(stats.total_size) +
        " " + std::to_string(stats.average) + " " +
        std::to_string(stats.local) + " " + std::to_string(stats.external) +
        " " + std::to_string(stats.cloud);
}

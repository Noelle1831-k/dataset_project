#include "app.hpp"

#include <algorithm>

namespace app {

long long mean_of(long long total, long long count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

long long median_of(std::vector<long long> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    std::size_t length = values.size();
    std::size_t mid = length / 2;
    if (length % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

std::vector<std::string> cmd_stats(const Store &store,
                                   const std::vector<std::string> &args) {
    if (!args.empty()) {
        throw AppError("SYNTAX");
    }
    long long total = static_cast<long long>(store.size());
    long long pending = count_where(store, "status", "PENDING");
    long long done = total - pending;
    long long bytes_total = store.total_bytes();
    std::vector<Job> done_jobs = store.done();
    long long cost_total = 0;
    long long quality_total = 0;
    std::vector<long long> qualities;
    for (std::size_t index = 0; index < done_jobs.size(); ++index) {
        cost_total += done_jobs[index].cost;
        quality_total += done_jobs[index].quality;
        qualities.push_back(done_jobs[index].quality);
    }
    long long cost_mean = mean_of(cost_total, done);
    long long outliers = 0;
    for (std::size_t index = 0; index < done_jobs.size(); ++index) {
        if (done_jobs[index].cost > cost_mean * 2) {
            outliers += 1;
        }
    }
    std::vector<std::string> lines;
    lines.push_back("STATS jobs=" + std::to_string(total) + " pending=" +
                    std::to_string(pending) + " done=" + std::to_string(done));
    lines.push_back("BYTES total=" + std::to_string(bytes_total) + " mean=" +
                    std::to_string(mean_of(bytes_total, total)));
    lines.push_back("COST total=" + std::to_string(cost_total) + " mean=" +
                    std::to_string(cost_mean));
    lines.push_back("QUALITY mean=" + std::to_string(mean_of(quality_total, done)) +
                    " median=" + std::to_string(median_of(qualities)));
    lines.push_back("OUTLIERS " + std::to_string(outliers));
    return lines;
}

}  // namespace app

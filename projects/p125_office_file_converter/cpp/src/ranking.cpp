#include "app.hpp"

#include <algorithm>

namespace app {

bool rank_less(const Job &a, const Job &b) {
    if (a.priority != b.priority) {
        return a.priority > b.priority;
    }
    if (a.bytes != b.bytes) {
        return a.bytes < b.bytes;
    }
    return a.id < b.id;
}

std::vector<Job> top_pending(const Store &store, long long limit) {
    std::vector<Job> pool = store.pending();
    std::sort(pool.begin(), pool.end(), rank_less);
    if (static_cast<long long>(pool.size()) > limit) {
        pool.resize(static_cast<std::size_t>(limit));
    }
    return pool;
}

std::vector<std::string> cmd_rank(const Store &store,
                                  const std::vector<std::string> &args) {
    expect_args(args, 1);
    long long limit = parse_int_token(args[0], 1, 50);
    std::vector<Job> picked = top_pending(store, limit);
    std::vector<std::string> lines;
    lines.push_back("RANK " + std::to_string(picked.size()));
    std::size_t slot = 1;
    for (std::size_t index = 0; index < picked.size(); ++index) {
        const Job &job = picked[index];
        lines.push_back("R " + std::to_string(slot) + " " + job.id + " " +
                        std::to_string(job.priority) + " " + std::to_string(job.bytes));
        slot += 1;
    }
    return lines;
}

}  // namespace app

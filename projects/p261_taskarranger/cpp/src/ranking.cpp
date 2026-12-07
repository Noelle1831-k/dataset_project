#include "app.hpp"

#include <algorithm>

namespace {

constexpr int kTopLimit = 999;

bool rank_less(const Task &a, const Task &b) {
    if (a.priority != b.priority) {
        return a.priority > b.priority;
    }
    if (a.duration != b.duration) {
        return a.duration < b.duration;
    }
    return a.task_id < b.task_id;
}

}  // namespace

std::vector<std::string> render_top(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return {"ERR ARGS"};
    }
    int limit = 0;
    if (!parse_int(args[0], limit) || limit < 1 || limit > kTopLimit) {
        return {"ERR K"};
    }
    std::vector<Task> hits = store.items;
    std::sort(hits.begin(), hits.end(), rank_less);
    std::size_t keep = hits.size();
    if (keep > static_cast<std::size_t>(limit)) {
        keep = static_cast<std::size_t>(limit);
    }
    hits.resize(keep);
    std::vector<std::string> lines;
    lines.push_back("TOP " + std::to_string(hits.size()));
    for (std::size_t i = 0; i < hits.size(); i += 1) {
        lines.push_back(hits[i].render());
    }
    return lines;
}

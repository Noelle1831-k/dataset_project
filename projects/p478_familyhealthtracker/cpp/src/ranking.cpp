#include "app.hpp"

namespace fh {

std::vector<std::pair<std::string, int>> ranked_candidates(Store &st,
                                                           const std::string &kind) {
    std::vector<std::pair<std::string, int>> items = metric_candidates(st, kind);
    const bool descending = kind == "H";
    std::sort(items.begin(), items.end(),
              [descending](const std::pair<std::string, int> &a,
                           const std::pair<std::string, int> &b) {
        if (a.second != b.second) {
            if (descending) {
                return a.second > b.second;
            }
            return a.second < b.second;
        }
        return a.first < b.first;
    });
    return items;
}

std::vector<std::string> top_report(Store &st, const std::string &kind, int limit) {
    std::vector<std::pair<std::string, int>> items = ranked_candidates(st, kind);
    int count = std::min(limit, static_cast<int>(items.size()));
    std::vector<std::string> lines;
    lines.push_back("TOP " + kind + " " + std::to_string(count));
    int pos = 0;
    while (pos < count) {
        const std::pair<std::string, int> &item = items[static_cast<std::size_t>(pos)];
        lines.push_back("RANK " + std::to_string(pos + 1) + " " + item.first +
                        " " + std::to_string(item.second));
        pos += 1;
    }
    return lines;
}

}  // namespace fh

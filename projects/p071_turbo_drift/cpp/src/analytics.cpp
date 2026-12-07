#include "app.hpp"

#include <algorithm>

std::vector<std::string> cmdStats(const std::vector<std::string> &tokens, Store &store) {
    std::vector<std::string> lines;
    if (!store.ready) {
        lines.push_back("ERR NO_INIT");
        return lines;
    }
    if (tokens.size() != 1) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    std::vector<int> values;
    int total = 0;
    for (std::size_t i = 0; i < store.events.size(); ++i) {
        values.push_back(store.events[i].gain);
        total += store.events[i].gain;
    }
    int count = static_cast<int>(values.size());
    int best = 0;
    int mean = 0;
    int median = 0;
    if (count > 0) {
        best = *std::max_element(values.begin(), values.end());
        mean = total / count;
        std::sort(values.begin(), values.end());
        if (count % 2 == 1) {
            median = values[static_cast<std::size_t>(count / 2)];
        } else {
            median = (values[static_cast<std::size_t>(count / 2 - 1)] +
                      values[static_cast<std::size_t>(count / 2)]) / 2;
        }
    }
    std::string active = store.active.empty() ? "-" : store.active;
    std::string head = "STATS events=" + std::to_string(count) + " total=" +
                       std::to_string(total) + " best=" + std::to_string(best) + " mean=" +
                       std::to_string(mean) + " median=" + std::to_string(median) +
                       " pos=" + std::to_string(store.pos) + " track=" +
                       std::to_string(store.track) + " tire=" + std::to_string(store.tire) +
                       " active=" + active;
    lines.push_back(head);
    std::vector<std::string> tops = topLines(store, 3);
    lines.insert(lines.end(), tops.begin(), tops.end());
    return lines;
}

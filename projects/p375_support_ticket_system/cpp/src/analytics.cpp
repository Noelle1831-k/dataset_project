#include "app.hpp"

namespace app {

int meanMinutes(const std::vector<Ticket> &items) {
    if (items.empty()) {
        return 0;
    }
    int total = 0;
    for (size_t i = 0; i < items.size(); i += 1) {
        total += items[i].minutes;
    }
    return total / (int)items.size();
}

int medianMinutes(const std::vector<Ticket> &items) {
    if (items.empty()) {
        return 0;
    }
    std::vector<int> values;
    for (size_t i = 0; i < items.size(); i += 1) {
        values.push_back(items[i].minutes);
    }
    std::sort(values.begin(), values.end());
    return values[values.size() / 2];
}

std::vector<std::string> buildStats(const Store &store) {
    const std::vector<Ticket> &items = store.items;
    std::vector<std::string> lines;
    lines.push_back("OK STATS " + std::to_string(items.size()));
    for (int s = 0; s < STATE_COUNT; s += 1) {
        std::string name = stateAt(s);
        int tally = 0;
        for (size_t i = 0; i < items.size(); i += 1) {
            if (items[i].state == name) {
                tally += 1;
            }
        }
        lines.push_back("STATUS " + name + " " + std::to_string(tally));
    }
    for (int priority = 1; priority <= 5; priority += 1) {
        int tally = 0;
        for (size_t i = 0; i < items.size(); i += 1) {
            if (items[i].priority == priority) {
                tally += 1;
            }
        }
        lines.push_back("PRIORITY " + std::to_string(priority) + " " + std::to_string(tally));
    }
    lines.push_back("MEAN_MINUTES " + std::to_string(meanMinutes(items)));
    lines.push_back("MEDIAN_MINUTES " + std::to_string(medianMinutes(items)));
    if (!items.empty()) {
        Ticket best = sortItems(items)[0];
        lines.push_back("MAX_SCORE " + best.tid + " " + std::to_string(score(best)));
    } else {
        lines.push_back("MAX_SCORE - 0");
    }
    int open = 0;
    int pending = 0;
    int escalations = 0;
    for (size_t i = 0; i < items.size(); i += 1) {
        if (items[i].state == "OPEN") {
            open += 1;
        } else if (items[i].state == "PENDING") {
            pending += 1;
        }
        escalations += items[i].escalated;
    }
    lines.push_back("UNRESOLVED " + std::to_string(open + pending));
    lines.push_back("ESCALATED " + std::to_string(escalations));
    return lines;
}

}  // namespace app

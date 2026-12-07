#include "app.hpp"

#include <algorithm>

namespace Ranking {

bool rank_key(const Threat &left, const Threat &right) {
    if (left.severity != right.severity) {
        return left.severity > right.severity;
    }
    if (left.confidence != right.confidence) {
        return left.confidence > right.confidence;
    }
    return left.id < right.id;
}

std::vector<Threat *> qualified(Store &store, int minimum_confidence) {
    std::vector<Threat *> selected;
    for (Threat &record : store.items) {
        if (record.confidence >= minimum_confidence) {
            selected.push_back(&record);
        }
    }
    return selected;
}

std::vector<std::string> rank(Store &store,
                              const std::vector<std::string> &args) {
    if (!Parser::exact_args(args, 2)) {
        return {"ERR ARGS"};
    }
    int k = 0;
    if (!Parser::parse_int(args[0], k, 1, 1000)) {
        return {"ERR K_RANGE"};
    }
    int minimum_confidence = 0;
    if (!Parser::parse_int(args[1], minimum_confidence, 0, 10000)) {
        return {"ERR CONF_RANGE"};
    }
    std::vector<Threat *> selected = qualified(store, minimum_confidence);
    std::sort(selected.begin(), selected.end(),
              [](const Threat *left, const Threat *right) {
                  return rank_key(*left, *right);
              });
    int shown_count = static_cast<int>(selected.size());
    if (shown_count > k) {
        shown_count = k;
    }
    std::vector<std::string> lines;
    lines.push_back("RANK " + std::to_string(shown_count));
    for (int index = 0; index < shown_count; index += 1) {
        const Threat *record = selected[static_cast<std::size_t>(index)];
        lines.push_back(record->id + " " + std::to_string(record->severity) + " " +
                        std::to_string(record->confidence) + " " + record->source);
    }
    return lines;
}

Threat *best(Store &store) {
    std::vector<Threat *> selected = qualified(store, 0);
    if (selected.empty()) {
        return nullptr;
    }
    std::sort(selected.begin(), selected.end(),
              [](const Threat *left, const Threat *right) {
                  return rank_key(*left, *right);
              });
    return selected.front();
}

}

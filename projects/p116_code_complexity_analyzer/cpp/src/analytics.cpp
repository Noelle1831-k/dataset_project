#include "app.hpp"

namespace {

std::string join_ints(const std::vector<int> &values) {
    std::string text;
    for (std::size_t index = 0; index < values.size(); index += 1) {
        if (index > 0) {
            text += " ";
        }
        text += std::to_string(values[index]);
    }
    return text;
}

} /* namespace */

int mean_of(const std::vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    long total = 0;
    for (std::size_t index = 0; index < values.size(); index += 1) {
        total += values[index];
    }
    return static_cast<int>(total / static_cast<long>(values.size()));
}

int median_of(const std::vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    std::vector<int> ordered = values;
    std::sort(ordered.begin(), ordered.end());
    std::size_t size = ordered.size();
    std::size_t middle = size / 2;
    if (size % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

std::vector<int> grade_counts(const std::vector<Item> &items) {
    std::vector<int> buckets(5, 0);
    const std::string names[5] = {"SIMPLE", "LOW", "MEDIUM", "HIGH", "CRITICAL"};
    for (std::size_t index = 0; index < items.size(); index += 1) {
        std::string grade = grade_of(score_of(items[index]));
        for (int slot = 0; slot < 5; slot += 1) {
            if (grade == names[slot]) {
                buckets[static_cast<std::size_t>(slot)] += 1;
                break;
            }
        }
    }
    return buckets;
}

std::vector<std::string> cmd_stats(Store *store,
                                   const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.size() != 1) {
        out.push_back("ERR BAD_ARGS");
        return out;
    }
    std::vector<Item> items;
    std::vector<std::string> ids = store_ids(store);
    for (std::size_t index = 0; index < ids.size(); index += 1) {
        Item *item = store_get(store, ids[index]);
        if (item != NULL) {
            items.push_back(*item);
        }
    }
    std::vector<int> scores;
    for (std::size_t index = 0; index < items.size(); index += 1) {
        scores.push_back(score_of(items[index]));
    }
    int best_score = -1;
    std::string best_id = "-";
    for (std::size_t index = 0; index < items.size(); index += 1) {
        int score = score_of(items[index]);
        if (score > best_score) {
            best_score = score;
            best_id = items[index].id;
        }
    }
    if (items.empty()) {
        best_score = 0;
        best_id = "-";
    }
    std::vector<int> buckets = grade_counts(items);
    out.push_back("STATS " + std::to_string(items.size()));
    out.push_back("AVG " + std::to_string(mean_of(scores)));
    out.push_back("MEDIAN " + std::to_string(median_of(scores)));
    out.push_back("MAX " + std::to_string(best_score) + " " + best_id);
    out.push_back("GCOUNT " + join_ints(buckets));
    return out;
}

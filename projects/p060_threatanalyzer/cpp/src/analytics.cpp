#include "app.hpp"

#include <algorithm>

namespace Analytics {

int mean_floor(int total, int count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

int median_confidence(const std::vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    std::vector<int> ordered = values;
    std::sort(ordered.begin(), ordered.end());
    std::size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

std::vector<std::string> stats(Store &store,
                               const std::vector<std::string> &args) {
    if (!Parser::exact_args(args, 0)) {
        return {"ERR ARGS"};
    }
    int total = store.count();
    int open_count = 0;
    int high_count = 0;
    int severity_sum = 0;
    int confidence_sum = 0;
    std::vector<int> confidences;
    for (const Threat &record : store.items) {
        if (record.status == 0) {
            open_count += 1;
        }
        if (record.severity >= 4 && record.confidence >= 8000) {
            high_count += 1;
        }
        severity_sum += record.severity;
        confidence_sum += record.confidence;
        confidences.push_back(record.confidence);
    }
    int average_severity = mean_floor(severity_sum * 100, total);
    int average_confidence = mean_floor(confidence_sum, total);
    int median = median_confidence(confidences);
    std::string line = "STATS " + std::to_string(total) + " " +
                       std::to_string(open_count) + " " + std::to_string(high_count) +
                       " " + std::to_string(average_severity) + " " +
                       std::to_string(average_confidence) + " " +
                       std::to_string(median);
    return {line};
}

}

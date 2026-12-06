#include "app.hpp"

int median_of(const std::vector<int> &values) {
    int size = static_cast<int>(values.size());
    if (size == 0) {
        return 0;
    }
    int middle = size / 2;
    if (size % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

int variance_of(const std::vector<int> &values, int mean) {
    int size = static_cast<int>(values.size());
    if (size == 0) {
        return 0;
    }
    int total = 0;
    for (size_t index = 0; index < values.size(); index += 1) {
        int diff = values[index] - mean;
        total += diff * diff;
    }
    return total / size;
}

std::vector<std::string> handle_stats(Store &store, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (args.size() != 1) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    Layer *layer = store_get(store, args[0]);
    if (layer == NULL) {
        lines.push_back("ERR ID");
        return lines;
    }
    Metrics metrics = scan_layer(*layer);
    if (metrics.count == 0) {
        lines.push_back("ERR RANGE");
        return lines;
    }
    std::vector<int> values = sorted_values(*layer);
    int mean = metrics.total / metrics.count;
    std::string summary = "STATS " + layer->lid;
    summary += " cnt " + std::to_string(metrics.count);
    summary += " min " + std::to_string(metrics.low);
    summary += " max " + std::to_string(metrics.high);
    summary += " mean " + std::to_string(mean);
    summary += " med " + std::to_string(median_of(values));
    summary += " var " + std::to_string(variance_of(values, mean));
    summary += " ink " + std::to_string(ink_bps(metrics));
    summary += " score " + std::to_string(compute_score(*layer, metrics));
    lines.push_back(layer_header(*layer));
    lines.push_back(summary);
    return lines;
}

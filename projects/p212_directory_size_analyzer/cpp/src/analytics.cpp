#include "app.hpp"

long long middle_value(std::vector<long long> sizes) {
    long long count = static_cast<long long>(sizes.size());
    if (count == 0) {
        return 0;
    }
    if (count % 2 == 1) {
        return sizes[static_cast<size_t>(count / 2)];
    }
    long long left = sizes[static_cast<size_t>(count / 2 - 1)];
    long long right = sizes[static_cast<size_t>(count / 2)];
    long long total = left + right;
    return total / 2;
}

Stats compute_stats(const Store &store) {
    std::vector<Dir> rows = store_snapshot(store);
    Stats result;
    result.count = static_cast<long long>(rows.size());
    if (rows.empty()) {
        return result;
    }
    std::vector<long long> sizes;
    long long total = 0;
    long long maximum = 0;
    long long minimum = rows[0].size;
    long long maxdepth = 0;
    for (size_t index = 0; index < rows.size(); index += 1) {
        const Dir &record = rows[index];
        total += record.size;
        sizes.push_back(record.size);
        if (record.size > maximum) {
            maximum = record.size;
        }
        if (record.size < minimum) {
            minimum = record.size;
        }
        if (record.depth > maxdepth) {
            maxdepth = record.depth;
        }
    }
    long long mean = total / result.count;
    std::sort(sizes.begin(), sizes.end());
    long long threshold = mean * 2;
    long long outliers = 0;
    for (size_t index = 0; index < sizes.size(); index += 1) {
        if (sizes[index] > threshold) {
            outliers += 1;
        }
    }
    result.total = total;
    result.mean = mean;
    result.median = middle_value(sizes);
    result.maximum = maximum;
    result.minimum = minimum;
    result.outliers = outliers;
    result.maxdepth = maxdepth;
    return result;
}

std::string format_stats(const Stats &values) {
    std::string line = "OK STATS ";
    line += std::to_string(values.count) + " " + std::to_string(values.total) + " ";
    line += std::to_string(values.mean) + " " + std::to_string(values.median) + " ";
    line += std::to_string(values.maximum) + " " + std::to_string(values.minimum) + " ";
    line += std::to_string(values.outliers) + " " + std::to_string(values.maxdepth);
    return line;
}

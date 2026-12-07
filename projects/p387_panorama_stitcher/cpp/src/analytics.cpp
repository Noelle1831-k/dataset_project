#include "app.hpp"

#include <algorithm>

long long checksum_of(Store &store) {
    std::vector<Frame> &frames = store.all();
    long long total = 0;
    std::size_t index = 0;
    while (index < frames.size()) {
        const Frame &frame = frames[index];
        total += static_cast<long long>(frame.x) * 3;
        total += static_cast<long long>(frame.y) * 5;
        total += static_cast<long long>(frame.w) * 7;
        total += static_cast<long long>(frame.h) * 11;
        total += static_cast<long long>(frame.lum) * 13;
        ++index;
    }
    long long remainder = total % MODULUS;
    if (remainder < 0) {
        remainder += MODULUS;
    }
    return remainder;
}

Stats compute_stats(Store &store) {
    Stats stats = {0, 0, 0, 0, 0, 0, 0, 0};
    int count = store.count();
    if (count == 0) {
        return stats;
    }
    std::vector<Frame> &frames = store.all();
    long long total_area = 0;
    long long total_lum = 0;
    std::vector<int> lums;
    std::size_t index = 0;
    while (index < frames.size()) {
        const Frame &frame = frames[index];
        total_area += area_of(frame);
        total_lum += frame.lum;
        lums.push_back(frame.lum);
        ++index;
    }
    std::sort(lums.begin(), lums.end());
    stats.count = count;
    stats.area = total_area;
    stats.mean = static_cast<int>(total_lum / count);
    if (count % 2 == 1) {
        stats.median = lums[static_cast<std::size_t>(count / 2)];
    } else {
        int left = lums[static_cast<std::size_t>(count / 2 - 1)];
        int right = lums[static_cast<std::size_t>(count / 2)];
        stats.median = (left + right) / 2;
    }
    stats.minimum = lums.front();
    stats.maximum = lums.back();
    stats.span = store.span_width();
    stats.checksum = checksum_of(store);
    return stats;
}

std::string ids_line(const std::string &prefix,
                     const std::vector<std::string> &ids) {
    if (ids.empty()) {
        return prefix + " 0";
    }
    std::string line = prefix + " " + std::to_string(ids.size());
    std::size_t index = 0;
    while (index < ids.size()) {
        line += " " + ids[index];
        ++index;
    }
    return line;
}

std::string stats_line(const Stats &stats) {
    std::string line = "OK STATS " + std::to_string(stats.count);
    line += " " + std::to_string(stats.area);
    line += " " + std::to_string(stats.mean);
    line += " " + std::to_string(stats.median);
    line += " " + std::to_string(stats.minimum);
    line += " " + std::to_string(stats.maximum);
    line += " " + std::to_string(stats.span);
    line += " " + std::to_string(stats.checksum);
    return line;
}

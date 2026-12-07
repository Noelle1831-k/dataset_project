#include "app.hpp"

std::string format_stats(const Store &store) {
    int count = static_cast<int>(store.items.size());
    if (count == 0) {
        return "STATS 0 0 0 0 0 0 0 -";
    }
    long long total_pos = 0;
    long long total_r = 0;
    long long total_g = 0;
    long long total_b = 0;
    long long total_a = 0;
    int low = store.items[0].pos;
    int high = low;
    for (std::size_t index = 0; index < store.items.size(); ++index) {
        const Stop &item = store.items[index];
        total_pos += item.pos;
        total_r += item.r;
        total_g += item.g;
        total_b += item.b;
        total_a += item.a;
        if (item.pos < low) {
            low = item.pos;
        }
        if (item.pos > high) {
            high = item.pos;
        }
    }
    std::string brightest = "-";
    Stop leader;
    if (top_stop(store, leader)) {
        brightest = leader.sid;
    }
    long long divisor = static_cast<long long>(count);
    return "STATS " + std::to_string(count) + " " +
        std::to_string(total_pos / divisor) + " " +
        std::to_string(total_r / divisor) + " " +
        std::to_string(total_g / divisor) + " " +
        std::to_string(total_b / divisor) + " " +
        std::to_string(total_a / divisor) + " " +
        std::to_string(high - low) + " " + brightest;
}

#include "app.hpp"

int pending_count(const Store &store) {
    int total = 0;
    for (int color = 1; color <= MAX_COLOR; color += 1) {
        if (store.anchor_count(color) == 2 && !store.has_link(color)) {
            total += 1;
        }
    }
    return total;
}

int link_component(const Store &store) {
    int total = 0;
    for (int color = 1; color <= MAX_COLOR; color += 1) {
        int length = store.link_len(color);
        if (length > 0) {
            total += 100 + 10 * (length - 2);
        }
    }
    return total;
}

int compute_score(const Store &store) {
    int comp = link_component(store);
    int pending = pending_count(store);
    int total = comp - 15 * pending;
    int covered = store.covered();
    if (covered == store.rows * store.cols && pending == 0 && comp > 0) {
        total += 250;
    }
    return total;
}

Stats compute_stats(const Store &store) {
    Stats stats;
    stats.links = 0;
    stats.longest = 0;
    int sumlen = 0;
    for (int color = 1; color <= MAX_COLOR; color += 1) {
        int length = store.link_len(color);
        if (length > 0) {
            stats.links += 1;
            sumlen += length;
            if (length > stats.longest) {
                stats.longest = length;
            }
        }
    }
    stats.covered = store.covered();
    stats.total = store.rows * store.cols;
    stats.coverage_bp = stats.covered * 10000 / stats.total;
    stats.meanlen = stats.links > 0 ? sumlen / stats.links : 0;
    stats.pending = pending_count(store);
    stats.anchors = static_cast<int>(store.anchors.size());
    return stats;
}

std::string format_stats(const Store &store) {
    Stats stats = compute_stats(store);
    std::string top = format_top(store, 3);
    return "STATS links=" + std::to_string(stats.links) +
           " anchors=" + std::to_string(stats.anchors) +
           " covered=" + std::to_string(stats.covered) +
           " total=" + std::to_string(stats.total) +
           " coverage_bp=" + std::to_string(stats.coverage_bp) +
           " longest=" + std::to_string(stats.longest) +
           " meanlen=" + std::to_string(stats.meanlen) +
           " pending=" + std::to_string(stats.pending) +
           " top=" + top;
}

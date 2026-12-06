#include "app.hpp"

Stats summarize(const State &state) {
    Stats stats;
    stats.count = static_cast<ll>(state.shapes.size());
    for (std::size_t i = 0; i < state.shapes.size(); i += 1) {
        const Shape &shape = state.shapes[i];
        ll area = shape.area;
        stats.total += area;
        if (stats.minimum == 0 || area < stats.minimum) {
            stats.minimum = area;
        }
        if (area > stats.maximum) {
            stats.maximum = area;
        }
        if (shape.kind == "rect") {
            stats.rect += 1;
        } else if (shape.kind == "circle") {
            stats.circle += 1;
        } else {
            stats.tri += 1;
        }
        if (shape.rot != 0) {
            stats.rotated += 1;
        }
        if (shape.skew != 0) {
            stats.skewed += 1;
        }
    }
    if (stats.count > 0) {
        stats.average = stats.total / stats.count;
    }
    stats.undo = static_cast<ll>(state.history.size());
    return stats;
}

bool cmdStats(State &state, const std::vector<std::string> &toks) {
    if (toks.size() != 2) {
        std::cout << "ERR SYNTAX\n";
        return false;
    }
    Stats stats = summarize(state);
    std::cout << "STATS count=" << stats.count
              << " total_area=" << stats.total
              << " avg_area=" << stats.average
              << " max_area=" << stats.maximum
              << " min_area=" << stats.minimum
              << " rect=" << stats.rect
              << " circle=" << stats.circle
              << " tri=" << stats.tri
              << " rotated=" << stats.rotated
              << " skewed=" << stats.skewed
              << " undo=" << stats.undo << "\n";
    return true;
}

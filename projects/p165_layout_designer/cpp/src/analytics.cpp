#include "app.hpp"

namespace layout {

long long total_area(const std::vector<Shape> &shapes) {
    long long total = 0;
    for (std::size_t i = 0; i < shapes.size(); i += 1) {
        total += area_of(shapes[i]);
    }
    return total;
}

std::string extremum(const std::vector<Shape> &shapes, bool want_max) {
    if (shapes.empty()) {
        return "-";
    }
    std::size_t best = 0;
    for (std::size_t i = 0; i < shapes.size(); i += 1) {
        long long current = area_of(shapes[i]);
        long long reference = area_of(shapes[best]);
        bool better = false;
        if (want_max) {
            better = current > reference ||
                     (current == reference && shapes[i].id < shapes[best].id);
        } else {
            better = current < reference ||
                     (current == reference && shapes[i].id < shapes[best].id);
        }
        if (better) {
            best = i;
        }
    }
    return shapes[best].id;
}

int overlap_count(const std::vector<Shape> &shapes) {
    int count = 0;
    for (std::size_t first = 0; first < shapes.size(); first += 1) {
        for (std::size_t second = first + 1; second < shapes.size(); second += 1) {
            if (boxes_overlap(shapes[first], shapes[second])) {
                count += 1;
            }
        }
    }
    return count;
}

std::string layer_histogram(const std::vector<Shape> &shapes) {
    int counts[LAYER_SLOTS];
    for (int i = 0; i < LAYER_SLOTS; i += 1) {
        counts[i] = 0;
    }
    for (std::size_t i = 0; i < shapes.size(); i += 1) {
        counts[shapes[i].layer] += 1;
    }
    std::string text;
    for (int i = 0; i < LAYER_SLOTS; i += 1) {
        if (i > 0) {
            text.push_back(',');
        }
        text += std::to_string(counts[i]);
    }
    return text;
}

std::string stats_line(const std::vector<Shape> &shapes) {
    long long count = static_cast<long long>(shapes.size());
    long long total = total_area(shapes);
    long long mean = 0;
    if (count > 0) {
        mean = total / count;
    }
    return "STAT n=" + std::to_string(count) + " area=" + std::to_string(total) +
           " mean=" + std::to_string(mean) + " max=" + extremum(shapes, true) +
           " min=" + extremum(shapes, false) +
           " overlaps=" + std::to_string(overlap_count(shapes)) +
           " layers=" + layer_histogram(shapes);
}

void apply_stats(State &state, const std::vector<std::string> &tokens,
                 std::vector<std::string> &out) {
    if (tokens.size() != 1) {
        out.push_back("ERR ARG");
        return;
    }
    out.push_back(stats_line(state.shapes));
}

}  // namespace layout

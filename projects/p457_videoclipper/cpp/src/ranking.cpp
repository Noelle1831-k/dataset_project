#include "app.hpp"
#include <algorithm>

static bool rank_less(const Clip &left, const Clip &right) {
    long long left_duration = left.end - left.start;
    long long right_duration = right.end - right.start;
    if (left_duration != right_duration) {
        return left_duration > right_duration;
    }
    if (left.start != right.start) {
        return left.start < right.start;
    }
    return left.id < right.id;
}

std::vector<std::string> ranked_lines(Store &store, const std::string &count_text) {
    long long count = 0;
    if (!parse_int(count_text, count)) {
        return std::vector<std::string>{"ERR ARG"};
    }
    if (count <= 0 || count > 1000) {
        return std::vector<std::string>{"ERR RANGE"};
    }
    std::vector<Clip> ordered = store.clips;
    std::sort(ordered.begin(), ordered.end(), rank_less);
    std::vector<std::string> lines;
    long long position = 1;
    for (std::size_t index = 0; index < ordered.size(); index += 1) {
        if (position > count) {
            break;
        }
        long long duration = ordered[index].end - ordered[index].start;
        lines.push_back("RANK " + std::to_string(position) + " " +
            ordered[index].id + " " + std::to_string(duration));
        position += 1;
    }
    if (lines.empty()) {
        return std::vector<std::string>{"NONE"};
    }
    return lines;
}

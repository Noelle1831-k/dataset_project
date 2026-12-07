#include "app.hpp"

std::string clip_line(const Clip &clip) {
    long long duration = clip.end - clip.start;
    return "CLIP " + clip.id + " " + clip.source + " " +
        std::to_string(clip.start) + " " + std::to_string(clip.end) +
        " " + std::to_string(duration);
}

std::vector<std::string> list_clips(Store &store,
    const std::string &min_text, const std::string &max_text) {
    long long low = 0;
    long long high = 0;
    if (!parse_int(min_text, low) || !parse_int(max_text, high)) {
        return std::vector<std::string>{"ERR ARG"};
    }
    if (!in_range(low, 0, MAX_MS) || !in_range(high, 0, MAX_MS)) {
        return std::vector<std::string>{"ERR RANGE"};
    }
    if (low > high) {
        return std::vector<std::string>{"ERR RANGE"};
    }
    std::vector<std::string> lines;
    std::vector<Clip> ordered = clips_in_id_order(store);
    for (std::size_t index = 0; index < ordered.size(); index += 1) {
        long long duration = ordered[index].end - ordered[index].start;
        if (duration < low) {
            continue;
        }
        if (duration > high) {
            continue;
        }
        lines.push_back(clip_line(ordered[index]));
    }
    if (lines.empty()) {
        return std::vector<std::string>{"NONE"};
    }
    return lines;
}

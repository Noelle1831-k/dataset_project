#include "app.hpp"

std::string timestamp(int ms, bool comma) {
    int hours = ms / 3600000;
    int minutes = (ms % 3600000) / 60000;
    int seconds = (ms % 60000) / 1000;
    int frac = ms % 1000;
    char buffer[40];
    std::snprintf(buffer, sizeof(buffer), "%02d:%02d:%02d%c%03d",
                  hours, minutes, seconds, comma ? ',' : '.', frac);
    return std::string(buffer);
}

int median_of(std::vector<int> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    int mid = static_cast<int>(values.size()) / 2;
    if (values.size() % 2 == 1) {
        return values[mid];
    }
    long long sum = static_cast<long long>(values[mid - 1]) + values[mid];
    return static_cast<int>(sum / 2);
}

int overlap_pairs(const std::vector<Segment> &segments) {
    std::vector<int> starts;
    for (int index = 0; index < static_cast<int>(segments.size()); index += 1) {
        starts.push_back(segments[index].start);
    }
    int pairs = 0;
    for (int index = 0; index < static_cast<int>(segments.size()); index += 1) {
        int reach = static_cast<int>(std::lower_bound(starts.begin(), starts.end(),
                                                      segments[index].end) - starts.begin());
        int extra = reach - (index + 1);
        if (extra > 0) {
            pairs += extra;
        }
    }
    return pairs;
}

std::vector<std::string> handle_stats(Store &st, const std::string &rest) {
    std::vector<std::string> parts = split_tokens(rest);
    if (static_cast<int>(parts.size()) != 1) {
        std::vector<std::string> bad;
        bad.push_back("ERR ARGS");
        return bad;
    }
    std::string vid;
    Video *video = nullptr;
    if (parse_name(parts[0], vid)) {
        video = get_video(st, vid);
    }
    if (video == nullptr) {
        std::vector<std::string> bad;
        bad.push_back("ERR NOVID");
        return bad;
    }
    std::vector<Segment> segments = sorted_segments(*video);
    std::vector<int> durations;
    long long total = 0;
    for (int index = 0; index < static_cast<int>(segments.size()); index += 1) {
        int span = segments[index].end - segments[index].start;
        total += span;
        durations.push_back(span);
    }
    int count = static_cast<int>(segments.size());
    int coverage = video->duration > 0
        ? static_cast<int>((total * 10000) / video->duration) : 0;
    int mean = count > 0 ? static_cast<int>(total / count) : 0;
    int median = median_of(durations);
    int longest = 0;
    int best = -1;
    for (int index = 0; index < count; index += 1) {
        int span = segments[index].end - segments[index].start;
        if (span > best) {
            best = span;
            longest = segments[index].sid;
        }
    }
    char buffer[160];
    std::snprintf(buffer, sizeof(buffer),
                  "OK STATS count=%d total=%lld coverage=%d mean=%d median=%d longest=%d",
                  count, total, coverage, mean, median, longest);
    std::vector<std::string> lines;
    lines.push_back(std::string(buffer));
    int pairs = overlap_pairs(segments);
    if (pairs > 0) {
        lines.push_back("OVERLAP " + std::to_string(pairs));
    }
    return lines;
}

std::vector<std::string> handle_export(Store &st, const std::string &rest) {
    std::vector<std::string> parts = split_tokens(rest);
    if (static_cast<int>(parts.size()) != 2) {
        std::vector<std::string> bad;
        bad.push_back("ERR ARGS");
        return bad;
    }
    std::string vid;
    Video *video = nullptr;
    if (parse_name(parts[0], vid)) {
        video = get_video(st, vid);
    }
    if (video == nullptr) {
        std::vector<std::string> bad;
        bad.push_back("ERR NOVID");
        return bad;
    }
    std::string fmt = parts[1];
    std::transform(fmt.begin(), fmt.end(), fmt.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    if (fmt != "srt" && fmt != "vtt") {
        std::vector<std::string> bad;
        bad.push_back("ERR FMT");
        return bad;
    }
    std::vector<Segment> segments = sorted_segments(*video);
    bool comma = fmt == "srt";
    std::vector<std::string> lines;
    lines.push_back("OK EXPORT " + fmt + " " + std::to_string(segments.size()));
    for (int index = 0; index < static_cast<int>(segments.size()); index += 1) {
        const Segment &seg = segments[index];
        lines.push_back("CUE " + std::to_string(index + 1) + " " +
                        timestamp(seg.start, comma) + " " +
                        timestamp(seg.end, comma) + " " + seg.text);
    }
    return lines;
}

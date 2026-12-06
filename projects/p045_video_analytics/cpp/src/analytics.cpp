#include "app.hpp"

long long integer_mean(long long total, long long count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

long long lower_median(std::vector<long long> durations) {
    if (durations.empty()) {
        return 0;
    }
    std::sort(durations.begin(), durations.end());
    long long n = static_cast<long long>(durations.size());
    return durations[(n - 1) / 2];
}

Stats summarize(const std::vector<Video> &videos) {
    Stats stats;
    stats.videos = static_cast<long long>(videos.size());
    stats.segs = 0;
    stats.objects = 0;
    stats.max_count = 0;
    long long total_dur = 0;
    std::vector<long long> durations;
    for (size_t i = 0; i < videos.size(); ++i) {
        const std::vector<Segment> &segs = videos[i].segs;
        for (size_t j = 0; j < segs.size(); ++j) {
            long long span = static_cast<long long>(segs[j].end) - static_cast<long long>(segs[j].start);
            stats.segs += 1;
            stats.objects += segs[j].count;
            total_dur += span;
            durations.push_back(span);
            if (segs[j].count > stats.max_count) {
                stats.max_count = segs[j].count;
            }
        }
    }
    stats.mean_dur = integer_mean(total_dur, stats.segs);
    stats.median_dur = lower_median(durations);
    return stats;
}

std::string format_stats(const Stats &stats) {
    return "STATS " + std::to_string(stats.videos) + " " + std::to_string(stats.segs) + " "
        + std::to_string(stats.objects) + " " + std::to_string(stats.mean_dur) + " "
        + std::to_string(stats.median_dur) + " " + std::to_string(stats.max_count);
}

std::string handle_stats(Store &st, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return "ERR ARGS";
    }
    std::string scope = parse_scope(tokens[1]);
    if (scope.empty()) {
        return "ERR ARGS";
    }
    std::vector<Video> videos;
    if (scope == "ALL") {
        for (std::map<std::string, Video>::iterator it = st.videos.begin(); it != st.videos.end(); ++it) {
            videos.push_back(it->second);
        }
    } else {
        std::map<std::string, Video>::iterator it = st.videos.find(scope);
        if (it == st.videos.end()) {
            return "ERR NO_VID";
        }
        videos.push_back(it->second);
    }
    return format_stats(summarize(videos));
}

#include "app.hpp"

#include <algorithm>
#include <cctype>
#include <string>

int videoMetric(const Video &video, const std::string &metric) {
    std::vector<Scene> scenes = buildScenes(video);
    if (metric == "scenes") {
        return static_cast<int>(scenes.size());
    }
    if (metric == "frames") {
        return static_cast<int>(video.frames.size());
    }
    if (metric == "duration") {
        return video.duration;
    }
    int peak = 0;
    for (const Scene &scene : scenes) {
        if (scene.peakMotion > peak) {
            peak = scene.peakMotion;
        }
    }
    return peak;
}

std::vector<std::string> handleTop(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return {"ERR SYNTAX"};
    }
    long long limit = 0;
    bool limitOk = parseInteger(args[0], 1, 32, limit);
    std::string metric = args[1];
    std::transform(metric.begin(), metric.end(), metric.begin(),
        [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    bool metricOk = metric == "scenes" || metric == "frames"
        || metric == "duration" || metric == "motion";
    if (!metricOk) {
        return {"ERR METRIC"};
    }
    if (!limitOk) {
        return {"ERR ARG"};
    }
    struct RankRow {
        int value;
        std::string ident;
    };
    std::vector<RankRow> rows;
    for (const Video &video : store.videos) {
        rows.push_back(RankRow{videoMetric(video, metric), video.ident});
    }
    std::sort(rows.begin(), rows.end(), [](const RankRow &a, const RankRow &b) {
        if (a.value != b.value) {
            return a.value > b.value;
        }
        return a.ident < b.ident;
    });
    int kept = std::min(static_cast<int>(limit), static_cast<int>(rows.size()));
    std::vector<std::string> lines;
    lines.push_back("RANK " + std::to_string(kept));
    for (int pos = 0; pos < kept; ++pos) {
        lines.push_back("R " + std::to_string(pos + 1) + " " + rows[pos].ident + " "
            + std::to_string(rows[pos].value));
    }
    return lines;
}

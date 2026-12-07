#include "app.hpp"

#include <algorithm>
#include <cctype>
#include <string>

int sceneValue(const Scene &scene, const std::string &metric) {
    if (metric == "brightness") {
        return scene.avgBrightness;
    }
    if (metric == "motion") {
        return scene.peakMotion;
    }
    if (metric == "frames") {
        return scene.count;
    }
    return scene.span();
}

std::vector<std::string> handleScene(Store &store, const std::vector<std::string> &args) {
    if (args.empty() || args.size() > 2) {
        return {"ERR SYNTAX"};
    }
    Video *video = store.findVideo(args[0]);
    if (video == nullptr) {
        return {"ERR NOTFOUND"};
    }
    int limit = 256;
    if (args.size() == 2) {
        long long parsed = 0;
        if (!parseInteger(args[1], 1, 256, parsed)) {
            return {"ERR ARG"};
        }
        limit = static_cast<int>(parsed);
    }
    std::vector<Scene> scenes = buildScenes(*video);
    std::vector<std::string> lines;
    lines.push_back("COUNT " + std::to_string(scenes.size()));
    int shown = std::min(limit, static_cast<int>(scenes.size()));
    for (int i = 0; i < shown; ++i) {
        const Scene &scene = scenes[i];
        std::string row = "SCENE " + video->ident + " " + std::to_string(i + 1) + " "
            + std::to_string(scene.start) + " " + std::to_string(scene.end) + " "
            + std::to_string(scene.count) + " " + std::to_string(scene.avgBrightness) + " "
            + std::to_string(scene.peakMotion) + " " + std::to_string(scene.avgHue);
        lines.push_back(row);
    }
    return lines;
}

std::vector<std::string> handleQuery(Store &store, const std::vector<std::string> &args) {
    if (args.empty()) {
        return {"ERR SYNTAX"};
    }
    std::string mode = upperText(args[0]);
    if (mode == "VIDEOS") {
        if (args.size() != 2) {
            return {"ERR SYNTAX"};
        }
        long long minimum = 0;
        if (!parseInteger(args[1], 0, 256, minimum)) {
            return {"ERR ARG"};
        }
        struct VideoRow {
            std::string ident;
            int scenes;
            int frames;
            int duration;
        };
        std::vector<VideoRow> found;
        for (const Video &video : store.videos) {
            int count = static_cast<int>(buildScenes(video).size());
            if (count >= minimum) {
                found.push_back(VideoRow{video.ident, count,
                    static_cast<int>(video.frames.size()), video.duration});
            }
        }
        std::sort(found.begin(), found.end(), [](const VideoRow &a, const VideoRow &b) {
            return a.ident < b.ident;
        });
        std::vector<std::string> lines;
        lines.push_back("COUNT " + std::to_string(found.size()));
        for (const VideoRow &row : found) {
            lines.push_back("V " + row.ident + " " + std::to_string(row.scenes) + " "
                + std::to_string(row.frames) + " " + std::to_string(row.duration));
        }
        return lines;
    }
    if (mode == "SCENES") {
        if (args.size() != 4) {
            return {"ERR SYNTAX"};
        }
        std::string metric = args[1];
        std::transform(metric.begin(), metric.end(), metric.begin(),
            [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
        long long low = 0;
        long long high = 0;
        bool lowOk = parseInteger(args[2], 0, 1000000000, low);
        bool highOk = parseInteger(args[3], 0, 1000000000, high);
        bool metricOk = metric == "brightness" || metric == "motion"
            || metric == "frames" || metric == "span";
        if (!metricOk || !lowOk) {
            return {"ERR METRIC"};
        }
        if (!highOk || low > high) {
            return {"ERR RANGE"};
        }
        struct SceneRow {
            int value;
            std::string ident;
            int index;
            int start;
            int end;
        };
        std::vector<SceneRow> rows;
        for (const Video &video : store.videos) {
            std::vector<Scene> scenes = buildScenes(video);
            for (int index = 0; index < static_cast<int>(scenes.size()); ++index) {
                const Scene &scene = scenes[index];
                int value = sceneValue(scene, metric);
                if (value < low || value > high) {
                    continue;
                }
                rows.push_back(SceneRow{value, video.ident, index + 1, scene.start, scene.end});
            }
        }
        std::sort(rows.begin(), rows.end(), [](const SceneRow &a, const SceneRow &b) {
            if (a.value != b.value) {
                return a.value < b.value;
            }
            if (a.ident != b.ident) {
                return a.ident < b.ident;
            }
            return a.start < b.start;
        });
        std::vector<std::string> lines;
        lines.push_back("COUNT " + std::to_string(rows.size()));
        for (const SceneRow &row : rows) {
            lines.push_back("Q " + row.ident + " " + std::to_string(row.index) + " "
                + std::to_string(row.start) + " " + std::to_string(row.end) + " "
                + std::to_string(row.value));
        }
        return lines;
    }
    return {"ERR ARG"};
}

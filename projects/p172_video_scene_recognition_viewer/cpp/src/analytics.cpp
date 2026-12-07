#include "app.hpp"

#include <algorithm>
#include <string>

int medianValue(std::vector<int> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    std::size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

std::string summaryRow(const std::string &label, const std::vector<const Video *> &videos) {
    int frameCount = 0;
    int sceneCount = 0;
    int brightTotal = 0;
    int peak = 0;
    int duration = 0;
    std::vector<int> spans;
    for (const Video *video : videos) {
        frameCount += static_cast<int>(video->frames.size());
        std::vector<Scene> scenes = buildScenes(*video);
        sceneCount += static_cast<int>(scenes.size());
        duration += video->duration;
        for (const Frame &frame : video->frames) {
            brightTotal += frame.brightness;
            if (frame.motion > peak) {
                peak = frame.motion;
            }
        }
        for (const Scene &scene : scenes) {
            spans.push_back(scene.span());
        }
    }
    if (frameCount == 0) {
        return "";
    }
    int spanTotal = 0;
    for (int span : spans) {
        spanTotal += span;
    }
    int meanSpan = spanTotal / static_cast<int>(spans.size());
    std::string row = "STATS " + label + " " + std::to_string(videos.size()) + " "
        + std::to_string(frameCount) + " " + std::to_string(sceneCount) + " "
        + std::to_string(duration) + " " + std::to_string(brightTotal / frameCount) + " "
        + std::to_string(peak) + " " + std::to_string(meanSpan) + " "
        + std::to_string(medianValue(spans));
    return row;
}

std::vector<std::string> handleStats(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return {"ERR SYNTAX"};
    }
    std::string row;
    if (upperText(args[0]) == "ALL") {
        std::vector<const Video *> videos;
        for (const Video &video : store.videos) {
            videos.push_back(&video);
        }
        row = summaryRow("ALL", videos);
    } else {
        const Video *video = store.findVideo(args[0]);
        if (video == nullptr) {
            return {"ERR NOTFOUND"};
        }
        row = summaryRow(video->ident, {video});
    }
    if (row.empty()) {
        return {"ERR NOFRAMES"};
    }
    return {row};
}

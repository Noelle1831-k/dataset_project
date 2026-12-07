#include "app.hpp"

#include <algorithm>
#include <cstdlib>

int Scene::span() const {
    return end - start + 1;
}

Video *Store::findVideo(const std::string &ident) {
    for (auto &video : videos) {
        if (video.ident == ident) {
            return &video;
        }
    }
    return nullptr;
}

const Video *Store::findVideo(const std::string &ident) const {
    for (const auto &video : videos) {
        if (video.ident == ident) {
            return &video;
        }
    }
    return nullptr;
}

Frame *Store::findFrame(Video &video, int ts) {
    for (auto &frame : video.frames) {
        if (frame.ts == ts) {
            return &frame;
        }
    }
    return nullptr;
}

Snapshot Store::snapshot() const {
    Snapshot snap;
    snap.videos = videos;
    return snap;
}

void Store::restore(const Snapshot &snap) {
    videos = snap.videos;
}

int hueDistance(int a, int b) {
    int diff = std::abs(a - b);
    if (diff > 180) {
        diff = 360 - diff;
    }
    return diff;
}

std::vector<Scene> buildScenes(const Video &video) {
    std::vector<Frame> frames = video.frames;
    std::sort(frames.begin(), frames.end(), [](const Frame &a, const Frame &b) {
        return a.ts < b.ts;
    });
    if (frames.empty()) {
        return {};
    }
    std::vector<int> starts;
    for (int i = 0; i < static_cast<int>(frames.size()); ++i) {
        if (i == 0) {
            starts.push_back(i);
            continue;
        }
        const Frame &frame = frames[i];
        const Frame &prev = frames[i - 1];
        bool changed = std::abs(frame.brightness - prev.brightness) >= BRIGHT_DELTA;
        changed = changed || frame.motion >= MOTION_SPIKE;
        changed = changed || hueDistance(frame.hue, prev.hue) >= HUE_DELTA;
        if (changed) {
            starts.push_back(i);
        }
    }
    std::vector<Scene> scenes;
    for (int pos = 0; pos < static_cast<int>(starts.size()); ++pos) {
        int beginIndex = starts[pos];
        int endIndex = pos + 1 < static_cast<int>(starts.size()) ? starts[pos + 1] - 1
                                                                 : static_cast<int>(frames.size()) - 1;
        int begin = frames[beginIndex].ts;
        int finish = video.duration - 1;
        if (pos + 1 < static_cast<int>(starts.size())) {
            finish = frames[starts[pos + 1]].ts - 1;
        }
        int totalBright = 0;
        int totalHue = 0;
        int peak = 0;
        int count = endIndex - beginIndex + 1;
        for (int i = beginIndex; i <= endIndex; ++i) {
            totalBright += frames[i].brightness;
            totalHue += frames[i].hue;
            peak = std::max(peak, frames[i].motion);
        }
        Scene scene{begin, finish, count, totalBright / count, peak, totalHue / count};
        scenes.push_back(scene);
    }
    return scenes;
}

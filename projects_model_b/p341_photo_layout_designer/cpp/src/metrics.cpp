#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

vector<Frame> collect_frames(const Layout &layout) {
    vector<Frame> frames;
    frames.reserve(layout.frames.size());
    for (const auto &entry : layout.frames) {
        frames.push_back(entry.second);
    }
    return frames;
}

Metrics evaluate_metrics(const Layout &layout) {
    Metrics result;
    vector<Frame> frames = collect_frames(layout);
    result.frames = static_cast<int>(frames.size());
    result.canvas = layout.area();
    for (size_t i = 0; i < frames.size(); ++i) {
        result.total += frames[i].area();
        result.border_px += frames[i].ring_px();
    }
    result.used = std::min(result.total, result.canvas);
    result.coverage = result.canvas <= 0 ? 0 : (result.used * 10000) / result.canvas;
    if (result.frames > 0) {
        result.mean = result.total / result.frames;
    }
    vector<i64> areas;
    areas.reserve(frames.size());
    for (size_t i = 0; i < frames.size(); ++i) {
        areas.push_back(frames[i].area());
    }
    std::sort(areas.begin(), areas.end());
    if (!areas.empty()) {
        size_t mid = areas.size() / 2;
        if (areas.size() % 2 == 1) {
            result.median = areas[mid];
        } else {
            result.median = (areas[mid - 1] + areas[mid]) / 2;
        }
    }
    if (result.mean > 0) {
        for (size_t i = 0; i < frames.size(); ++i) {
            i64 area = frames[i].area();
            if (area * 2 < result.mean) {
                ++result.small;
            }
            if (area > 2 * result.mean) {
                ++result.large;
            }
        }
    }
    return result;
}

string format_frame(const string &layout_id, const Frame &frame) {
    ostringstream out;
    pair<int, int> center = frame.center();
    out << "FRAME " << layout_id << " " << frame.photo
        << " x=" << frame.x << " y=" << frame.y
        << " w=" << frame.w << " h=" << frame.h
        << " border=" << frame.border << " z=" << frame.zorder
        << " area=" << frame.area()
        << " center=" << center.first << "," << center.second;
    return out.str();
}

string format_fit(const Layout &layout) {
    Metrics stats = evaluate_metrics(layout);
    ostringstream out;
    out << "FIT " << layout.ident << " frames=" << stats.frames
        << " coverage_bps=" << stats.coverage
        << " used_px=" << stats.used
        << " free_px=" << (stats.canvas - stats.used);
    return out.str();
}

string format_rank(int index, const Frame &frame) {
    ostringstream out;
    out << "RANK " << index << " " << frame.photo
        << " area=" << frame.area()
        << " border=" << frame.border
        << " z=" << frame.zorder;
    return out.str();
}

string format_report(const Layout &layout, int bordered, const Frame *hero) {
    Metrics stats = evaluate_metrics(layout);
    string hero_id = hero == nullptr ? string("-") : hero->photo;
    ostringstream out;
    out << "REPORT " << layout.ident
        << " canvas=" << layout.width << "x" << layout.height
        << " frames=" << stats.frames
        << " used_px=" << stats.used
        << " coverage_bps=" << stats.coverage
        << " mean_area=" << stats.mean
        << " median_area=" << stats.median
        << " border_px=" << stats.border_px
        << " bordered=" << bordered
        << " hero=" << hero_id
        << " small=" << stats.small
        << " large=" << stats.large;
    return out.str();
}

}  // namespace engine

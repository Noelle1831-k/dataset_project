#include "common.hpp"
using namespace std;
namespace engine {

bool dom_valid_field(const string& name, i64 value) {
    if (name == "duration") return value >= 100 && value <= 600000;
    if (name == "fps") return value >= 1 && value <= 240;
    if (name == "width") return value >= 16 && value <= 7680;
    if (name == "height") return value >= 16 && value <= 4320;
    if (name == "bitrate") return value >= 100 && value <= 200000;
    if (name == "quality") return value >= 0 && value <= 1000;
    return false;
}

Project dom_assemble(const string& pid, const vector<string>& ids, const string& mode,
                     i64 requested, const unordered_map<string, Clip>& clips) {
    vector<const Clip*> selected;
    for (const string& id : ids) selected.push_back(&clips.at(id));
    i64 total = 0;
    for (const Clip* clip : selected) total += clip->duration;
    int clamped = 0;
    i64 penalty = 0;
    for (size_t i = 0; i + 1 < selected.size(); ++i) {
        const Clip& left = *selected[i];
        const Clip& right = *selected[i + 1];
        int capDiv = mode == "fade" ? 2 : 3;
        i64 cap = min(left.duration, right.duration) / capDiv;
        i64 overlap = mode == "cut" ? 0 : min(requested, cap);
        if (mode != "cut" && overlap < requested) ++clamped;
        total -= overlap;
        i64 pixelDiff = llabs(static_cast<i64>(left.width) * left.height -
                              static_cast<i64>(right.width) * right.height);
        penalty += min<i64>(1200, pixelDiff / 500);
        penalty += min<i64>(600, llabs(static_cast<i64>(left.bitrate) - right.bitrate) / 25);
        penalty += llabs(static_cast<i64>(left.fps) - right.fps) * 20;
    }
    i64 qualitySum = 0;
    for (const Clip* clip : selected) qualitySum += clip->quality;
    i64 meanQuality = qualitySum / static_cast<i64>(selected.size());
    i64 bonus = mode == "fade" ? 120 : (mode == "wipe" ? 80 : 0);
    i64 rawSmooth = meanQuality * 10 - penalty + bonus;
    Project project;
    project.id = pid;
    project.clipIds = ids;
    project.mode = mode;
    project.requested = requested;
    project.total = total;
    project.smooth = static_cast<int>(max<i64>(0, min<i64>(10000, rawSmooth)));
    project.clamped = clamped;
    vector<string> tags;
    if (total > 180000) tags.push_back("LONG_FORM");
    if (project.smooth < 6000) tags.push_back("LOW_SMOOTHNESS");
    if (!tags.empty()) {
        project.alerts.clear();
        for (size_t i = 0; i < tags.size(); ++i) {
            if (i) project.alerts += "|";
            project.alerts += tags[i];
        }
    }
    return project;
}
}

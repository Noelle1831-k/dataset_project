#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

constexpr i64 kFpsLow = 1;
constexpr i64 kFpsHigh = 120;
constexpr i64 kConfHigh = 10000;
constexpr i64 kCountHigh = 1000;
constexpr i64 kDwellHigh = 600000;
constexpr i64 kMotionHigh = 1000;

}  // namespace

Feed engine::dom_build_feed(const string &cam_raw, const string &zone_raw,
                            const string &fps_raw, const string &conf_raw) {
    Feed feed;
    feed.cam = lex_label(cam_raw, "cam");
    feed.zone = lex_label(zone_raw, "zone");
    feed.fps = lex_int(fps_raw, kFpsLow, kFpsHigh, "fps");
    feed.conf = lex_int(conf_raw, 0, kConfHigh, "conf");
    return feed;
}

Window engine::dom_window(const string &cls_raw, const string &conf_raw,
                          const string &count_raw, const string &dwell_raw,
                          const string &motion_raw) {
    Window window;
    window.cls = lex_label(cls_raw, "cls");
    window.conf = lex_int(conf_raw, 0, kConfHigh, "conf");
    window.count = lex_int(count_raw, 0, kCountHigh, "count");
    window.dwell = lex_int(dwell_raw, 0, kDwellHigh, "dwell");
    window.motion = lex_int(motion_raw, 0, kMotionHigh, "motion");
    return window;
}

Aggregate *engine::dom_aggregate(Feed &feed, const string &cls) {
    auto it = feed.aggs.find(cls);
    if (it == feed.aggs.end()) {
        Aggregate fresh;
        fresh.cls = cls;
        it = feed.aggs.emplace(cls, fresh).first;
    }
    return &it->second;
}

vector<i64> engine::dom_totals(const Feed &feed, const string *cls) {
    if (cls == nullptr) {
        return {feed.count, feed.dwell, feed.motion};
    }
    auto it = feed.aggs.find(*cls);
    if (it == feed.aggs.end()) {
        return {0, 0, 0};
    }
    return {it->second.count, it->second.dwell, it->second.motion};
}

bool engine::dom_accepts(const Feed &feed, i64 obs) {
    return obs >= feed.conf;
}

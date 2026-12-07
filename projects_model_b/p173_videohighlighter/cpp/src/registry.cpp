#include "common.hpp"

using namespace std;
using namespace engine;

i64 Video::total_score() const {
    i64 total = 0;
    for (const auto &entry : segments) {
        total += entry.second.score;
    }
    return total;
}

void Registry::add_video(const Video &video) {
    videos[video.id] = video;
}

Video *Registry::get_video(const string &video_id) {
    auto found = videos.find(video_id);
    if (found == videos.end()) {
        return nullptr;
    }
    return &found->second;
}

const Video *Registry::get_video(const string &video_id) const {
    auto found = videos.find(video_id);
    if (found == videos.end()) {
        return nullptr;
    }
    return &found->second;
}

int Registry::video_count() const {
    return static_cast<int>(videos.size());
}

i64 Registry::segment_count() const {
    i64 total = 0;
    for (const auto &entry : videos) {
        total += entry.second.count();
    }
    return total;
}

Registry Registry::clone() const {
    Registry copy;
    for (const auto &entry : videos) {
        Video video = make_video(entry.second.id, entry.second.duration);
        for (const auto &segment_entry : entry.second.segments) {
            const Segment &source = segment_entry.second;
            video.segments[source.sid] =
                make_segment(source.sid, source.start, source.end, source.score);
        }
        copy.add_video(video);
    }
    return copy;
}

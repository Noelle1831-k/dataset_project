#include "common.hpp"

using namespace std;
using namespace engine;

Video engine::make_video(const string &video_id, i64 duration) {
    Video video;
    video.id = video_id;
    video.duration = duration;
    return video;
}

Segment engine::make_segment(const string &sid, i64 start, i64 end, i64 score) {
    Segment segment;
    segment.sid = sid;
    segment.start = start;
    segment.end = end;
    segment.score = score;
    return segment;
}

bool engine::valid_duration(i64 duration) {
    return duration >= DURATION_MIN && duration <= DURATION_MAX;
}

bool engine::valid_score(i64 score) {
    return score >= SCORE_MIN && score <= SCORE_MAX;
}

bool engine::valid_interval(i64 start, i64 end, i64 duration) {
    return start >= 0 && start < end && end <= duration &&
           end - start >= SEGMENT_MIN_MS;
}

Segment *engine::find_segment(Video &video, const string &sid) {
    auto found = video.segments.find(sid);
    if (found == video.segments.end()) {
        return nullptr;
    }
    return &found->second;
}

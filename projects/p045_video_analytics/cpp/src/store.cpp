#include "app.hpp"

Video make_video(const std::string &vid, const std::string &camera, const std::string &kind, long long duration) {
    Video video;
    video.vid = vid;
    video.camera = camera;
    video.kind = kind;
    video.duration = duration;
    video.moves = 0;
    video.path = 0;
    video.posx = 0;
    video.posy = 0;
    return video;
}

Segment make_segment(int sid, const std::string &action, const std::string &obj, int count, int start, int end) {
    Segment seg;
    seg.sid = sid;
    seg.action = action;
    seg.obj = obj;
    seg.count = count;
    seg.start = start;
    seg.end = end;
    return seg;
}

Video clone_video(const Video &video) {
    Video copy;
    copy.vid = video.vid;
    copy.camera = video.camera;
    copy.kind = video.kind;
    copy.duration = video.duration;
    copy.moves = video.moves;
    copy.path = video.path;
    copy.posx = video.posx;
    copy.posy = video.posy;
    for (size_t i = 0; i < video.segs.size(); ++i) {
        copy.segs.push_back(video.segs[i]);
    }
    return copy;
}

long long total_objects(const Video &video) {
    long long total = 0;
    for (size_t i = 0; i < video.segs.size(); ++i) {
        total += video.segs[i].count;
    }
    return total;
}

int segment_count(const Video &video) {
    return static_cast<int>(video.segs.size());
}

void store_insert(Store &st, const Video &video) {
    st.videos[video.vid] = clone_video(video);
}

bool store_remove(Store &st, const std::string &vid) {
    std::map<std::string, Video>::iterator it = st.videos.find(vid);
    if (it == st.videos.end()) {
        return false;
    }
    st.videos.erase(it);
    return true;
}

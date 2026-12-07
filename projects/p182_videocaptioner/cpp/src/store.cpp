#include "app.hpp"

Store new_store() {
    Store st;
    st.next_sid = 1;
    st.seg_count = 0;
    return st;
}

Video *get_video(Store &st, const std::string &vid) {
    std::map<std::string, Video>::iterator it = st.videos.find(vid);
    if (it == st.videos.end()) {
        return nullptr;
    }
    return &it->second;
}

Segment *get_segment(Store &st, int sid) {
    for (int index = 0; index < static_cast<int>(st.order.size()); index += 1) {
        Video &video = st.videos[st.order[index]];
        for (int spot = 0; spot < static_cast<int>(video.segs.size()); spot += 1) {
            if (video.segs[spot].sid == sid) {
                return &video.segs[spot];
            }
        }
    }
    return nullptr;
}

bool insert_segment(Store &st, const Segment &seg) {
    Video *video = get_video(st, seg.vid);
    if (video == nullptr) {
        return false;
    }
    video->segs.push_back(seg);
    st.seg_count += 1;
    return true;
}

bool remove_segment(Store &st, int sid, Segment &out) {
    for (int index = 0; index < static_cast<int>(st.order.size()); index += 1) {
        Video &video = st.videos[st.order[index]];
        for (int spot = 0; spot < static_cast<int>(video.segs.size()); spot += 1) {
            if (video.segs[spot].sid == sid) {
                out = video.segs[spot];
                video.segs.erase(video.segs.begin() + spot);
                st.seg_count -= 1;
                return true;
            }
        }
    }
    return false;
}

bool add_video(Store &st, const Video &video) {
    st.videos[video.vid] = video;
    st.order.push_back(video.vid);
    return true;
}

bool drop_video(Store &st, const std::string &vid) {
    std::map<std::string, Video>::iterator it = st.videos.find(vid);
    if (it == st.videos.end()) {
        return false;
    }
    st.seg_count -= static_cast<int>(it->second.segs.size());
    st.videos.erase(it);
    for (int index = 0; index < static_cast<int>(st.order.size()); index += 1) {
        if (st.order[index] == vid) {
            st.order.erase(st.order.begin() + index);
            break;
        }
    }
    return true;
}

std::vector<Segment> sorted_segments(const Video &video) {
    std::vector<Segment> segs = video.segs;
    std::sort(segs.begin(), segs.end(), [](const Segment &left, const Segment &right) {
        if (left.start != right.start) {
            return left.start < right.start;
        }
        return left.sid < right.sid;
    });
    return segs;
}

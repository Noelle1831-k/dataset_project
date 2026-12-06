#include "app.hpp"

bool rank_less(const Video &left, const Video &right) {
    long long left_objects = total_objects(left);
    long long right_objects = total_objects(right);
    if (left_objects != right_objects) {
        return left_objects > right_objects;
    }
    int left_segs = segment_count(left);
    int right_segs = segment_count(right);
    if (left_segs != right_segs) {
        return left_segs > right_segs;
    }
    if (left.duration != right.duration) {
        return left.duration < right.duration;
    }
    return left.vid < right.vid;
}

bool video_selected(const Video &video, const std::string &kind) {
    if (kind == "ALL") {
        return true;
    }
    return video.kind == kind;
}

std::vector<Video> order_videos(const std::vector<Video> &videos) {
    std::vector<Video> ordered;
    for (size_t i = 0; i < videos.size(); ++i) {
        ordered.push_back(videos[i]);
    }
    std::sort(ordered.begin(), ordered.end(), rank_less);
    return ordered;
}

std::vector<std::string> rank_lines(const std::vector<Video> &ordered, long long k) {
    std::vector<std::string> lines;
    long long count = 0;
    for (size_t i = 0; i < ordered.size(); ++i) {
        if (count >= k) {
            break;
        }
        const Video &video = ordered[i];
        lines.push_back("RANK " + video.vid + " " + std::to_string(total_objects(video))
            + " " + std::to_string(segment_count(video)) + " " + std::to_string(video.duration));
        count += 1;
    }
    lines.push_back("END " + std::to_string(count));
    return lines;
}

std::string handle_rank(Store &st, const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return "ERR ARGS";
    }
    std::string kind = parse_kind(tokens[1]);
    if (tokens[1] == "ALL") {
        kind = "ALL";
    }
    if (kind.empty()) {
        return "ERR ARGS";
    }
    long long k = 0;
    if (!parse_range(tokens[2], 1, 100000, k)) {
        return "ERR ARGS";
    }
    std::vector<Video> picked;
    for (std::map<std::string, Video>::iterator it = st.videos.begin(); it != st.videos.end(); ++it) {
        if (video_selected(it->second, kind)) {
            picked.push_back(it->second);
        }
    }
    std::vector<Video> ordered = order_videos(picked);
    std::vector<std::string> lines = rank_lines(ordered, k);
    std::string out;
    for (size_t i = 0; i < lines.size(); ++i) {
        if (i > 0) {
            out += "\n";
        }
        out += lines[i];
    }
    return out;
}

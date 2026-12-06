#include "app.hpp"

bool segment_less(const Segment &left, const Segment &right) {
    if (left.start != right.start) {
        return left.start < right.start;
    }
    if (left.end != right.end) {
        return left.end < right.end;
    }
    return left.sid < right.sid;
}

std::vector<Segment> sort_segments(const std::vector<Segment> &segs) {
    std::vector<Segment> ordered = segs;
    std::sort(ordered.begin(), ordered.end(), segment_less);
    return ordered;
}

std::string format_segment(const Segment &seg) {
    long long dur = static_cast<long long>(seg.end) - static_cast<long long>(seg.start);
    return "SEG " + std::to_string(seg.sid) + " " + seg.action + " " + seg.obj + " "
        + std::to_string(seg.count) + " " + std::to_string(seg.start) + " "
        + std::to_string(seg.end) + " " + std::to_string(dur);
}

std::vector<std::string> list_lines(const Video &video) {
    std::vector<std::string> lines;
    std::vector<Segment> ordered = sort_segments(video.segs);
    for (size_t i = 0; i < ordered.size(); ++i) {
        lines.push_back(format_segment(ordered[i]));
    }
    lines.push_back("END " + std::to_string(ordered.size()));
    return lines;
}

std::string handle_list(Store &st, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return "ERR ARGS";
    }
    if (!valid_name(tokens[1])) {
        return "ERR ARGS";
    }
    std::map<std::string, Video>::iterator it = st.videos.find(tokens[1]);
    if (it == st.videos.end()) {
        return "ERR NO_VID";
    }
    std::vector<std::string> lines = list_lines(it->second);
    std::string out;
    for (size_t i = 0; i < lines.size(); ++i) {
        if (i > 0) {
            out += "\n";
        }
        out += lines[i];
    }
    return out;
}

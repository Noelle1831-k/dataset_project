#include "app.hpp"

namespace {
std::string error_args() {
    return "ERR ARGS";
}
}

bool dispatch_mutation(Store &st, const std::vector<std::string> &tokens, std::string &out) {
    const std::string command = tokens[0];
    if (command == "ADDVID") {
        if (tokens.size() != 5) {
            out = error_args();
            return true;
        }
        std::string kind = parse_kind(tokens[3]);
        long long duration = 0;
        bool duration_ok = parse_range(tokens[4], 1, 86400000, duration);
        if (!valid_name(tokens[1]) || !valid_name(tokens[2])) {
            out = error_args();
            return true;
        }
        if (kind.empty() || !duration_ok) {
            out = error_args();
            return true;
        }
        if (st.videos.find(tokens[1]) != st.videos.end()) {
            out = "ERR DUP_VID";
            return true;
        }
        Video video = make_video(tokens[1], tokens[2], kind, duration);
        store_insert(st, video);
        record_mutation(st, "ADDVID", tokens[1], false, nullptr);
        out = "OK ADDVID " + tokens[1];
        return true;
    }
    if (command == "ADDSEG") {
        if (tokens.size() != 7) {
            out = error_args();
            return true;
        }
        long long count = 0;
        long long start = 0;
        long long end = 0;
        bool numbers_ok = parse_range(tokens[4], 1, 1000, count);
        numbers_ok = parse_range(tokens[5], 0, 86400000, start) && numbers_ok;
        numbers_ok = parse_range(tokens[6], 0, 86400000, end) && numbers_ok;
        if (!valid_name(tokens[1]) || !valid_name(tokens[2]) || !valid_name(tokens[3])) {
            out = error_args();
            return true;
        }
        if (!numbers_ok) {
            out = error_args();
            return true;
        }
        std::map<std::string, Video>::iterator it = st.videos.find(tokens[1]);
        if (it == st.videos.end()) {
            out = "ERR NO_VID";
            return true;
        }
        Video &video = it->second;
        if (start >= end || end > video.duration) {
            out = "ERR RANGE";
            return true;
        }
        Video snapshot = clone_video(video);
        int sid = st.next_sid;
        st.next_sid += 1;
        video.segs.push_back(make_segment(sid, tokens[2], tokens[3], static_cast<int>(count), static_cast<int>(start), static_cast<int>(end)));
        record_mutation(st, "ADDSEG", tokens[1], true, &snapshot);
        out = "OK SEG " + std::to_string(sid);
        return true;
    }
    if (command == "MOVE") {
        if (tokens.size() != 4) {
            out = error_args();
            return true;
        }
        long long dx = 0;
        long long dy = 0;
        bool dx_ok = parse_range(tokens[2], -100000, 100000, dx);
        bool dy_ok = parse_range(tokens[3], -100000, 100000, dy);
        if (!valid_name(tokens[1])) {
            out = error_args();
            return true;
        }
        if (!dx_ok || !dy_ok) {
            out = error_args();
            return true;
        }
        std::map<std::string, Video>::iterator it = st.videos.find(tokens[1]);
        if (it == st.videos.end()) {
            out = "ERR NO_VID";
            return true;
        }
        Video &video = it->second;
        Video snapshot = clone_video(video);
        long long dx_abs = dx < 0 ? -dx : dx;
        long long dy_abs = dy < 0 ? -dy : dy;
        video.path = video.path + dx_abs + dy_abs;
        video.posx = video.posx + dx;
        video.posy = video.posy + dy;
        video.moves = video.moves + 1;
        record_mutation(st, "MOVE", tokens[1], true, &snapshot);
        out = "OK MOVE " + tokens[1] + " " + std::to_string(video.path) + " "
            + std::to_string(video.posx) + " " + std::to_string(video.posy);
        return true;
    }
    if (command == "DELVID") {
        if (tokens.size() != 2) {
            out = error_args();
            return true;
        }
        if (!valid_name(tokens[1])) {
            out = error_args();
            return true;
        }
        std::map<std::string, Video>::iterator it = st.videos.find(tokens[1]);
        if (it == st.videos.end()) {
            out = "ERR NO_VID";
            return true;
        }
        Video snapshot = clone_video(it->second);
        int removed = segment_count(it->second);
        store_remove(st, tokens[1]);
        record_mutation(st, "DELVID", tokens[1], true, &snapshot);
        out = "OK DEL " + tokens[1] + " " + std::to_string(removed);
        return true;
    }
    if (command == "UNDO") {
        if (tokens.size() != 2) {
            out = error_args();
            return true;
        }
        long long n = 0;
        if (!parse_range(tokens[1], 1, 100000, n)) {
            out = error_args();
            return true;
        }
        long long applied = apply_undo(st, n);
        out = "OK UNDO " + std::to_string(applied);
        return true;
    }
    return false;
}

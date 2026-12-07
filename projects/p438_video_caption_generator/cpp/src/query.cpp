/* LIST filtering, range scans and deterministic row formatting. */

#include "app.hpp"

bool matches(const Video &video, const string &selector, long long minimum) {
    if (selector != "*" && video.lang != selector) {
        return false;
    }
    if (video.score < minimum) {
        return false;
    }
    return true;
}

vector<Video> scan_range(const Store &store, const string &selector, long long minimum) {
    vector<Video> found;
    for (const Video &video : all_videos(store)) {
        if (matches(video, selector, minimum)) {
            found.push_back(video);
        }
    }
    return found;
}

long long segment_window(const Video &video, long long lo, long long hi) {
    long long total = 0;
    size_t idx = 0;
    while (idx < video.segs.size()) {
        const Segment &seg = video.segs[idx];
        if (seg.start >= lo && seg.end <= hi) {
            total += 1;
        }
        idx += 1;
    }
    return total;
}

string format_video(const Video &video) {
    string flag = video.generated ? "1" : "0";
    return "VID " + video.vid + " " + video.lang + " " + to_string(video.dur) +
           " " + to_string(seg_count(video)) + " " + flag + " " +
           to_string(video.score);
}

vector<string> handle_list(Store &store, const vector<string> &args) {
    if (args.size() != 2u) {
        return vector<string>{"ERR ARG"};
    }
    string selector;
    if (!parse_selector(args[0], selector)) {
        return vector<string>{"ERR ARG"};
    }
    long long minimum = 0;
    if (!parse_int(args[1], minimum)) {
        return vector<string>{"ERR ARG"};
    }
    if (minimum < BASE_MIN || minimum > BASE_MAX) {
        return vector<string>{"ERR ARG"};
    }
    vector<Video> rows = scan_range(store, selector, minimum);
    vector<string> out;
    out.push_back("OK LIST " + to_string(static_cast<long long>(rows.size())));
    for (const Video &video : rows) {
        out.push_back(format_video(video));
    }
    return out;
}

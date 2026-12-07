#include "app.hpp"

using namespace std;

static long long total_area(const vector<Frame> &frames) {
    long long total = 0;
    for (size_t i = 0; i < frames.size(); i += 1) {
        total += (long long)frame_area(frames[i]);
    }
    return total;
}

static long long mean_area(long long total, int count) {
    if (count == 0) {
        return 0;
    }
    return total / count;
}

static int median_area(const vector<Frame> &frames) {
    if (frames.empty()) {
        return 0;
    }
    vector<Frame> ordered = sort_frames(frames, "area");
    int pick = ((int)ordered.size() - 1) / 2;
    return frame_area(ordered[(size_t)pick]);
}

static int max_border(const vector<Frame> &frames) {
    int best = 0;
    for (size_t i = 0; i < frames.size(); i += 1) {
        if (frames[i].border > best) {
            best = frames[i].border;
        }
    }
    return best;
}

static int covered_bp(const Store &st, const vector<Frame> &frames) {
    long long cap = (long long)st.canvas_w * (long long)st.canvas_h;
    if (cap <= 0) {
        return 0;
    }
    long long bp = (total_area(frames) * 10000LL) / cap;
    if (bp > 10000LL) {
        return 10000;
    }
    return (int)bp;
}

static string style_breakdown(const vector<Frame> &frames) {
    if (frames.empty()) {
        return "-";
    }
    static const char *styles[] = {"artistic", "classic", "modern"};
    string out;
    for (int s = 0; s < 3; s += 1) {
        string style = styles[s];
        int seen = 0;
        for (size_t i = 0; i < frames.size(); i += 1) {
            if (frames[i].style == style) {
                seen += 1;
            }
        }
        if (seen > 0) {
            if (!out.empty()) {
                out += ",";
            }
            out += style + ":" + to_string(seen);
        }
    }
    return out;
}

string cmd_stats(Store &st) {
    if (!st.has_canvas) {
        return "ERR NO_CANVAS";
    }
    int count = (int)st.frames.size();
    long long total = total_area(st.frames);
    long long mean = mean_area(total, count);
    int median = median_area(st.frames);
    int border = max_border(st.frames);
    int bp = covered_bp(st, st.frames);
    string styles = style_breakdown(st.frames);
    string line = "OK STATS " + to_string(count) + " " + to_string(total) + " " +
                  to_string(bp) + " " + to_string(mean) + " " + to_string(median) + " " +
                  to_string(border) + " " + styles;
    return line;
}

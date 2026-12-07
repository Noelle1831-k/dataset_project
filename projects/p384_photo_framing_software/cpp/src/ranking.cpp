#include "app.hpp"

using namespace std;

int key_value(const Frame &frame, const string &sortkey) {
    if (sortkey == "x") {
        return frame.x;
    }
    if (sortkey == "y") {
        return frame.y;
    }
    if (sortkey == "area") {
        return frame_area(frame);
    }
    if (sortkey == "border") {
        return frame.border;
    }
    return frame.id;
}

static int compare_frames(const Frame &a, const Frame &b, const string &sortkey) {
    int ka = key_value(a, sortkey);
    int kb = key_value(b, sortkey);
    if (ka < kb) {
        return -1;
    }
    if (ka > kb) {
        return 1;
    }
    if (a.id < b.id) {
        return -1;
    }
    if (a.id > b.id) {
        return 1;
    }
    return 0;
}

vector<Frame> sort_frames(const vector<Frame> &frames, const string &sortkey) {
    vector<Frame> out = frames;
    for (size_t i = 1; i < out.size(); i += 1) {
        Frame cur = out[i];
        int j = (int)i - 1;
        while (j >= 0) {
            if (compare_frames(out[(size_t)j], cur, sortkey) <= 0) {
                break;
            }
            out[(size_t)(j + 1)] = out[(size_t)j];
            j -= 1;
        }
        out[(size_t)(j + 1)] = cur;
    }
    return out;
}

vector<Frame> top_k(const vector<Frame> &frames, const string &sortkey, int k) {
    vector<Frame> ordered = sort_frames(frames, sortkey);
    if (k >= (int)ordered.size()) {
        return ordered;
    }
    if (k <= 0) {
        return vector<Frame>();
    }
    return vector<Frame>(ordered.begin(), ordered.begin() + k);
}

int rank_position(const vector<Frame> &frames, int fid, const string &sortkey) {
    vector<Frame> ordered = sort_frames(frames, sortkey);
    int pos = 0;
    for (size_t i = 0; i < ordered.size(); i += 1) {
        pos += 1;
        if (ordered[i].id == fid) {
            return pos;
        }
    }
    return 0;
}

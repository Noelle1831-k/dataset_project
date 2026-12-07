#include "app.hpp"

using namespace std;

static vector<Frame> select_frames(const Store &st, const string &style_filter, int min_border) {
    vector<Frame> picked;
    for (size_t i = 0; i < st.frames.size(); i += 1) {
        const Frame &frame = st.frames[i];
        if (style_filter != "*" && frame.style != style_filter) {
            continue;
        }
        if (frame.border < min_border) {
            continue;
        }
        picked.push_back(frame);
    }
    return picked;
}

vector<string> cmd_list(Store &st, const vector<string> &tokens) {
    vector<string> lines;
    if (!st.has_canvas) {
        lines.push_back("ERR NO_CANVAS");
        return lines;
    }
    if (tokens.size() != 4) {
        lines.push_back("ERR ARG");
        return lines;
    }
    const string &key = tokens[1];
    if (!valid_sort(key)) {
        lines.push_back("ERR SORT");
        return lines;
    }
    const string &style_filter = tokens[2];
    if (style_filter != "*" && !valid_style(style_filter)) {
        lines.push_back("ERR STYLE");
        return lines;
    }
    int min_border = 0;
    if (!parse_uint(tokens[3], min_border)) {
        lines.push_back("ERR ARG");
        return lines;
    }
    vector<Frame> picked = select_frames(st, style_filter, min_border);
    vector<Frame> ordered = sort_frames(picked, key);
    lines.push_back("OK LIST " + to_string(ordered.size()));
    for (size_t i = 0; i < ordered.size(); i += 1) {
        lines.push_back(frame_line(ordered[i]));
    }
    return lines;
}

vector<int> find_by_style(const Store &st, const string &style) {
    vector<int> hits;
    for (size_t i = 0; i < st.frames.size(); i += 1) {
        if (st.frames[i].style == style) {
            hits.push_back(st.frames[i].id);
        }
    }
    return hits;
}

vector<Frame> border_range(const Store &st, int low, int high) {
    vector<Frame> hits;
    for (size_t i = 0; i < st.frames.size(); i += 1) {
        const Frame &frame = st.frames[i];
        if (frame.border >= low && frame.border <= high) {
            hits.push_back(frame);
        }
    }
    return hits;
}

vector<int> overlapping(const Store &st, int x, int y, int w, int h) {
    vector<int> hits;
    for (size_t i = 0; i < st.frames.size(); i += 1) {
        const Frame &frame = st.frames[i];
        if (frame.x + frame.w < x) {
            continue;
        }
        if (frame.x > x + w) {
            continue;
        }
        if (frame.y + frame.h < y) {
            continue;
        }
        if (frame.y > y + h) {
            continue;
        }
        hits.push_back(frame.id);
    }
    return hits;
}

#include "app.hpp"

using namespace std;

static HistoryEntry make_entry(const string &kind, int id, const Snapshot &before) {
    HistoryEntry entry;
    entry.kind = kind;
    entry.id = id;
    entry.before = before;
    entry.before.valid = true;
    entry.index = -1;
    entry.removed.id = 0;
    return entry;
}

string cmd_create(Store &st, const vector<string> &tokens) {
    if (tokens.size() != 4) {
        return "ERR ARG";
    }
    int width = 0;
    int height = 0;
    if (!parse_int(tokens[1], width) || !parse_int(tokens[2], height)) {
        return "ERR ARG";
    }
    if (!in_range(width, 1, 100000) || !in_range(height, 1, 100000)) {
        return "ERR ARG";
    }
    if (!is_name(tokens[3], 16)) {
        return "ERR BG";
    }
    st.reset_canvas(width, height, tokens[3]);
    return "OK CANVAS " + to_string(width) + " " + to_string(height) + " " + tokens[3] + " 0";
}

string cmd_frame(Store &st, const vector<string> &tokens) {
    if (!st.has_canvas) {
        return "ERR NO_CANVAS";
    }
    if (tokens.size() != 8) {
        return "ERR ARG";
    }
    if (!valid_style(tokens[1])) {
        return "ERR STYLE";
    }
    int x = 0;
    int y = 0;
    int w = 0;
    int h = 0;
    int border = 0;
    if (!parse_int(tokens[2], x) || !parse_int(tokens[3], y) || !parse_int(tokens[4], w) ||
        !parse_int(tokens[5], h) || !parse_int(tokens[6], border)) {
        return "ERR ARG";
    }
    if (!valid_effect(tokens[7])) {
        return "ERR EFFECT";
    }
    if (!in_range(w, 1, 100000) || !in_range(h, 1, 100000)) {
        return "ERR ARG";
    }
    if (!in_range(border, 0, 1000)) {
        return "ERR ARG";
    }
    if (!in_range(x, -100000, 100000) || !in_range(y, -100000, 100000)) {
        return "ERR ARG";
    }
    if (!st.fits(x, y, w, h)) {
        return "ERR BOUNDS";
    }
    Frame *frame = st.insert(tokens[1], x, y, w, h, border, tokens[7]);
    HistoryEntry entry = make_entry("frame", frame->id, Snapshot());
    entry.before.valid = false;
    st.history.push_back(entry);
    return "OK FRAME " + to_string(frame->id);
}

string cmd_move(Store &st, const vector<string> &tokens) {
    if (tokens.size() != 4) {
        return "ERR ARG";
    }
    int fid = 0;
    int dx = 0;
    int dy = 0;
    if (!parse_int(tokens[1], fid) || !parse_int(tokens[2], dx) || !parse_int(tokens[3], dy)) {
        return "ERR ARG";
    }
    Frame *frame = st.find(fid);
    if (frame == NULL) {
        return "ERR NOTFOUND";
    }
    Snapshot before = frame_snapshot(*frame);
    int nx = frame->x + dx;
    int ny = frame->y + dy;
    if (!st.fits(nx, ny, frame->w, frame->h)) {
        return "ERR BOUNDS";
    }
    frame->x = nx;
    frame->y = ny;
    st.history.push_back(make_entry("move", fid, before));
    return "OK MOVE " + to_string(fid) + " " + to_string(nx) + " " + to_string(ny);
}

string cmd_resize(Store &st, const vector<string> &tokens) {
    if (tokens.size() != 4) {
        return "ERR ARG";
    }
    int fid = 0;
    int w = 0;
    int h = 0;
    if (!parse_int(tokens[1], fid) || !parse_int(tokens[2], w) || !parse_int(tokens[3], h)) {
        return "ERR ARG";
    }
    if (!in_range(w, 1, 100000) || !in_range(h, 1, 100000)) {
        return "ERR ARG";
    }
    Frame *frame = st.find(fid);
    if (frame == NULL) {
        return "ERR NOTFOUND";
    }
    Snapshot before = frame_snapshot(*frame);
    if (!st.fits(frame->x, frame->y, w, h)) {
        return "ERR BOUNDS";
    }
    frame->w = w;
    frame->h = h;
    st.history.push_back(make_entry("resize", fid, before));
    return "OK RESIZE " + to_string(fid) + " " + to_string(w) + " " + to_string(h);
}

string cmd_effect(Store &st, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return "ERR ARG";
    }
    int fid = 0;
    if (!parse_int(tokens[1], fid)) {
        return "ERR ARG";
    }
    if (!valid_effect(tokens[2])) {
        return "ERR EFFECT";
    }
    Frame *frame = st.find(fid);
    if (frame == NULL) {
        return "ERR NOTFOUND";
    }
    Snapshot before = frame_snapshot(*frame);
    frame->effect = tokens[2];
    st.history.push_back(make_entry("effect", fid, before));
    return "OK EFFECT " + to_string(fid) + " " + tokens[2];
}

string cmd_delete(Store &st, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return "ERR ARG";
    }
    int fid = 0;
    if (!parse_int(tokens[1], fid)) {
        return "ERR ARG";
    }
    int idx = st.index_of(fid);
    if (idx < 0) {
        return "ERR NOTFOUND";
    }
    Frame removed = st.remove_at(idx);
    HistoryEntry entry = make_entry("delete", fid, Snapshot());
    entry.before.valid = false;
    entry.removed = removed;
    entry.index = idx;
    st.history.push_back(entry);
    return "OK DELETE " + to_string(fid);
}

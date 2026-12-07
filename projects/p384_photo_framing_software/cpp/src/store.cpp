#include "app.hpp"

using namespace std;

Store::Store() {
    reset_canvas(0, 0, "");
}

void Store::reset_canvas(int width, int height, const string &bg_name) {
    canvas_w = width;
    canvas_h = height;
    bg = bg_name;
    has_canvas = width > 0 && height > 0;
    frames.clear();
    history.clear();
    next_id = 1;
}

int Store::index_of(int fid) const {
    for (size_t i = 0; i < frames.size(); i += 1) {
        if (frames[i].id == fid) {
            return (int)i;
        }
    }
    return -1;
}

Frame *Store::find(int fid) {
    int idx = index_of(fid);
    if (idx < 0) {
        return NULL;
    }
    return &frames[(size_t)idx];
}

bool Store::fits(int x, int y, int w, int h) const {
    if (x < 0 || y < 0) {
        return false;
    }
    if (x + w > canvas_w) {
        return false;
    }
    if (y + h > canvas_h) {
        return false;
    }
    return true;
}

Frame *Store::insert(const string &style, int x, int y, int w, int h,
                     int border, const string &effect) {
    Frame frame;
    frame.id = next_id;
    frame.style = style;
    frame.x = x;
    frame.y = y;
    frame.w = w;
    frame.h = h;
    frame.border = border;
    frame.effect = effect;
    next_id += 1;
    frames.push_back(frame);
    return &frames.back();
}

Frame Store::remove_at(int idx) {
    Frame frame = frames[(size_t)idx];
    frames.erase(frames.begin() + idx);
    return frame;
}

int Store::capacity() const {
    return canvas_w * canvas_h;
}

int Store::count() const {
    return (int)frames.size();
}

int frame_area(const Frame &frame) {
    return frame.w * frame.h;
}

string frame_line(const Frame &frame) {
    string out = to_string(frame.id) + " " + frame.style + " " + to_string(frame.x) + " " +
                 to_string(frame.y) + " " + to_string(frame.w) + " " + to_string(frame.h) + " " +
                 to_string(frame.border) + " " + frame.effect;
    return out;
}

Snapshot frame_snapshot(const Frame &frame) {
    Snapshot snap;
    snap.valid = true;
    snap.style = frame.style;
    snap.x = frame.x;
    snap.y = frame.y;
    snap.w = frame.w;
    snap.h = frame.h;
    snap.border = frame.border;
    snap.effect = frame.effect;
    return snap;
}

void frame_restore(Frame &frame, const Snapshot &snap) {
    frame.style = snap.style;
    frame.x = snap.x;
    frame.y = snap.y;
    frame.w = snap.w;
    frame.h = snap.h;
    frame.border = snap.border;
    frame.effect = snap.effect;
}

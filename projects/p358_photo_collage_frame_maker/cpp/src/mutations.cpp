#include "app.hpp"

using namespace std;

string ok_result() {
    return "OK";
}

string fail_result(const string &code) {
    return "ERR " + code;
}

bool fits(const State &state, int x, int y, int w, int h) {
    if (x < 0 || y < 0) {
        return false;
    }
    if (w < 1 || h < 1) {
        return false;
    }
    if (x + w > state.canvas_w) {
        return false;
    }
    if (y + h > state.canvas_h) {
        return false;
    }
    return true;
}

string cmd_canvas(State &state, History &hist, const vector<string> &args) {
    vector<int> vals;
    if (!int_args(args, 2, vals)) {
        return fail_result("E_ARGS");
    }
    int w = vals[0];
    int h = vals[1];
    if (w < 1 || w > 4096 || h < 1 || h > 4096) {
        return fail_result("E_RANGE");
    }
    hist.push(state);
    state.canvas_w = w;
    state.canvas_h = h;
    state.places.clear();
    return ok_result();
}

string cmd_image(State &state, History &hist, const vector<string> &args) {
    vector<int> vals;
    if (!int_args(args, 3, vals)) {
        return fail_result("E_ARGS");
    }
    int iid = vals[0];
    int w = vals[1];
    int h = vals[2];
    if (iid < 1 || iid > MAX_ID || w < 1 || w > 2048 || h < 1 || h > 2048) {
        return fail_result("E_RANGE");
    }
    if (state.images.find(iid) != state.images.end()) {
        return fail_result("E_DUP");
    }
    if (static_cast<int>(state.images.size()) >= MAX_IMAGES) {
        return fail_result("E_LIMIT");
    }
    hist.push(state);
    Image img;
    img.w = w;
    img.h = h;
    state.images[iid] = img;
    return ok_result();
}

string cmd_frame(State &state, History &hist, const vector<string> &args) {
    vector<int> vals;
    if (!int_args(args, 2, vals)) {
        return fail_result("E_ARGS");
    }
    int fid = vals[0];
    int border = vals[1];
    if (fid < 1 || fid > MAX_ID || border < 0 || border > 64) {
        return fail_result("E_RANGE");
    }
    if (state.frames.find(fid) != state.frames.end()) {
        return fail_result("E_DUP");
    }
    if (static_cast<int>(state.frames.size()) >= MAX_FRAMES) {
        return fail_result("E_LIMIT");
    }
    hist.push(state);
    Frame frame;
    frame.border = border;
    state.frames[fid] = frame;
    return ok_result();
}

string cmd_place(State &state, History &hist, const vector<string> &args) {
    vector<int> vals;
    if (!int_args(args, 7, vals)) {
        return fail_result("E_ARGS");
    }
    int pid = vals[0];
    int iid = vals[1];
    int fid = vals[2];
    int x = vals[3];
    int y = vals[4];
    int w = vals[5];
    int h = vals[6];
    if (pid < 1 || pid > MAX_ID || iid < 1 || iid > MAX_ID) {
        return fail_result("E_RANGE");
    }
    if (fid < 1 || fid > MAX_ID || w < 1 || w > 2048 || h < 1 || h > 2048) {
        return fail_result("E_RANGE");
    }
    if (!state.has_canvas()) {
        return fail_result("E_NO_CANVAS");
    }
    if (state.images.find(iid) == state.images.end()) {
        return fail_result("E_NO_IMAGE");
    }
    if (state.frames.find(fid) == state.frames.end()) {
        return fail_result("E_NO_FRAME");
    }
    if (state.places.find(pid) != state.places.end()) {
        return fail_result("E_DUP");
    }
    if (static_cast<int>(state.places.size()) >= MAX_PLACEMENTS) {
        return fail_result("E_LIMIT");
    }
    if (!fits(state, x, y, w, h)) {
        return fail_result("E_RANGE");
    }
    hist.push(state);
    Placement place;
    place.pid = pid;
    place.iid = iid;
    place.fid = fid;
    place.x = x;
    place.y = y;
    place.w = w;
    place.h = h;
    state.places[pid] = place;
    return ok_result();
}

string cmd_geom(State &state, History &hist, const vector<string> &args) {
    vector<int> vals;
    if (!int_args(args, 5, vals)) {
        return fail_result("E_ARGS");
    }
    int pid = vals[0];
    int x = vals[1];
    int y = vals[2];
    int w = vals[3];
    int h = vals[4];
    if (pid < 1 || pid > MAX_ID || w < 1 || w > 2048 || h < 1 || h > 2048) {
        return fail_result("E_RANGE");
    }
    if (!state.has_canvas()) {
        return fail_result("E_NO_CANVAS");
    }
    map<int, Placement>::iterator it = state.places.find(pid);
    if (it == state.places.end()) {
        return fail_result("E_NO_PLACEMENT");
    }
    if (!fits(state, x, y, w, h)) {
        return fail_result("E_RANGE");
    }
    hist.push(state);
    it->second.x = x;
    it->second.y = y;
    it->second.w = w;
    it->second.h = h;
    return ok_result();
}

string cmd_drop(State &state, History &hist, const vector<string> &args) {
    vector<int> vals;
    if (!int_args(args, 1, vals)) {
        return fail_result("E_ARGS");
    }
    int pid = vals[0];
    if (pid < 1 || pid > MAX_ID) {
        return fail_result("E_RANGE");
    }
    if (state.places.find(pid) == state.places.end()) {
        return fail_result("E_NO_PLACEMENT");
    }
    hist.push(state);
    state.places.erase(pid);
    return ok_result();
}

string cmd_undo(State &state, History &hist, const vector<string> &args) {
    if (!args.empty()) {
        return fail_result("E_ARGS");
    }
    const State *snap = hist.last();
    if (snap == NULL) {
        return fail_result("E_NO_UNDO");
    }
    State copy = *snap;
    hist.pop();
    state.restore(copy);
    return ok_result();
}

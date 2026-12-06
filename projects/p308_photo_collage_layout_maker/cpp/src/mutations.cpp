#include "app.hpp"

using namespace std;

static vector<string> fail(const string &code) {
    return {"ERR " + code};
}

static vector<string> canvas(State &state, const vector<string> &tokens) {
    if (!argcIs(tokens, {3})) {
        return fail("E_SYNTAX");
    }
    int cw = 0;
    int ch = 0;
    if (!toInt(tokens[1], cw) || !toInt(tokens[2], ch)) {
        return fail("E_ARG");
    }
    if (!inRange(cw, 1, MAX_W) || !inRange(ch, 1, MAX_H)) {
        return fail("E_ARG");
    }
    resetState(state, cw, ch);
    return {"OK CANVAS " + to_string(cw) + " " + to_string(ch)};
}

static vector<string> addPhoto(State &state, const vector<string> &tokens) {
    if (!argcIs(tokens, {4, 6})) {
        return fail("E_SYNTAX");
    }
    const string &pid = tokens[1];
    if (!validId(pid)) {
        return fail("E_ID");
    }
    if (!state.ready) {
        return fail("E_STATE");
    }
    int w = 0;
    int h = 0;
    if (!toInt(tokens[2], w) || !toInt(tokens[3], h)) {
        return fail("E_ARG");
    }
    if (w < 1 || h < 1) {
        return fail("E_ARG");
    }
    if (w > state.cw || h > state.ch) {
        return fail("E_BOUNDS");
    }
    if (itemCount(state) >= MAX_PHOTOS) {
        return fail("E_LIMIT");
    }
    if (findIndex(state, pid) >= 0) {
        return fail("E_DUP");
    }
    int x = 0;
    int y = 0;
    if (tokens.size() == 6) {
        if (!toInt(tokens[4], x) || !toInt(tokens[5], y)) {
            return fail("E_ARG");
        }
        if (x < 0 || y < 0 || x + w > state.cw || y + h > state.ch) {
            return fail("E_BOUNDS");
        }
        if (overlaps(state, x, y, w, h, string())) {
            return fail("E_OVERLAP");
        }
    } else {
        if (!fitPosition(state, w, h, x, y)) {
            return fail("E_FIT");
        }
    }
    historyPush(state);
    appendItem(state, makeItem(pid, x, y, w, h));
    return {"OK ADD " + pid + " " + to_string(x) + " " + to_string(y)};
}

static vector<string> movePhoto(State &state, const vector<string> &tokens) {
    if (!argcIs(tokens, {4, 6})) {
        return fail("E_SYNTAX");
    }
    const string &pid = tokens[1];
    if (!validId(pid)) {
        return fail("E_ID");
    }
    if (!state.ready) {
        return fail("E_STATE");
    }
    int idx = findIndex(state, pid);
    if (idx < 0) {
        return fail("E_MISSING");
    }
    Item &item = state.items[idx];
    int x = 0;
    int y = 0;
    if (!toInt(tokens[2], x) || !toInt(tokens[3], y)) {
        return fail("E_ARG");
    }
    int w = item.w;
    int h = item.h;
    if (tokens.size() == 6) {
        int nw = 0;
        int nh = 0;
        if (!toInt(tokens[4], nw) || !toInt(tokens[5], nh)) {
            return fail("E_ARG");
        }
        if (nw < 1 || nh < 1) {
            return fail("E_ARG");
        }
        w = nw;
        h = nh;
    }
    if (x < 0 || y < 0 || x + w > state.cw || y + h > state.ch) {
        return fail("E_BOUNDS");
    }
    if (overlaps(state, x, y, w, h, pid)) {
        return fail("E_OVERLAP");
    }
    historyPush(state);
    item.x = x;
    item.y = y;
    item.w = w;
    item.h = h;
    return {"OK MOVE " + pid + " " + to_string(x) + " " + to_string(y) + " " +
            to_string(w) + " " + to_string(h)};
}

static vector<string> stylePhoto(State &state, const vector<string> &tokens) {
    if (!argcIs(tokens, {4})) {
        return fail("E_SYNTAX");
    }
    const string &pid = tokens[1];
    if (!validId(pid)) {
        return fail("E_ID");
    }
    if (!state.ready) {
        return fail("E_STATE");
    }
    int border = 0;
    int effect = 0;
    if (!toInt(tokens[2], border) || !toInt(tokens[3], effect)) {
        return fail("E_ARG");
    }
    if (!inRange(border, 0, MAX_BORDER) || !inRange(effect, 0, MAX_EFFECT)) {
        return fail("E_ARG");
    }
    int idx = findIndex(state, pid);
    if (idx < 0) {
        return fail("E_MISSING");
    }
    historyPush(state);
    state.items[idx].border = border;
    state.items[idx].effect = effect;
    return {"OK STYLE " + pid + " " + to_string(border) + " " + to_string(effect)};
}

static vector<string> removePhoto(State &state, const vector<string> &tokens) {
    if (!argcIs(tokens, {2})) {
        return fail("E_SYNTAX");
    }
    const string &pid = tokens[1];
    if (!validId(pid)) {
        return fail("E_ID");
    }
    if (!state.ready) {
        return fail("E_STATE");
    }
    int idx = findIndex(state, pid);
    if (idx < 0) {
        return fail("E_MISSING");
    }
    historyPush(state);
    removeAt(state, idx);
    return {"OK REMOVE " + pid};
}

bool mutationsApply(State &state, const string &cmd,
                    const vector<string> &tokens,
                    vector<string> &out) {
    if (cmd == "CANVAS") {
        out = canvas(state, tokens);
        return true;
    }
    if (cmd == "ADD") {
        out = addPhoto(state, tokens);
        return true;
    }
    if (cmd == "MOVE") {
        out = movePhoto(state, tokens);
        return true;
    }
    if (cmd == "STYLE") {
        out = stylePhoto(state, tokens);
        return true;
    }
    if (cmd == "REMOVE") {
        out = removePhoto(state, tokens);
        return true;
    }
    return false;
}

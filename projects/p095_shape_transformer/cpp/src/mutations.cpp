#include "app.hpp"

static bool fail(const std::string &code) {
    std::cout << "ERR " << code << "\n";
    return false;
}

static bool insideCanvas(const State &state, const Shape &shape) {
    if (shape.x < 0 || shape.y < 0) {
        return false;
    }
    if (shape.x + shape.w > state.cw || shape.y + shape.h > state.ch) {
        return false;
    }
    return true;
}

bool cmdCanvas(State &state, const std::vector<std::string> &toks) {
    if (toks.size() != 3) {
        return fail("SYNTAX");
    }
    ll width = 0;
    ll height = 0;
    if (!parseInteger(toks[1], width) || !parseInteger(toks[2], height)) {
        return fail("ARG");
    }
    if (!inRange(width, 1, 100000) || !inRange(height, 1, 100000)) {
        return fail("ARG");
    }
    state.cw = width;
    state.ch = height;
    state.shapes.clear();
    state.history.clear();
    std::cout << "OK CANVAS " << width << " " << height << "\n";
    return true;
}

bool cmdDef(State &state, const std::vector<std::string> &toks) {
    if (toks.size() != 7) {
        return fail("SYNTAX");
    }
    const std::string &id = toks[1];
    const std::string &kind = toks[2];
    if (!validId(id) || !validKind(kind)) {
        return fail("ARG");
    }
    ll x = 0;
    ll y = 0;
    ll w = 0;
    ll h = 0;
    if (!parseInteger(toks[3], x) || !parseInteger(toks[4], y) ||
        !parseInteger(toks[5], w) || !parseInteger(toks[6], h)) {
        return fail("ARG");
    }
    if (!inRange(x, 0, 100000) || !inRange(y, 0, 100000)) {
        return fail("ARG");
    }
    if (!inRange(w, 1, 100000) || !inRange(h, 1, 100000)) {
        return fail("ARG");
    }
    if (findIndex(state, id) >= 0) {
        return fail("DUP");
    }
    Shape candidate;
    candidate.id = id;
    candidate.kind = kind;
    candidate.x = x;
    candidate.y = y;
    candidate.w = w;
    candidate.h = h;
    if (!insideCanvas(state, candidate)) {
        return fail("BOUNDS");
    }
    if (!addShape(state, candidate)) {
        return fail("FULL");
    }
    record(state, "DEF", state.shapes.back());
    std::cout << "OK DEF " << id << "\n";
    return true;
}

bool cmdApply(State &state, const std::vector<std::string> &toks) {
    if (toks.size() < 4) {
        return fail("SYNTAX");
    }
    const std::string &id = toks[1];
    const std::string &op = toks[2];
    if (!validId(id) || !validOp(op)) {
        return fail("ARG");
    }
    std::size_t expected = op == "MOVE" ? 5 : 4;
    if (toks.size() != expected) {
        return fail("SYNTAX");
    }
    int index = findIndex(state, id);
    if (index < 0) {
        return fail("NOENT");
    }
    Shape old = state.shapes[static_cast<std::size_t>(index)];
    Shape candidate = old;
    if (op == "MOVE") {
        ll dx = 0;
        ll dy = 0;
        if (!parseInteger(toks[3], dx) || !parseInteger(toks[4], dy)) {
            return fail("ARG");
        }
        if (!inRange(dx, -100000, 100000) || !inRange(dy, -100000, 100000)) {
            return fail("ARG");
        }
        candidate.x = old.x + dx;
        candidate.y = old.y + dy;
    } else if (op == "SCALE") {
        ll pct = 0;
        if (!parseInteger(toks[3], pct) || !inRange(pct, 1, 400)) {
            return fail("ARG");
        }
        candidate.w = std::max<ll>(1, (old.w * pct) / 100);
        candidate.h = std::max<ll>(1, (old.h * pct) / 100);
    } else if (op == "ROTATE") {
        ll deg = 0;
        if (!parseInteger(toks[3], deg)) {
            return fail("ARG");
        }
        if (deg != 0 && deg != 90 && deg != 180 && deg != 270) {
            return fail("ARG");
        }
        if (deg == 90 || deg == 270) {
            candidate.w = old.h;
            candidate.h = old.w;
        }
        candidate.rot = (old.rot + static_cast<int>(deg)) % 360;
    } else {
        ll delta = 0;
        if (!parseInteger(toks[3], delta) || !inRange(delta, -50, 50)) {
            return fail("ARG");
        }
        int newSkew = old.skew + static_cast<int>(delta);
        if (newSkew < -100 || newSkew > 100) {
            return fail("ARG");
        }
        ll deltaAbs = delta < 0 ? -delta : delta;
        candidate.skew = newSkew;
        candidate.w = old.w + (deltaAbs * old.h) / 100;
    }
    if (!insideCanvas(state, candidate)) {
        return fail("BOUNDS");
    }
    refreshArea(candidate);
    record(state, "APPLY", old);
    state.shapes[static_cast<std::size_t>(index)] = candidate;
    std::cout << "OK APPLY " << id << " " << op << "\n";
    return true;
}

bool cmdDelete(State &state, const std::vector<std::string> &toks) {
    if (toks.size() != 2) {
        return fail("SYNTAX");
    }
    const std::string &id = toks[1];
    if (!validId(id)) {
        return fail("ARG");
    }
    int index = findIndex(state, id);
    if (index < 0) {
        return fail("NOENT");
    }
    Shape old = removeAt(state, index);
    record(state, "DELETE", old);
    std::cout << "OK DELETE " << id << "\n";
    return true;
}

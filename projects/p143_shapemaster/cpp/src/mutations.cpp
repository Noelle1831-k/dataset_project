#include "app.hpp"

namespace {

std::string fail(const std::string &code) {
    return "ERR " + code;
}

}  // namespace

std::string opAdd(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 7) {
        return fail("SYNTAX");
    }
    long long sid = 0;
    if (!parseIntStrict(tokens[0], sid)) {
        return fail("SYNTAX");
    }
    const std::string &kind = tokens[1];
    std::vector<long long> rest;
    if (!parseRange(tokens, 2, 5, rest)) {
        return fail("SYNTAX");
    }
    if (!validType(kind)) {
        return fail("TYPE");
    }
    std::string code = checkShapeArgs(sid, rest[0], rest[1], rest[2], rest[3], rest[4]);
    if (!code.empty()) {
        return fail(code);
    }
    if (findShape(state, sid) != NULL) {
        return fail("DUP_ID");
    }
    Shape shape = makeShape(sid, kind, rest[0], rest[1], rest[2], rest[3], rest[4],
                            state.sequence + 1);
    historyPush(state);
    storeAdd(state, shape);
    return "OK ADD " + std::to_string(sid);
}

std::string opDel(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 1) {
        return fail("SYNTAX");
    }
    long long sid = 0;
    if (!parseIntStrict(tokens[0], sid)) {
        return fail("SYNTAX");
    }
    if (!validId(sid)) {
        return fail("RANGE");
    }
    if (findShape(state, sid) == NULL) {
        return fail("NO_ID");
    }
    historyPush(state);
    state.shapes.erase(sid);
    return "OK DEL " + std::to_string(sid);
}

std::string opMove(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return fail("SYNTAX");
    }
    std::vector<long long> values;
    if (!parseRange(tokens, 0, 3, values)) {
        return fail("SYNTAX");
    }
    long long sid = values[0];
    long long dx = values[1];
    long long dy = values[2];
    if (!validCoord(dx) || !validCoord(dy)) {
        return fail("RANGE");
    }
    Shape *shape = findShape(state, sid);
    if (shape == NULL) {
        return fail("NO_ID");
    }
    long long nx = shape->x + dx;
    long long ny = shape->y + dy;
    if (!validCoord(nx) || !validCoord(ny)) {
        return fail("RANGE");
    }
    historyPush(state);
    shape->x = nx;
    shape->y = ny;
    return "OK MOVE " + std::to_string(sid) + " " + std::to_string(nx) + " " +
           std::to_string(ny);
}

std::string opStyle(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return fail("SYNTAX");
    }
    std::vector<long long> values;
    if (!parseRange(tokens, 0, 2, values)) {
        return fail("SYNTAX");
    }
    long long sid = values[0];
    long long color = values[1];
    if (!validColor(color)) {
        return fail("RANGE");
    }
    Shape *shape = findShape(state, sid);
    if (shape == NULL) {
        return fail("NO_ID");
    }
    historyPush(state);
    shape->color = color;
    return "OK STYLE " + std::to_string(sid) + " " + std::to_string(color);
}

std::string opGroup(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() < 2) {
        return fail("SYNTAX");
    }
    long long gid = 0;
    if (!parseIntStrict(tokens[0], gid)) {
        return fail("SYNTAX");
    }
    if (!validGroup(gid)) {
        return fail("RANGE");
    }
    std::vector<long long> ids;
    size_t idx = 1;
    while (idx < tokens.size()) {
        long long sid = 0;
        if (!parseIntStrict(tokens[idx], sid)) {
            return fail("SYNTAX");
        }
        if (!validId(sid)) {
            return fail("RANGE");
        }
        if (findShape(state, sid) == NULL) {
            return fail("NO_ID");
        }
        ids.push_back(sid);
        idx += 1;
    }
    historyPush(state);
    for (size_t i = 0; i < ids.size(); ++i) {
        Shape *shape = findShape(state, ids[i]);
        if (shape != NULL) {
            shape->group = gid;
        }
    }
    return "OK GROUP " + std::to_string(gid) + " " + std::to_string(ids.size());
}

std::string opAlign(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() < 3) {
        return fail("SYNTAX");
    }
    std::string axis = parseAxis(tokens[0]);
    if (axis.empty()) {
        return fail("ARG");
    }
    long long value = 0;
    if (!parseIntStrict(tokens[1], value)) {
        return fail("SYNTAX");
    }
    if (!validCoord(value)) {
        return fail("RANGE");
    }
    std::vector<long long> ids;
    size_t idx = 2;
    while (idx < tokens.size()) {
        long long sid = 0;
        if (!parseIntStrict(tokens[idx], sid)) {
            return fail("SYNTAX");
        }
        if (!validId(sid)) {
            return fail("RANGE");
        }
        if (findShape(state, sid) == NULL) {
            return fail("NO_ID");
        }
        ids.push_back(sid);
        idx += 1;
    }
    historyPush(state);
    for (size_t i = 0; i < ids.size(); ++i) {
        Shape *shape = findShape(state, ids[i]);
        if (shape != NULL) {
            if (axis == "x") {
                shape->x = value;
            } else {
                shape->y = value;
            }
        }
    }
    return "OK ALIGN " + axis + " " + std::to_string(value) + " " +
           std::to_string(ids.size());
}

#include "app.hpp"

bool queryMatches(const Shape &shape, long long group) {
    if (group == 0) {
        return true;
    }
    return shape.group == group;
}

std::vector<Shape *> querySelect(State &state, long long group) {
    std::vector<Shape *> items;
    std::vector<Shape *> source = allShapes(state);
    for (size_t i = 0; i < source.size(); ++i) {
        if (queryMatches(*source[i], group)) {
            items.push_back(source[i]);
        }
    }
    return items;
}

std::string queryRow(const Shape &shape) {
    return std::to_string(shape.id) + " " + shape.type + " " + std::to_string(shape.x) +
           " " + std::to_string(shape.y) + " " + std::to_string(shape.w) + " " +
           std::to_string(shape.h) + " " + std::to_string(shape.color) + " " +
           std::to_string(shape.group) + " " + std::to_string(shapeArea(shape));
}

std::string parseGroupArg(const std::vector<std::string> &tokens, long long &group) {
    group = 0;
    if (tokens.empty()) {
        return "";
    }
    if (tokens.size() > 1) {
        return "SYNTAX";
    }
    long long parsed = 0;
    if (!parseIntStrict(tokens[0], parsed)) {
        return "SYNTAX";
    }
    if (parsed < 0 || parsed > 1000000LL) {
        return "RANGE";
    }
    group = parsed;
    return "";
}

std::string cmdList(State &state, const std::vector<std::string> &tokens) {
    long long group = 0;
    std::string error = parseGroupArg(tokens, group);
    if (!error.empty()) {
        return "ERR " + error;
    }
    std::vector<Shape *> items = querySelect(state, group);
    std::string out = "LIST " + std::to_string(items.size());
    for (size_t i = 0; i < items.size(); ++i) {
        out += "\n" + queryRow(*items[i]);
    }
    return out;
}

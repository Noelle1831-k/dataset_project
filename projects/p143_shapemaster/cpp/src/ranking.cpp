#include "app.hpp"

bool rankCompare(const Shape *a, const Shape *b) {
    long long areaA = shapeArea(*a);
    long long areaB = shapeArea(*b);
    if (areaA != areaB) {
        return areaA > areaB;
    }
    return a->id < b->id;
}

std::vector<Shape *> rankOrdered(State &state, long long group) {
    std::vector<Shape *> items = querySelect(state, group);
    std::sort(items.begin(), items.end(), rankCompare);
    return items;
}

std::string cmdRank(State &state, const std::vector<std::string> &tokens) {
    if (tokens.empty() || tokens.size() > 2) {
        return "ERR SYNTAX";
    }
    long long k = 0;
    if (!parseIntStrict(tokens[0], k)) {
        return "ERR SYNTAX";
    }
    if (k < 1 || k > 1000) {
        return "ERR RANGE";
    }
    std::vector<std::string> tail;
    if (tokens.size() > 1) {
        tail.assign(tokens.begin() + 1, tokens.end());
    }
    long long group = 0;
    std::string error = parseGroupArg(tail, group);
    if (!error.empty()) {
        return "ERR " + error;
    }
    std::vector<Shape *> items = rankOrdered(state, group);
    long long limit = k < static_cast<long long>(items.size()) ? k
                                                               : static_cast<long long>(items.size());
    std::string out = "RANK " + std::to_string(limit);
    long long rank = 1;
    for (size_t i = 0; i < items.size(); ++i) {
        if (rank > limit) {
            break;
        }
        out += "\n" + std::to_string(rank) + " " + std::to_string(items[i]->id) + " " +
               std::to_string(shapeArea(*items[i]));
        rank += 1;
    }
    return out;
}

#include "app.hpp"

static const int MAX_NEAREST = 200;

static bool hitLess(const StarHit &left, const StarHit &right) {
    if (left.dist != right.dist) {
        return left.dist < right.dist;
    }
    if (left.r != right.r) {
        return left.r < right.r;
    }
    return left.c < right.c;
}

std::vector<StarHit> rankStars(const Game &game) {
    std::vector<StarHit> items = reachableStars(game);
    std::sort(items.begin(), items.end(), hitLess);
    return items;
}

std::string formatNearest(const std::vector<StarHit> &items) {
    std::string out = "NEAREST " + std::to_string(items.size());
    for (std::size_t i = 0; i < items.size(); i += 1) {
        out += " " + std::to_string(items[i].dist);
        out += " " + std::to_string(items[i].r);
        out += " " + std::to_string(items[i].c);
    }
    return out;
}

std::string cmdNearest(const Game &game, const Tokens &tokens) {
    if (tokens.size() != 1) {
        return "ERR ARGS";
    }
    int limit = 0;
    if (!parseIntToken(tokens[0], limit)) {
        return "ERR ARGS";
    }
    if (limit < 1 || limit > MAX_NEAREST) {
        return "ERR RANGE";
    }
    std::vector<StarHit> ranked = rankStars(game);
    std::vector<StarHit> sliced;
    for (std::size_t i = 0; i < ranked.size(); i += 1) {
        if (static_cast<int>(i) >= limit) {
            break;
        }
        sliced.push_back(ranked[i]);
    }
    return formatNearest(sliced);
}

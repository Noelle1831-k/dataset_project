#include "app.hpp"

static bool byCongestion(const Road *left, const Road *right) {
    if (left->queue != right->queue) {
        return left->queue > right->queue;
    }
    return left->id < right->id;
}

std::vector<std::string> cmdRank(City &city, const std::vector<std::string> &tokens) {
    if (tokens.size() < 2 || tokens.size() > 3) {
        return {"ERR ARG"};
    }
    ll limit = 0;
    if (!parseInt(tokens[1], limit)) {
        return {"ERR ARG"};
    }
    if (limit < 1 || limit > 1000) {
        return {"ERR RANGE"};
    }
    std::string node = "";
    const std::string *filter = nullptr;
    if (tokens.size() == 3) {
        if (!isName(tokens[2])) {
            return {"ERR ARG"};
        }
        node = tokens[2];
        filter = &node;
    }
    std::vector<const Road *> pool = matching(city, filter, 0);
    std::sort(pool.begin(), pool.end(), byCongestion);
    ll shown = static_cast<ll>(pool.size());
    if (limit < shown) {
        shown = limit;
    }
    std::vector<std::string> lines;
    lines.push_back("RANK " + std::to_string(shown));
    ll position = 1;
    while (position <= shown) {
        const Road *road = pool[static_cast<std::size_t>(position - 1)];
        std::string entry = std::to_string(position) + " " + road->id;
        entry += " " + std::to_string(road->queue) + " " + std::to_string(road->flow);
        entry += " " + std::to_string(congestionBp(*road));
        lines.push_back(entry);
        position += 1;
    }
    return lines;
}

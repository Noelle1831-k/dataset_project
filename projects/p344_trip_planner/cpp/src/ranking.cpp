#include "app.hpp"
#include <algorithm>
#include <utility>

std::vector<std::string> rankRoutes(const TripStore &store,
                                    const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return {"ERR ARG"};
    }
    long long count = 0;
    if (!parseRange(tokens[1], 1, 200, count) || !isMode(tokens[2])) {
        return {"ERR ARG"};
    }
    std::vector<std::pair<long long, int> > scored;
    std::vector<Route> routes = sortedRoutes(store);
    for (std::size_t i = 0; i < routes.size(); i += 1) {
        scored.push_back(std::make_pair(edgeWeight(routes[i], tokens[2]),
                                       routes[i].rid));
    }
    std::sort(scored.begin(), scored.end());
    std::size_t chosen = scored.size();
    if (count < static_cast<long long>(chosen)) {
        chosen = static_cast<std::size_t>(count);
    }
    std::vector<std::string> lines;
    lines.push_back("RANK " + std::to_string(chosen));
    for (std::size_t i = 0; i < chosen; i += 1) {
        lines.push_back("S " + std::to_string(i + 1) + " " +
                        std::to_string(scored[i].second) + " " +
                        std::to_string(scored[i].first));
    }
    return lines;
}

#include "app.hpp"

#include <algorithm>

bool orderLess(const Car &first, const Car &second) {
    if (first.best != second.best) {
        return first.best < second.best;
    }
    return first.id < second.id;
}

static std::vector<Car> collectRanked(const std::vector<Car> &cars) {
    std::vector<Car> ranked;
    for (std::size_t i = 0; i < cars.size(); i += 1) {
        if (cars[i].best > 0) {
            ranked.push_back(cars[i]);
        }
    }
    return ranked;
}

std::vector<std::string> doRank(Engine &eng, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return {"ERR SYNTAX"};
    }
    int limit = 0;
    if (!parseRange(args[0], 1, MAX_CARS, limit)) {
        return {"ERR ARG"};
    }
    std::vector<Car> ranked = collectRanked(eng.cars);
    if (ranked.empty()) {
        return {"RANK EMPTY"};
    }
    std::sort(ranked.begin(), ranked.end(), orderLess);
    std::vector<std::string> out;
    int shown = 0;
    for (std::size_t i = 0; i < ranked.size(); i += 1) {
        if (shown >= limit) {
            break;
        }
        shown += 1;
        const Car &car = ranked[i];
        out.push_back("RANK " + std::to_string(shown) + " " + car.id + " " +
                      std::to_string(car.best) + " " + std::to_string(car.wins) + " " +
                      std::to_string(car.races));
    }
    out.push_back("RANK END " + std::to_string(shown));
    return out;
}
